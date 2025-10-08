# RSL10 LED Button Control

LED control using button on RSL10 EVB with real-time debugging via SEGGER RTT.

## Description

Firmware project for RSL10 that controls an LED using the integrated button interrupts. Implements software debounce and uses RTT for debugging without occupying UART pins.

**Features:**
- LED control via interrupt (DIO6)
- Button with integrated debounce (DIO5)
- Real-time debugging with SEGGER RTT
- No UART/GPIO pin conflicts

## Hardware

- **Board:** RSL10 Evaluation Board (RSL10-002-GEVB)
- **LED:** DIO6 (integrated green LED)
- **Button:** SW2/DIO5 (integrated)
- **Cable:** USB for programming

## Software Requirements

- onsemi IDE
- RSL10 SDK v3.9+
- J-Link Software Pack
- SEGGER RTT Viewer

## Installation

```
# Clone repository
git clone https://github.com/surbalo1/rsl10-blinky-rtt-debug.git

# Import in onsemi IDE
# File > Import > Existing Projects > Select folder
```

## Usage

1. **Connect the board** via USB
2. **Compile and flash** the project from the IDE
3. **Open J-Link RTT Viewer:**
   - Device: RSL10
   - Interface: SWD
   - Speed: 4000 kHz
4. **Press SW2 button** to toggle LED on/off
5. View debug messages in RTT Viewer

## Project Structure

```
├── src/              # Source code (app.c)
├── include/          # Headers (app.h, printf.h)
├── RTE/              # Run-Time Environment
├── config/           # Project configuration
├── README.md         # This file
├── LICENSE           # MIT License
└── .gitignore        # Ignored files
```

## RTT Configuration

The project uses `OUTPUT_RTT` for debug messages. This avoids the conflict between the button (DIO5) and UART TX which share the same pin on the EVB.

To switch to UART (not recommended):
```
#define OUTPUT_INTERFACE OUTPUT_UART  // In app.c
```

## How It Works

The LED changes state each time SW2 button is pressed. The debounce system filters button bounces using interrupts and software filtering.

**Typical RTT Viewer output:**
```
===================================
  DEVICE INITIALIZED
  Press button (SW2) to
  toggle LED on/off
===================================

[INITIAL STATE] LED: OFF
>>> BUTTON PRESSED: LED ON <<<
>>> BUTTON PRESSED: LED OFF <<<
```

## Known Issues

- Special characters may not display correctly in RTT Viewer (encoding issue)
- If using UART instead of RTT, there will be a conflict with SW2 button

## Author

**Rafael Gonzalez**
- GitHub: [@surbalo1](https://github.com/surbalo1)

Project based on ON Semiconductor example, modified to use RTT and interrupt-driven control.
```

***

