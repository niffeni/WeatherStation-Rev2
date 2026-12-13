# Changelog

All significant changes to the project are documented in this file.

## [0.1.0] - 2026-12-06

### Added
- Initial release of Weather Station Rev2.
- ESP32-C3 as the main control board.
- DS18B20 sensor for outdoor temperature measurement.
- DHT22 sensor for indoor temperature and humidity measurement.
- 0.96" OLED display with I2C interface.
- Red/Green LED status indication.
- Automatic switching between three display screens every 10 seconds.
- Sensor error detection and indication.
- Wokwi simulation diagram.
- Project documentation and connection diagrams.

## [0.1.1] - 2026-12-07

### Changed
- The data display functions on the OLED 0.96” have been redesigned.

### Added
- Separate display of error messages for the DHT22 and DS18B20 sensors (previously, a general message was displayed when any sensor failed).

## [0.1.2] - 2026-12-13

### Changed 
- Removed the unused `error` variable.
- Removed duplicate `display.setTextSize(1);` calls.
- Minor cleanup of the sketch file to improve readability.