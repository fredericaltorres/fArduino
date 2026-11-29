// xiao_pins.h
// D0..D10 pin names for Seeed Studio XIAO ESP32C3 and XIAO RP2040.
// Works whether or not the selected board already defines D0..D10.

#pragma once
#include <Arduino.h>

// ---------------------------------------------------------------------------
// Board detection
// ---------------------------------------------------------------------------
#if defined(ARDUINO_XIAO_ESP32C3) || defined(CONFIG_IDF_TARGET_ESP32C3)
  // XIAO ESP32C3 (Espressif esp32 core)
  #define XIAO_BOARD_NAME "XIAO ESP32C3"
  #define XIAO_GPIO_D0   2    // A0 (strapping pin)
  #define XIAO_GPIO_D1   3    // A1
  #define XIAO_GPIO_D2   4    // A2
  #define XIAO_GPIO_D3   5
  #define XIAO_GPIO_D4   6    // SDA
  #define XIAO_GPIO_D5   7    // SCL
  #define XIAO_GPIO_D6   21   // TX
  #define XIAO_GPIO_D7   20   // RX
  #define XIAO_GPIO_D8   8    // SCK  (strapping pin)
  #define XIAO_GPIO_D9   9    // MISO (BOOT button, strapping pin)
  #define XIAO_GPIO_D10  10   // MOSI

#elif defined(ARDUINO_ARCH_MBED_RP2040) || (defined(ARDUINO_ARCH_MBED) && defined(TARGET_RP2040))
  // XIAO RP2040 on Seeed's mbed-based core: D0..D10 come from the core
  // and are pin-table indexes, not GPIO numbers, so they are not overridden.
  #define XIAO_BOARD_NAME "XIAO RP2040 (mbed core)"
  #define XIAO_USE_CORE_PINS

#elif defined(ARDUINO_ARCH_RP2040)
  // XIAO RP2040 on Earle Philhower's arduino-pico core
  #define XIAO_BOARD_NAME "XIAO RP2040"
  #define XIAO_GPIO_D0   26   // A0
  #define XIAO_GPIO_D1   27   // A1
  #define XIAO_GPIO_D2   28   // A2
  #define XIAO_GPIO_D3   29   // A3
  #define XIAO_GPIO_D4   6    // SDA
  #define XIAO_GPIO_D5   7    // SCL
  #define XIAO_GPIO_D6   0    // TX
  #define XIAO_GPIO_D7   1    // RX
  #define XIAO_GPIO_D8   2    // SCK
  #define XIAO_GPIO_D9   4    // MISO
  #define XIAO_GPIO_D10  3    // MOSI

#else
  #error "xiao_pins.h: unsupported board. Select XIAO_ESP32C3 or Seeed XIAO RP2040 in Tools > Board."
#endif

// ---------------------------------------------------------------------------
// Define D0..D10 only where the core has not already defined them as macros.
// (If the core uses `static const` variables instead, the macro defined here
//  has the same value, so the result is identical.)
// ---------------------------------------------------------------------------
#ifndef XIAO_USE_CORE_PINS
  #ifndef D0
    #define D0  XIAO_GPIO_D0
  #endif
  #ifndef D1
    #define D1  XIAO_GPIO_D1
  #endif
  #ifndef D2
    #define D2  XIAO_GPIO_D2
  #endif
  #ifndef D3
    #define D3  XIAO_GPIO_D3
  #endif
  #ifndef D4
    #define D4  XIAO_GPIO_D4
  #endif
  #ifndef D5
    #define D5  XIAO_GPIO_D5
  #endif
  #ifndef D6
    #define D6  XIAO_GPIO_D6
  #endif
  #ifndef D7
    #define D7  XIAO_GPIO_D7
  #endif
  #ifndef D8
    #define D8  XIAO_GPIO_D8
  #endif
  #ifndef D9
    #define D9  XIAO_GPIO_D9
  #endif
  #ifndef D10
    #define D10 XIAO_GPIO_D10
  #endif
#endif

// All 11 pins in order, handy for loops: XIAO_PINS[0] is D0, XIAO_PINS[10] is D10.
static const uint8_t XIAO_PINS[11] = { D0, D1, D2, D3, D4, D5, D6, D7, D8, D9, D10 };
static const uint8_t XIAO_PIN_COUNT = sizeof(XIAO_PINS) / sizeof(XIAO_PINS[0]);
