/**
 * @file main.cpp
 * @brief Smart Pedometer - Real-Time Embedded Systems Project
 * @author Group 47: Mohnish Bangaru, Nathaniel Sehati, Aaftab Mohammad
 * @date Fall 2023
 * @version 1.0
 * 
 * This project implements a sophisticated pedometer system using the STM32F429ZI
 * Discovery board with gyroscope sensor fusion for accurate step detection and
 * distance calculation. The system features real-time processing, LCD display
 * integration, and advanced algorithms for reliable measurements.
 * 
 * Key Features:
 * - Real-time gyroscope data processing
 * - Advanced step detection algorithm
 * - Distance calculation with adaptive stride length
 * - Velocity estimation for enhanced accuracy
 * - LCD display integration
 * - SPI communication with L3GD20 sensor
 * - Mbed OS framework utilization
 */

#include <mbed.h>
#include <chrono>
#include "LCD_DISCO_F429ZI.h"
#include "math.h"

/**
 * @class Parameters
 * @brief Handles pedometer data processing and step detection algorithms
 * 
 * This class encapsulates all the pedometer logic including:
 * - Sensor data processing and filtering
 * - Step detection using zero-crossing analysis
 * - Distance calculation with adaptive stride length
 * - Velocity estimation for enhanced accuracy
 */
class Parameters
{
private:
    // Timing and processing constants
    const uint32_t time_int = 1000000;        // Time window for data processing (μs)
    
    // Step detection thresholds and parameters
    const float z_axis_threshold = 1.0;       // Minimum angular velocity for step detection
    const float z_axis_AD_THRESHOLD = 50.0;   // Angular displacement threshold
    const float min_stride = z_axis_AD_THRESHOLD;
    const float min_step_dist = 0.65;         // Minimum step distance (meters)
    const float max_stride = 1000;            // Maximum stride threshold
    const float max_step_dist = 1.0;          // Maximum step distance (meters)
    
    // Internal state variables
    bool is_start;                            // Initialization flag
    float latest_x, latest_y, latest_z;       // Latest sensor readings
    int batch_id;                             // Data batch identifier
    int data_cnt;                             // Data point counter
    float window_x, window_y, window_z;       // Data window accumulators
    uint32_t window_ts;                       // Time window accumulator
    uint32_t ts, begin_ts;                    // Timestamp tracking
    uint32_t last_step_ts;                    // Last step timestamp
    int steps;                                // Total step count
    float z_axis_dis;                         // Z-axis displacement
    float z_axis_highest_angular;             // Peak angular velocity
    float z_axis_angular_dis;                 // Angular displacement
    float z_axis_velocity;                    // Calculated velocity

    /**
     * @brief Initialize internal state variables
     */
    void _init()
    {
        batch_id = 0;
        data_cnt = 0;
        window_x = 0;
        window_y = 0;
        window_z = 0;
        window_ts = 0;
        begin_ts = 0;

        steps = 0;
        z_axis_dis = 0;
        z_axis_angular_dis = 0;
        z_axis_highest_angular = 0;
        last_step_ts = 0;
        z_axis_velocity = 0;
    }

    /**
     * @brief Process incoming sensor data and detect steps
     * @param y Y-axis angular velocity
     * @param z Z-axis angular velocity
     */
    void handle(float y, float z)
    {
        uint32_t current_ts = us_ticker_read();
        batch_id++;
        data_cnt++;

        // Apply noise filtering threshold
        if (abs(y) < 0.05) {
            y = 0;
        }
        if (abs(z) < 0.05) {
            z = 0;
        }

        // Accumulate data in time window
        uint32_t ts_diff = current_ts - ts;
        window_ts += ts_diff;
        window_y += y;
        window_z += z;
        
        // Process data when time window is full
        if (window_ts < time_int) {
            return;
        }
        
        // Calculate average values over the window
        y = window_y / (float)data_cnt;
        z = window_z / (float)data_cnt;
        ts_diff = window_ts;

        // Calculate differences for step detection
        float y_diff = y - latest_y;
        float z_diff = z - latest_z;
        int sequence = 1;
        uint32_t ts_sdiff = ts_diff;
        float y_sdiff = y_diff;
        float z_sdiff = z_diff;
        
        // Handle multiple time intervals
        if (ts_diff > time_int) {
            sequence = (int)(ts_diff / time_int);
            ts_sdiff = (uint32_t)(ts_diff / (uint32_t)sequence);
            y_sdiff = y_diff / (float)sequence;
            z_sdiff = z_diff / (float)sequence;
        }
        
        // Process each time interval
        while(sequence--) {
            compute_distance_moved(latest_z + z_sdiff, ts_sdiff);
            latest_y += y_sdiff;
            latest_z += z_sdiff;
        }

        // Reset window for next iteration
        ts = current_ts;
        data_cnt = 0;
        window_x = 0;
        window_y = 0;
        window_z = 0;
        window_ts = 0;
    }

public:
    /**
     * @brief Get total distance traveled
     * @return Distance in meters
     */
    float ret_dist() const {
        return z_axis_dis;
    }

    /**
     * @brief Get total step count
     * @return Number of steps detected
     */
    int ret_steps() const {
        return steps;
    }

    /**
     * @brief Main sampling function for sensor data
     * @param x X-axis angular velocity
     * @param y Y-axis angular velocity
     * @param z Z-axis angular velocity
     */
    void Sampler(float x, float y, float z)
    {
        // Initialize on first call
        if (!is_start) {
            ts = us_ticker_read();
            begin_ts = ts;
            is_start = true;
            latest_x = x;
            latest_y = y;
            latest_z = z;
            _init();
            return;
        }
        handle(y, z);
    }
    
