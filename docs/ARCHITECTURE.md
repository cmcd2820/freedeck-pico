# FreeDeck Pico - Architectural Overview

## Project Overview
**FreeDeck Pico** is a firmware for the Raspberry Pi Pico microcontroller that powers a macro deck. It's a port of the FreeDeck-ino codebase to use the Pico SDK. The device connects to computers via USB and can:
- Display custom images/icons on OLED screens for each button
- Detect button presses and send HID (Human Interface Device) commands
- Support multiple "pages" of button configurations
- Communicate with a host application via serial (CDC) protocol
- Handle keyboard input emulation and macro playback

**Latest Update**: Now supports **4x4 (16) buttons and displays** (upgraded from 6)

## Hardware Architecture

### Physical Layout
- **Main Controller**: Raspberry Pi Pico (RP2040 dual-core ARM CPU)
- **Input**: 16 buttons (wired directly to GPIO pins 0-15)
- **Output**: 16 OLED display modules (128x64 pixel monochrome)
- **Communication**: USB (HID + Serial CDC)
- **Storage**: SD card (for config and image data)
- **Display Muxing**: Two TCA9548A I2C multiplexer chips (8 displays each)

### Pin Configuration (`settings.hpp`)
```
GPIO 0-15  : Button inputs (BTN1-BTN16, direct wiring)
GPIO 16-17 : I2C0 (SDA/SCL) for TCA9548A #0 (displays 0-7)
GPIO 26-27 : I2C1 (SDA/SCL) for TCA9548A #1 (displays 8-15)
GPIO 18-21 : SPI0 (SD card: SCK, MOSI, MISO, CS)
GPIO 24    : SD card detect
```

## Software Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                      main.cpp                                │
│         (Dual-core orchestration)                            │
└───────────────────┬─────────────────────────────────────────┘
                    │
        ┌───────────┴────────────┐
        │                        │
        v                        v
   CORE 0                    CORE 1
   ┌──────────────┐      ┌──────────────┐
   │  loop_usb()  │      │main_loop()   │
   │  USB/HID     │      │Button Input  │
   │  Processing  │      │Display Mgmt  │
   └──────────────┘      └──────────────┘
        │                      │
        v                      v
   ┌─────────────────────────────────────┐
   │      Core Libraries (lib/)          │
   ├─────────────────────────────────────┤
   │  freedeck/     : Button, page, page │
   │                 image loading logic │
   │  usb_com/      : USB/HID comm,      │
   │                 Serial protocol     │
   │  ssd1306/      : OLED driver        │
   │  FatFS         : SD card I/O        │
   └─────────────────────────────────────┘
