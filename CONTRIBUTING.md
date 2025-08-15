# Contributing to Smart Pedometer Project

Thank you for your interest in contributing to our Smart Pedometer project! This document provides guidelines and information for contributors.

## 🤝 How to Contribute

### Reporting Issues
- Use the GitHub issue tracker
- Provide detailed information about the problem
- Include steps to reproduce the issue
- Attach relevant logs or error messages

### Suggesting Enhancements
- Open a feature request issue
- Describe the enhancement clearly
- Explain the benefits and use cases
- Consider implementation complexity

### Code Contributions
1. Fork the repository
2. Create a feature branch (`git checkout -b feature/amazing-feature`)
3. Make your changes with proper documentation
4. Test your changes thoroughly
5. Commit with clear, descriptive messages
6. Push to your fork and submit a pull request

## 📋 Development Guidelines

### Code Style
- Follow the existing code formatting
- Use meaningful variable and function names
- Add comments for complex logic
- Keep functions focused and concise

### Documentation
- Update README.md for new features
- Add inline comments for complex algorithms
- Document API changes
- Include usage examples

### Testing
- Test on actual hardware when possible
- Verify sensor accuracy
- Check display functionality
- Ensure real-time performance

## 🛠️ Development Setup

### Prerequisites
- PlatformIO IDE or PlatformIO Core
- STM32F429ZI Discovery Board
- USB-C cable
- Basic knowledge of embedded systems

### Local Development
```bash
# Clone the repository
git clone https://github.com/yourusername/smart-pedometer.git
cd smart-pedometer

# Install dependencies
pio lib install

# Build the project
pio run

# Upload to device
pio run --target upload
```

## 🧪 Testing Guidelines

### Hardware Testing
- Test step detection accuracy
- Verify distance calculations
- Check LCD display functionality
- Monitor power consumption

### Code Quality
- Run static analysis tools
- Check for memory leaks
- Verify real-time constraints
- Test edge cases

## 📝 Commit Message Guidelines

Use clear, descriptive commit messages:

```
feat: add Bluetooth connectivity support
fix: resolve step detection threshold issue
docs: update README with new features
refactor: optimize sensor data processing
test: add unit tests for distance calculation
```

## 🔍 Code Review Process

1. **Pull Request Creation**
   - Provide clear description of changes
   - Include testing results
   - Reference related issues

2. **Review Process**
   - Code review by team members
   - Hardware testing verification
   - Documentation review

3. **Merge Criteria**
   - All tests passing
   - Code review approved
   - Documentation updated
   - Hardware testing completed

## 🎯 Project Goals

Our project aims to:
- Provide accurate step detection and distance measurement
- Demonstrate real-time embedded systems concepts
- Showcase professional software engineering practices
- Create educational value for embedded systems students

## 📞 Contact Information

For questions or support:
- Create an issue on GitHub
- Contact team members directly
- Check the project documentation

## 🙏 Acknowledgments

We appreciate all contributions, whether they are:
- Code improvements
- Bug reports
- Documentation updates
- Feature suggestions
- Testing and validation

Thank you for helping make this project better!
