# ESP32 Plant Moisture Monitor

A simple, lightweight ESP-IDF application for measuring soil moisture using an analog sensor and the **ADC Oneshot API** (compatible with ESP-IDF v5.x).

## Features
* **Modern Drivers:** Uses `esp_adc/adc_oneshot.h` for reliable single-shot conversions.
* **Periodic Reading:** Samples data every 2 seconds (`2000ms`) using FreeRTOS tasks.
* **Status Flags:** Logs `Dry soil` or `Wet soil` based on a predefined raw threshold of `3000`.

## Hardware Configuration
* **ADC Unit:** `ADC_UNIT_1`
* **ADC Channel:** `ADC_CHANNEL_6` (Maps to **GPIO 34** on standard ESP32 boards)
* **Attenuation:** `12 dB` (Handles full voltage range from 0V up to approx. 3.3V)

## Quick Start
1. Set target to ESP32: `idf.py set-target esp32`
2. Build the project: `idf.py build`
3. Flash and monitor: `idf.py -p <PORT> flash monitor`