```

## Component Details

### 1. **Initialization (`init.hpp/cpp`)**
Called once at startup:
- `init_mux()` - **Simplified**: Now only initializes I2C0 and I2C1 for the TCA9548A multiplexers (no GPIO mux needed)
- `init_button()` - Setup GPIO 0-15 as inputs for the 16 buttons with pull-ups
- `init_oleds()` - Initialize all 16 OLED displays:
  - Dual I2C buses (i2c0 and i2c1)
  - Two TCA9548A multiplexers (address 0x70 each)
  - Displays 0-7 on i2c0, displays 8-15 on i2c1
  - Each display initialized with logo or fdlogo
- `init_sdcard()` - Mount and prepare SD card filesystem
- `init_usb()` - Setup USB HID and Serial CDC endpoints
- `post_setup()` - Load initial page and configuration

### 2. **Button System (`button.hpp/cpp`)**
- **Button Class**: Represents each of the 16 buttons with state tracking
- `check_button_state(buttonIndex)` - Direct GPIO poll of pins 0-15
- Debounces button presses to detect "press" and "release" events
- Supports both single-click and long-press detection (>250ms)
- Calls `on_button_press()` and `on_button_release()` callbacks

### 3. **Page Management (`freedeck.hpp/cpp`)**
- **Pages**: Collections of button configurations and images
- Each page contains up to 16 button configurations
- `load_page(pageIndex, force)` - Load a page into memory
  - Reads configuration from SD card
  - Loads button metadata
  - Triggers image loading
- `load_buttons(pageIndex)` - Parse button configurations for a page
- `load_images(pageIndex, force)` - Load OLED display images for buttons
- `current_page` - Global tracking of active page
- Supports JSON configuration format (`has_json` flag)

### 4. **Display System (`ssd1306/`)**
- **GFX Class**: Graphics abstraction for OLED displays
- One instance per button (`oled[BD_COUNT]` where BD_COUNT=16)
- Handles:
  - Drawing images to 128x64 pixel displays
  - Setting contrast and brightness
  - Refresh rate management
- **Dual I2C Buses**:
  - I2C0 (GPIO 16/17): Communicates with TCA9548A #0 (displays 0-7)
  - I2C1 (GPIO 26/27): Communicates with TCA9548A #1 (displays 8-15)
- **Multiplexing via I2C**: `set_mux_address(displayIndex)` selects which of 8 displays on a TCA9548A channel
  - Addresses 0-7: Use i2c0 with channel mask (1 << address)
  - Addresses 8-15: Use i2c1 with channel mask (1 << (address - 8))

### 5. **USB/HID System (`usb_com/`)**
Handles computer communication:

#### USB HID (Keyboard/Mouse emulation)
- `set_keycode()` - Emulate keyboard key presses
- `set_special_code()` - Emulate special keys (media controls, etc.)
- `send_text()` - Emulate typing text sequences
- `press_keys()` - Hold multiple keys simultaneously
- `press_special_key()` - Trigger special key combinations

#### Serial Protocol (CDC)
Used for host application communication:
- **Button Events**: Send notification when button pressed/released
  - Format: `0x03 | 0x10 | {page}\t{button}\t{secondary}`
- **Page Changes**: Notify host of local page switches
  - Format: `0x03 | 0x20 | {page_index}`
- **Config Updates**: Receive configuration from host
- **Wake Signals**: Indicate when device wakes from sleep

### 6. **Configuration & Storage**
- **Config File**: `config.bin` on SD card
  - Binary format with device settings
  - Loaded at startup
  - Can be updated via serial protocol
- **Image Data**: 
  - Stored as raw pixel data on SD card
  - Loaded on-demand per page
  - Offset tracked in `image_data_offset`
- **Fallback**: JSON config support if binary format unavailable

### 7. **Power Management (`freedeck.cpp`)**
- `sleep_task()` - Monitor inactivity and trigger sleep mode
- `timeout_sec` - Configurable inactivity timeout (default 5 minutes)
- Tracks three timestamps:
  - `last_action` - Any USB/button activity
  - `last_human_action` - Button press by user
  - `last_data_received` - Serial command from host
- Display goes to low power when idle
- Wake signals configurable:
  - `WAKE_ON_GET_PAGE_SERIAL` - Unused
  - `WAKE_ON_SET_PAGE_SERIAL` - Wake on page change command

## Main Execution Flow

### Startup Sequence
```
1. main()
   ├─ setup() [Core 0, before multicore]
   │  ├─ stdio_init_all()           - Initialize standard I/O
   │  ├─ init_mux()                 - Setup I2C for multiplexers
   │  ├─ init_button()              - Configure button input (GPIO 0-15)
   │  ├─ init_oleds()               - Initialize dual I2C + 16 displays
   │  ├─ init_sdcard()              - Mount SD filesystem
   │  ├─ init_usb()                 - Setup USB endpoints
   │  └─ post_setup()               - Load initial page (page 0)
   │
   ├─ multicore_launch_core1(main_loop)  - Start Core 1 for input/display
   │
   └─ loop_usb() [Core 0, infinite]      - USB/HID processing loop
