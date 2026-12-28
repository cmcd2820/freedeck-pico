#pragma once
#define DEBUG 1

#define ROW_SIZE 128

#ifndef BD_COUNT
#define BD_COUNT 6
#endif

#if BD_COUNT == 6
#define BUTTON_PIN 19
#define S0_PIN 20
#define S1_PIN 21
#define S2_PIN 22

#define OLED_SDA 2
#define OLED_SCL 3
#define OLED_SPEED 50

#define SD_SPI spi1
#define SD_MISO 8
#define SD_MOSI 11
#define SD_SCK 10
#define SD_CS 9
#elif BD_COUNT == 16
#define BUTTON_PIN 0
#define BUTTON_PINS_LIST { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 }
#define OLED_SPEED 40

#define OLED_I2C0_SDA 16
#define OLED_I2C0_SCL 17
#define OLED_I2C1_SDA 26
#define OLED_I2C1_SCL 27

#define SD_SPI spi0
#define SD_MISO 20
#define SD_MOSI 19
#define SD_SCK 18
#define SD_CS 21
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

#define TCA9548A_ADDR_0 0x70
#define TCA9548A_ADDR_1 0x70
#define OLED_ADDRESS 0x3C

#define PRE_CHARGE_PERIOD 0x11
#define REFRESH_FREQUENCY 0xf2

// SD card configuration
#define SD_MHZ 10
#define SD_DETECT 24

#define OK "ok"
#define ERROR "error"

// Uncomment and adjust if physical screen or button order differs from the defaults.
// #define CUSTOM_ORDER
#ifdef CUSTOM_ORDER
#if BD_COUNT == 6
#define ADDRESS_TO_SCREEN { 0, 1, 2, 3, 4, 5 }
#define ADDRESS_TO_BUTTON { 0, 1, 2, 3, 4, 5 }
#else
#define ADDRESS_TO_SCREEN \
  { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 }
#endif
#endif