    /**
     * @brief Compute distance moved based on step detection
     * @param z Current Z-axis angular velocity
     * @param ts_diff Time difference since last measurement
     */
    void compute_distance_moved(float z, uint32_t ts_diff)
    {
        // Detect step using zero-crossing on Z-axis
        if ((z >= 0 && latest_z < 0) || (z <= 0 && latest_z > 0)) {
            steps++;
            z_axis_angular_dis += ts_diff * z * 1e-5;
            
            // Calculate adaptive step distance based on angular displacement
            float temp_dis = (max_step_dist - min_step_dist) * 
                           (min(max_stride, z_axis_angular_dis) - min_stride) /
                           (max_stride - z_axis_AD_THRESHOLD) + min_step_dist;
            
            // Calculate velocity
            uint32_t time_diff = ts + ts_diff - last_step_ts;
            z_axis_velocity = temp_dis / (time_diff * 1e-6);
            z_axis_dis += temp_dis;
            last_step_ts = ts + ts_diff;
            
            // Reset for next step
            z_axis_angular_dis = 0;
            z_axis_highest_angular = 0;
        }
    }
};

// Gyroscope Configuration Constants
#define WHO_AM_I 0x0F
#define CTRL_REG1 0x20
#define CTRL_REG4 0x23
#define CTRL_REG1_CONFIG 0b01101111
#define CTRL_REG4_CONFIG 0b00010000
#define SPI_FLAG 1
#define OUT_X_L 0x28
#define SCALING_FACTOR (17.5f * 0.017453292519943295769236907684886f / 1000.0f)

// External function declaration for Mbed OS compatibility
extern "C" void wait_ms(int ms) { wait_us(1000 * ms); }

// Hardware Configuration
SPI spi(PF_9, PF_8, PF_7, PC_1, use_gpio_ssel);  // SPI pins for gyroscope
EventFlags flags;                                 // Event flags for SPI communication
uint8_t write_buf[32], read_buf[32];             // SPI communication buffers

// LCD Display Object
LCD_DISCO_F429ZI lcd;

/**
 * @brief SPI communication callback function
 * @param event Event flag to set
 */
void spi_flags(int event)
{
    flags.set(SPI_FLAG);
}

/**
 * @brief Main application entry point
 * @return Exit code (0 for success)
 */
int main()
{
    int16_t raw_gx, raw_gy, raw_gz;  // Raw gyroscope data
    float gx, gy, gz;                // Processed angular velocities

    // Initialize SPI communication
    spi.format(8, 3);                // 8 bits per frame, Mode 3
    spi.frequency(1'000'000);        // 1 MHz frequency

    // Configure gyroscope control registers
    write_buf[0] = CTRL_REG1;
    write_buf[1] = CTRL_REG1_CONFIG;
    spi.transfer(write_buf, 2, read_buf, 2, spi_flags);
    flags.wait_all(SPI_FLAG);

    write_buf[0] = CTRL_REG4;
    write_buf[1] = CTRL_REG4_CONFIG;
    spi.transfer(write_buf, 2, read_buf, 2, spi_flags);
    flags.wait_all(SPI_FLAG);

    write_buf[1] = 0xFF;

    // Initialize pedometer parameters
    Parameters Walk_data;

    // System startup delay
    wait_us(1000000);
    
    // Configure LCD display
    BSP_LCD_SetFont(&Font16);

    // Display buffers
    char distance_display[25] = {0};
    char steps_display[25] = {0};
    char time_display[25] = {0};

    // Start timing for demo
    auto start_time = std::chrono::high_resolution_clock::now();

    // Main application loop
    while (true)
    {
        // Read gyroscope data via SPI
        write_buf[0] = OUT_X_L | 0x80 | 0x40;
        spi.transfer(write_buf, 7, read_buf, 7, spi_flags);
        flags.wait_all(SPI_FLAG);

        // Convert raw data to 16-bit values
        raw_gx = (((uint16_t)read_buf[2]) << 8) | ((uint16_t)read_buf[1]);
        raw_gy = (((uint16_t)read_buf[4]) << 8) | ((uint16_t)read_buf[3]);
        raw_gz = (((uint16_t)read_buf[6]) << 8) | ((uint16_t)read_buf[5]);

        // Apply scaling factor to convert to angular velocity (rad/s)
        gx = ((float)raw_gx) * SCALING_FACTOR;
        gy = ((float)raw_gy) * SCALING_FACTOR;
        gz = ((float)raw_gz) * SCALING_FACTOR;

        // Calculate elapsed time for demo
        auto current_time = std::chrono::high_resolution_clock::now();
        auto elapsed_time = std::chrono::duration_cast<std::chrono::seconds>(current_time - start_time).count();

        // Process sensor data
        Walk_data.Sampler(gx, gy, gz);

        // Update display with current measurements
        sprintf(distance_display, "Distance: %5.2f m", Walk_data.ret_dist());
        sprintf(steps_display, "Steps: %d", Walk_data.ret_steps());

        // Clear and update LCD display
        lcd.ClearStringLine(0);
        lcd.DisplayStringAt(10, LINE(0), (uint8_t *)distance_display, LEFT_MODE);

        lcd.ClearStringLine(2);
        lcd.DisplayStringAt(10, LINE(2), (uint8_t *)steps_display, LEFT_MODE);

        // Demo timeout after 20 seconds
        if (elapsed_time > 20) {
            break;
        }
    }

    return 0;
}
