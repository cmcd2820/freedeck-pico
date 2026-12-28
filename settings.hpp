#pragma once
#define DEBUG 1

#define ROW_SIZE 128

#ifndef BD_COUNT
#define BD_COUNT 6
#endif

#if BD_COUNT == 6
#define BUTTON_PINS_LIST { 0, 1, 2, 3, 4, 5 }
#elif BD_COUNT == 16
#define BUTTON_PINS_LIST { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 }
#else
#error "BD_COUNT must be 6 or 16"
#endif

#define CONFIG_NAME "config.bin"
#define CONFIG_NAME_TEMP "config.tmp"
#define CONFIG_NAME_OLD "config.bin.old"
#define LONG_PRESS_DURATION 250
#define PAGE_CHANGE_SERIAL_TIMEOUT 1500
#define TIMEOUT_TIME 1L * 60L
// #define WAKE_ON_GET_PAGE_SERIAL
#define WAKE_ON_SET_PAGE_SERIAL

// Direct button GPIOs (BTN1..BTN16 -> GP0..GP15; 6-screen builds use BTN1..BTN6)
#define BUTTON_PIN 0

// Dual I2C buses for the two TCA9548A multiplexers
#define OLED_I2C0_SDA 16
#define OLED_I2C0_SCL 17
#define OLED_I2C1_SDA 26
#define OLED_I2C1_SCL 27

#define TCA9548A_ADDR_0 0x70
#define TCA9548A_ADDR_1 0x70
#define OLED_ADDRESS 0x3C

// 40 = 400kHz I2C clock
#define OLED_SPEED 40

#define PRE_CHARGE_PERIOD 0x11
#define REFRESH_FREQUENCY 0xf2

// SD card configuration (SPI0 per schematic)
#define SD_MHZ 10
#define SD_SPI spi0
#define SD_MISO 20
#define SD_MOSI 19
#define SD_SCK 18
#define SD_CS 21
#define SD_DETECT 24

#define OK "ok"
#define ERROR "error"

// Uncomment and adjust if physical screen order differs from 0..15
// #define CUSTOM_ORDER
#ifdef CUSTOM_ORDER
#define ADDRESS_TO_SCREEN \
  { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 }
#endif

