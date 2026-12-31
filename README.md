# FreeDeck Pico

### This is a port of the FreeDeck-ino code to the pico-sdk

### It is still considered unstable. Be brave and help me testing it :)  This is a fork from the unstable code that may or may not be even more unstable.

## PCB availabe [here](https://github.com/FreeYourStream/freedeck-hardware/tree/master/3x2/ThroughHole/raspberry_pi_pico) Original 6 screen

## PCB 16 screen [here](https://github.com/cmcd2820/freedeck-pico/tree/main/CircuitBoard) New and improved! 16 screens.

## The 6 screen (3x2) now has a splash screen on boot. Why?  Because I wanted to. ##

# Installation

Download the compiled firmware or compile it yourself (if you need to make changes to the settings)

### Building for 6-screen and 16-screen hardware

The default build targets the original 6-screen hardware: GPIO-multiplexed buttons and displays, with the SD card on SPI1. The 16-screen profile uses direct GPIO buttons and dual I²C display buses. Build from a Visual Studio Developer PowerShell with `arm-none-eabi-gcc` on `PATH`. To build 16-screen hardware, set `FREDECK_SCREEN_COUNT` to `16`:

Powershell:  <- I haven't tried these.  I would very much recommend WSL in Debian environment because make on a Windows machine is never fun.
```powershell
cmake -S . -B build-6 -G "NMake Makefiles"
cmake --build build-6

cmake -S . -B build-16 -G "NMake Makefiles" -DFREDECK_SCREEN_COUNT=16
cmake --build build-16
```

Debian:
```Debian default 6 screen
sudo apt update
sudo apt install git cmake build-essential gcc-arm-none-eabi libnewlib-arm-none-eabi libstdc++-arm-none-eabi-newlib
```
And either
```
cmake -S . -B build-6
cmake --build build-6 --parallel "$(nproc)"
```
Or
```
cmake -S . -B build-16 -DFREDECK_SCREEN_COUNT=16
cmake --build build-16 --parallel "$(nproc)"
```

The 6-screen firmware displays the fixed FreeDeck/Pico startup splash for three seconds before loading the configured page. The 16-screen firmware keeps its existing startup logos.

### Stable

The ~~newest~~ stable version can be downloaded [here](https://github.com/koriwi/freedeck-pico/releases) This is the original project.

This fork is available [here](https://github.com/cmcd2820/freedeck-pico/releases) This is the updated firmware with the splash screen or the 16 screens and the power and brightness button bugs fixed.

### Dev

The newest dev version. Has the newest features and fixes, but it may be not be as stable as the Stable version

Can be downloaded [here](https://github.com/koriwi/freedeck-pico/releases/download/dev/freedeck-pico.uf2) NOT this variant. This goes back to the source

### Fork
This fork is from [here](https://github.com/cmcd2820/freedeck-pico/) and has NOT been submitted back to the origin because a 16 screen Freedeck is kind of ridiculous. 

## Flashing

This is easy. Just unplug your pi pico and replug it while you hold the little button on the board. It will mount a usb drive where you just need to paste the previously downloaded file. The pi pico will automatically reboot. That's it!
