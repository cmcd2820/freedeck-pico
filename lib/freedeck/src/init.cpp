#include "init.hpp"
#include "freedeck.hpp"
#include "logo.hpp"
#include "settings.hpp"
#include "util.hpp"
#include <f_util.h>
#include <hardware/gpio.h>
#include <hardware/i2c.h>
#include <hw_config.h>
#include <sd_card.h>

static const uint8_t button_pins[BD_COUNT] = BUTTON_PINS_LIST;

void init_oleds(uint8_t oled_speed, uint8_t pre_charge_period, uint8_t refresh_frequency) {
  uint32_t baudrate = oled_speed * 10000;

  // Initialize I2C0 (TCA9548A #1 -> Displays 0..7)
  i2c_init(i2c0, baudrate);
  gpio_set_function(OLED_I2C0_SDA, GPIO_FUNC_I2C);
  gpio_set_function(OLED_I2C0_SCL, GPIO_FUNC_I2C);
  gpio_pull_up(OLED_I2C0_SDA);
  gpio_pull_up(OLED_I2C0_SCL);

  // Initialize I2C1 (TCA9548A #2 -> Displays 8..15)
  i2c_init(i2c1, baudrate);
  gpio_set_function(OLED_I2C1_SDA, GPIO_FUNC_I2C);
  gpio_set_function(OLED_I2C1_SCL, GPIO_FUNC_I2C);
  gpio_pull_up(OLED_I2C1_SDA);
  gpio_pull_up(OLED_I2C1_SCL);

  for (int i = 0; i < BD_COUNT; i++) {
    i2c_inst_t *bus = (i < 8) ? i2c0 : i2c1;
    oled[i] = new GFX(OLED_ADDRESS, size::W128xH64, bus);
    set_mux_address(i);
    oled[i]->init(pre_charge_period, refresh_frequency);
#if BD_COUNT == 16
    i % 2 ? oled[i]->display(logo) : oled[i]->display(fdlogo);
#endif
  }
}

void show_boot_splash() {
#if BD_COUNT == 6
  for (uint8_t i = 0; i < BD_COUNT; i++) {
    set_mux_address(i);
    oled[i]->clear();
    switch (i) {
    case 0:
    case 5:
      oled[i]->display(boot_freedeck_logo);
      break;
    case 1:
      oled[i]->drawString(40, 28, "Freedeck");
      oled[i]->display();
      break;
    case 2:
    case 3:
      oled[i]->display(boot_pico_logo);
      break;
    case 4:
      oled[i]->drawString(52, 28, "Pico");
      oled[i]->display();
      break;
    }
  }
  sleep_ms(3000);
#endif
}

void init_sdcard() {
  pSD = sd_get_by_num(0);
  FRESULT fr = f_mount(&pSD->fatfs, pSD->pcName, 1);
  if (FR_OK != fr) {
    o_debug("sdcard error 1");
    o_debug(FRESULT_str(fr), 1);
  }
  const char *const filename = CONFIG_NAME;
  fr = f_open(&fil, filename, FA_READ);
  if (FR_OK != fr && FR_EXIST != fr) {
    o_debug("sdcard error 2");
    o_debug(FRESULT_str(fr), 1);
  }
}

void init_button() {
  for (int i = 0; i < BD_COUNT; i++) {
    uint8_t pin = button_pins[i];
    gpio_init(pin);
    gpio_set_dir(pin, GPIO_IN);
    gpio_pull_up(pin);

    buttons[i].index = i;
    buttons[i].onPressCallback = on_button_press;
    buttons[i].onReleaseCallback = on_button_release;
  }
}

void init_mux() {
  // No GPIO mux pins needed; TCA9548As are controlled via I2C in set_mux_address()
}

