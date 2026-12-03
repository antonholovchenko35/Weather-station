# Weather station

ESP32-S3 weather station with 800x480 touchscreen (ESP-IDF + LVGL).

## Status

Work in progress. Requires ESP-IDF v6.0+

## Hardware

- SoC: ESP32-S3 N16R8
- Screen (touchscreen): Waveshare 4.3'' RGB LCD (GT911)
- Temperature, humidity, and pressure (indoor): BME280
- Temperature (outdoor): DS18B20
- SPI SD card module
- Time: DS3231 RTC
- I/O expander: TCA9555

## Wiring

Pinout is in [main/config.h](main/config.h).

## UI

The interface was designed in SquareLine Studio 1.6.2 (LVGL 9).

## License

MIT, see [License](LICENSE).
