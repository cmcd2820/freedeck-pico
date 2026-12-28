#include "util.hpp"
#include "GFX.hpp"
#include "freedeck.hpp"
#include "init.hpp"
#include "settings.hpp"
#include <hardware/gpio.h>
#include <hardware/i2c.h>

#ifdef CUSTOM_ORDER
uint8_t addressToScreen[] = ADDRESS_TO_SCREEN;
#if BD_COUNT == 6
uint8_t addressToButton[] = ADDRESS_TO_BUTTON;
#endif
#endif

#ifdef DEBUG
void o_debug(const char *message, uint display) {
  set_mux_address(display);
  oled[display]->clear();
  oled[display]->drawString(0, 0, message);
  oled[display]->display();
}
void o_debug(uint32_t number, uint display) {
  char tmp[10];
  sprintf(tmp, "%d", number);
  o_debug(tmp, display);
}
#else
void o_debug(const char *message, uint display) { (void)message; }
#endif

int getBitValue(int number, int place) { return (number & (1 << place)) >> place; }

void set_mux_address(int address, uint8_t type) {
#if BD_COUNT == 6
#ifdef CUSTOM_ORDER
  if (type == TYPE_DISPLAY)
    address = addressToScreen[address];
  else if (type == TYPE_BUTTON)
    address = addressToButton[address];
#endif

  gpio_put(S0_PIN, getBitValue(address, 0));
  gpio_put(S1_PIN, getBitValue(address, 1));
  gpio_put(S2_PIN, getBitValue(address, 2));
#else
  if (type == TYPE_BUTTON) {
    return; // Buttons are wired directly to GPIOs
  }

#ifdef CUSTOM_ORDER
  address = addressToScreen[address];
#endif

  if (address < 8) {
    uint8_t channel_mask = (1 << address);
    i2c_write_blocking(i2c0, TCA9548A_ADDR_0, &channel_mask, 1, false);
  } else {
    uint8_t channel_mask = (1 << (address - 8));
    i2c_write_blocking(i2c1, TCA9548A_ADDR_1, &channel_mask, 1, false);
  }
#endif
}

void set_mux_address(int address) { set_mux_address(address, TYPE_DISPLAY); }

