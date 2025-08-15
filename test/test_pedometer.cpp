/**
 * @file test_pedometer.cpp
 * @brief Unit tests for Smart Pedometer functionality
 * @author Group 47
 * @date Fall 2023
 * 
 * This file contains unit tests for the pedometer algorithms and functionality.
 * Tests cover step detection, distance calculation, and sensor data processing.
 */

#include <unity.h>
#include <mbed.h>
#include "../src/main.cpp"  // Include main for testing Parameters class

// Test fixtures
Parameters test_pedometer;

/**
 * @brief Test step detection with simulated sensor data
 */
void test_step_detection() {
    // Test case 1: Normal step pattern
    test_pedometer.Sampler(0.0f, 0.0f, 0.0f);  // Initial state
    test_pedometer.Sampler(0.0f, 0.0f, 1.5f);  // Positive Z-axis movement
    test_pedometer.Sampler(0.0f, 0.0f, -1.5f); // Negative Z-axis movement (step detected)
    
    TEST_ASSERT_EQUAL(1, test_pedometer.ret_steps());
    
    // Test case 2: Multiple steps
    test_pedometer.Sampler(0.0f, 0.0f, 1.5f);  // Positive Z-axis
    test_pedometer.Sampler(0.0f, 0.0f, -1.5f); // Negative Z-axis (step 2)
    test_pedometer.Sampler(0.0f, 0.0f, 1.5f);  // Positive Z-axis
    test_pedometer.Sampler(0.0f, 0.0f, -1.5f); // Negative Z-axis (step 3)
    
    TEST_ASSERT_EQUAL(3, test_pedometer.ret_steps());
}

/**
 * @brief Test distance calculation accuracy
 */
void test_distance_calculation() {
    Parameters distance_test;
    
    // Simulate walking pattern
    for (int i = 0; i < 10; i++) {
        distance_test.Sampler(0.0f, 0.0f, 1.5f);
        distance_test.Sampler(0.0f, 0.0f, -1.5f);
    }
    
    float distance = distance_test.ret_dist();
    int steps = distance_test.ret_steps();
    
    // Verify reasonable distance calculation
    TEST_ASSERT_GREATER_THAN(0.0f, distance);
    TEST_ASSERT_EQUAL(10, steps);
    
    // Distance should be proportional to steps
    float avg_step_distance = distance / steps;
    TEST_ASSERT_GREATER_THAN(0.5f, avg_step_distance);  // Minimum step distance
    TEST_ASSERT_LESS_THAN(1.5f, avg_step_distance);     // Maximum step distance
}

/**
 * @brief Test noise filtering
 */
void test_noise_filtering() {
    Parameters noise_test;
    
    // Test with noise below threshold
    noise_test.Sampler(0.0f, 0.0f, 0.0f);   // Initial
    noise_test.Sampler(0.0f, 0.0f, 0.03f);  // Below noise threshold
    noise_test.Sampler(0.0f, 0.0f, -0.03f); // Below noise threshold
    
    // Should not detect steps for small movements
    TEST_ASSERT_EQUAL(0, noise_test.ret_steps());
    
    // Test with valid step movement
    noise_test.Sampler(0.0f, 0.0f, 1.5f);   // Valid step
    noise_test.Sampler(0.0f, 0.0f, -1.5f);  // Valid step
    
    TEST_ASSERT_EQUAL(1, noise_test.ret_steps());
}

/**
 * @brief Test initialization
 */
void test_initialization() {
    Parameters init_test;
    
    // Test initial state
    TEST_ASSERT_EQUAL(0, init_test.ret_steps());
    TEST_ASSERT_EQUAL(0.0f, init_test.ret_dist());
    
    // Test after initialization
    init_test.Sampler(0.0f, 0.0f, 0.0f);
    TEST_ASSERT_EQUAL(0, init_test.ret_steps());
    TEST_ASSERT_EQUAL(0.0f, init_test.ret_dist());
}

/**
 * @brief Test edge cases
 */
void test_edge_cases() {
    Parameters edge_test;
    
    // Test with maximum values
    edge_test.Sampler(1000.0f, 1000.0f, 1000.0f);
    edge_test.Sampler(-1000.0f, -1000.0f, -1000.0f);
    
    // Should handle extreme values gracefully
    TEST_ASSERT_GREATER_THAN_OR_EQUAL(0, edge_test.ret_steps());
    TEST_ASSERT_GREATER_THAN_OR_EQUAL(0.0f, edge_test.ret_dist());
}

/**
 * @brief Test performance characteristics
 */
void test_performance() {
    Parameters perf_test;
    
    // Simulate high-frequency data
    auto start_time = us_ticker_read();
    
    for (int i = 0; i < 1000; i++) {
        perf_test.Sampler(0.0f, 0.0f, 1.0f);
    }
    
    auto end_time = us_ticker_read();
    auto processing_time = end_time - start_time;
    
    // Should process 1000 samples in reasonable time (< 1 second)
    TEST_ASSERT_LESS_THAN(1000000, processing_time);
}

/**
 * @brief Main test runner
 */
int main() {
    UNITY_BEGIN();
    
    // Run all tests
    RUN_TEST(test_initialization);
    RUN_TEST(test_step_detection);
    RUN_TEST(test_distance_calculation);
    RUN_TEST(test_noise_filtering);
    RUN_TEST(test_edge_cases);
    RUN_TEST(test_performance);
    
    return UNITY_END();
}

/**
 * @brief Test setup function (called before each test)
 */
void setUp(void) {
    // Reset test fixtures before each test
    test_pedometer = Parameters();
}

/**
 * @brief Test teardown function (called after each test)
 */
void tearDown(void) {
    // Clean up after each test
    // No specific cleanup needed for this implementation
}