```

### Core 0 (USB Loop) - `loop_usb()`
```
Infinite Loop:
├─ process_usb()
│  ├─ Check for HID reports to send
│  ├─ Check for Serial CDC messages
│  │  ├─ Config updates
│  │  ├─ Page change commands
│  │  └─ Command execution
│  └─ Send keystroke/text sequences if button action active
└─ Repeats at ~1kHz
```

### Core 1 (Input Loop) - `main_loop()`
```
Infinite Loop:
├─ cdc_task()           - Non-blocking CDC serial handling
├─ sleep_task()         - Check for timeout and sleep
├─ For each of 16 buttons:
│  └─ check_button_state(i)
│     ├─ Read button GPIO (direct input)
│     ├─ Detect state change (debounced)
│     ├─ On press:  on_button_press()
│     │  └─ Execute action (keystroke/text/special)
│     │  └─ Update display if needed
│     │  └─ Emit serial notification
│     └─ On release: on_button_release()
└─ Repeats continuously
```

### Button Press Handling Flow
```
Button Press Detected
├─ Identify button index (0-15)
├─ Identify if secondary action (long press vs short press)
├─ Emit serial notification to host
├─ Load button configuration from current page
├─ Check action type:
│  ├─ Keystroke: set_keycode() → Core 0 sends HID report
│  ├─ Text: send_text() → Emulate typing
│  ├─ Special: press_special_key() → Media/function keys
│  └─ Macro: press_keys() → Chord/complex sequence
└─ Update last_human_action timestamp
```

### Page Change Sequence
```
Page Change Triggered (via button or serial command)
├─ Load new page from SD card
├─ load_buttons() - Parse button configs
├─ load_images() - Load OLED images
├─ Render images to all 16 displays
├─ Update current_page global
├─ Emit page change notification to host
└─ Wake display if asleep
```

## Data Flow Diagram

```
┌──────────────┐
│   Host PC    │
└──────┬───────┘
       │ USB HID + Serial CDC
       v
┌──────────────────────────────┐
│  Raspberry Pi Pico (RP2040)  │
│                              │
│  ┌────────────────────────┐  │
│  │ Core 0:                │  │
│  │ USB Handler            │  │
│  │ - HID reports          │  │
│  │ - CDC serial           │  │
│  └────────────────────────┘  │
│                              │
│  ┌────────────────────────┐  │
│  │ Core 1:                │  │
│  │ Input Handler          │  │
│  │ - 16-button poll       │  │
│  │ - Display mgmt         │  │
│  │ - Page logic           │  │
│  └────────────────────────┘  │
└──────┬───────┬───────────────┘
       │       │
     GPIO    I2C0+I2C1
       │       │
       v       v
   ┌────────┐ ┌──────────────────────┐
   │16 BTNs │ │ 2x TCA9548A Mux      │
   └────────┘ │ ├─ 8 OLEDs (i2c0)    │
              │ └─ 8 OLEDs (i2c1)    │
              │ SD Card (SPI0)       │
              └──────────────────────┘
```

## Key Global State Variables
```
buttons[16]          - Button state objects
oled[16]             - Display graphics objects
pSD                  - SD card handle
current_page         - Active page index
page_count           - Total pages available
last_action          - Timestamp of any activity
last_human_action    - Timestamp of button press
last_data_received   - Timestamp of USB command
timeout_sec          - Sleep timeout in seconds
contrast             - Display brightness level
has_json             - Config format indicator
button_pins[16]      - GPIO pin mapping for 16 buttons (0-15)
```

## Configuration System
The device reads configuration from an SD card. Settings include:
- Button actions (keystrokes, macros, text) for all 16 buttons
- Display images for each button
- Timeout duration
- Display contrast/brightness
- Multi-page page definitions
- **CUSTOM_ORDER**: Optional custom screen ordering (defined at compile time)

Configuration updates can be pushed from the host application via serial protocol without requiring reflash.

## Power Efficiency Features
- **Core Shutdown**: Core 1 can suspend when idle
- **Display Sleep**: OLED screens powered down after timeout
- **Wake Signals**: Smart wake only on relevant USB commands
- **Polling Interval**: Adaptive button polling to reduce power draw

## Threading Model
- **Cooperative Multitasking**: Both cores run simple loops
- **No RTOS/Mutex Overhead**: Minimal synchronization (single global state)
- **Core 0 Priority**: USB HID reports must be responsive (<1ms)
- **Core 1 Flexibility**: Input handling can tolerate variable latency
