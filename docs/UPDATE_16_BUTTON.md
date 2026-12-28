# FreeDeck Pico Update Summary - 4x4 (16 Display) Upgrade

## Overview
Latest commit: "Update FreeDeck Pico build to 4x4 (16 Screens) and core source modifications"

**Major Change**: Expanded from **6 buttons/displays** to **16 buttons/displays** (4x4 grid)

---

## Hardware Architecture Changes

### Before (6-button version)
- **Buttons**: 1 input pin (GPIO 19) + 3 multiplexer select pins (GPIO 20-22)
- **Displays**: 6 OLED displays on single I2C bus (GPIO 2-3)
- **Multiplexing**: Single 3-to-8 multiplexer chip for buttons

### After (16-button version)
- **Buttons**: 16 direct GPIO inputs (GPIO 0-15) - **NO MULTIPLEXER**
- **Displays**: 16 OLED displays on **dual I2C buses** with **2 TCA9548A multiplexers**
  - I2C0 (GPIO 16/17): TCA9548A #0 → Displays 0-7
  - I2C1 (GPIO 26/27): TCA9548A #1 → Displays 8-15
- **SD Card**: GPIO 18-21 (SPI0)

---

## Code Changes

### `settings.hpp`
```cpp
// BEFORE
#define BD_COUNT 6
#define BUTTON_PIN 19
#define S0_PIN 20
#define S1_PIN 21
#define S2_PIN 22
#define OLED_SDA 2
#define OLED_SCL 3

// AFTER
#define BD_COUNT 16
#define BUTTON_PIN 0
#define BUTTON_PINS_LIST { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 }

#define OLED_I2C0_SDA 16
#define OLED_I2C0_SCL 17
#define OLED_I2C1_SDA 26
#define OLED_I2C1_SCL 27

#define TCA9548A_ADDR_0 0x70
#define TCA9548A_ADDR_1 0x70

#define SD_MISO 20
#define SD_MOSI 19
#define SD_SCK 18
#define SD_CS 21
#define SD_DETECT 24
```

### `init.cpp` - Simplified from 68 to ~45 lines
- **Removed**: GPIO mux select pin initialization
- **Added**: Dual I2C bus initialization (i2c0 and i2c1)
- **Updated**: `init_button()` now initializes all 16 GPIO pins directly (GPIO 0-15)
- **Updated**: `init_oleds()` configures both TCA9548A multiplexers via I2C
  - Each OLED instance now associated with correct I2C bus
  - Alternating logo/fdlogo display on initialization

### `button.cpp`
- **No significant changes** to button state machine logic
- Still supports short-press and long-press detection (250ms threshold)

### `util.cpp` - I2C Mux Control
```cpp
void set_mux_address(int address, uint8_t type) {
  if (type == TYPE_BUTTON) {
    return; // Buttons are wired directly - no muxing needed
  }
  
  // For displays: select appropriate I2C bus and channel
  if (address < 8) {
    // TCA9548A #0 on i2c0
    uint8_t channel_mask = (1 << address);
    i2c_write_blocking(i2c0, TCA9548A_ADDR_0, &channel_mask, 1, false);
  } else {
    // TCA9548A #1 on i2c1
    uint8_t channel_mask = (1 << (address - 8));
    i2c_write_blocking(i2c1, TCA9548A_ADDR_1, &channel_mask, 1, false);
  }
}
```

### New Feature: Custom Screen Ordering
```cpp
#ifdef CUSTOM_ORDER
#define ADDRESS_TO_SCREEN \
  { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 }
#endif
```
- Compile-time configuration to reorder logical vs physical screen arrangement
- Useful if physical layout differs from default 0-15 ordering

---

## Key Architectural Improvements

### 1. **Direct GPIO Button Inputs**
- Eliminates need for button multiplexer chip
- Simpler, faster button polling (no mux select timing)
- More GPIO pins available on Pico

### 2. **Dual I2C Buses**
- Avoids I2C bus saturation with 16 displays
- Two independent buses allow faster display updates
- TCA9548A multiplexers handle channel selection

### 3. **Cleaner Pin Mapping**
- Buttons: GPIO 0-15 (sequential)
- I2C0: GPIO 16-17 (sequential)
- I2C1: GPIO 26-27 (sequential)
- SPI0: GPIO 18-21 (sequential)
- Well-organized and efficient layout

### 4. **Reduced Code Complexity**
- Removed GPIO-based multiplexer logic
- Simplified `init_mux()` to no-op
- I2C-based muxing handled in `set_mux_address()`
- Net code reduction: ~40 lines removed overall

---

## Timing & Performance Impact

| Aspect | Before (6) | After (16) |
|--------|-----------|-----------|
| Button inputs | 1 GPIO + select timing | 16 GPIO (direct) |
| Button poll speed | Slower (mux overhead) | Faster (direct read) |
| Display buses | 1 I2C @ 50kHz | 2 I2C @ 40kHz each |
| Total I2C bandwidth | Limited | Doubled |
| Startup time | ~200ms | ~250ms (more inits) |
| Memory usage | Minimal increase | +10 Button objects, +10 GFX objects |

---

## Potential Issues & Considerations

1. **GPIO Availability**: Uses GPIO 0-15, 16-17, 18-21, 24, 26-27 → 25 pins out of 28 available
   - Very limited headroom for future expansion
   
2. **I2C Clock Speed**: Reduced from 50kHz to 40kHz (400kHz bus speed)
   - Likely due to loading with 16 displays
   - May need tuning for reliability
   
3. **Power Draw**: 16 OLED displays will consume more power
   - Sleep mode becomes more critical

4. **I2C Address Conflicts**: Both TCA9548As at 0x70
   - Works because they're on separate I2C buses
   - Could be an issue if SD card or other devices also use I2C

---

## Configuration & Compatibility

- Config file format remains unchanged (binary with optional JSON)
- Button actions still support keystrokes, macros, text, special keys
- Multi-page system unchanged
- Serial protocol unchanged
- **Breaking Change**: Firmware now expects 16 buttons/displays
  - Old 6-button config won't work without updates
  - Device will initialize and poll all 16 buttons

---

## Verification Checklist
- [x] BD_COUNT updated to 16
- [x] Button GPIOs configured as direct inputs
- [x] Dual I2C buses initialized
- [x] TCA9548A multiplexers configured
- [x] Display initialization loop handles both buses
- [x] Mux address selection logic updated
- [x] Button state machine preserved
- [x] No breaking changes to core logic
