<div align="center">

# 💡 RSL10 LED Button Control with RTT Debug

[![C](https://img.shields.io/badge/C-A8B9CC?style=for-the-badge&logo=c&logoColor=black)](https://en.wikipedia.org/wiki/C_(programming_language))
[![ARM](https://img.shields.io/badge/ARM_Cortex--M3-0091BD?style=for-the-badge&logo=arm&logoColor=white)](https://arm.com)
[![RSL10](https://img.shields.io/badge/ON_Semi_RSL10-00A651?style=for-the-badge&logo=onsemi&logoColor=white)](https://www.onsemi.com/products/wireless-connectivity/bluetooth-low-energy/rsl10)
[![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)](LICENSE)

**Interrupt-driven LED control with SEGGER RTT debugging. No UART pin conflicts.**

*Button debounce • Real-time debug • Integrated LED/Button*

</div>

---

## 📋 Overview

Firmware for RSL10 that controls the onboard LED via button interrupts. Uses SEGGER RTT for debugging to avoid UART/GPIO pin conflicts common on the RSL10 EVB.

---

## ✨ Features

| Feature | Description |
|---------|-------------|
| **💡 LED Control** | Interrupt-driven on DIO6 |
| **🔘 Button Input** | SW2 on DIO5 with debounce |
| **🔌 RTT Debug** | No UART pin conflicts |
| **⚡ Low Overhead** | Interrupt-based, not polling |

---

## 🛠️ Hardware

| Component | Pin | Function |
|-----------|:---:|----------|
| **LED** | DIO6 | Green LED (integrated) |
| **Button** | DIO5 | SW2 (integrated) |
| **Debug** | - | J-Link via USB |

---

## 🚀 Quick Start

```bash
git clone https://github.com/surbalo1/rsl10-blinky-rtt-debug.git
# Import in onsemi IDE → Build → Flash
# Open J-Link RTT Viewer (Device: RSL10, SWD, 4000 kHz)
```

### RTT Output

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

---

## 📄 License

The application code (`src/`, `include/`) is MIT licensed and based on ON Semiconductor example code. Files under `RTE/` belong to ON Semiconductor and SEGGER and keep their own license terms.

---

<div align="center">

[![GitHub](https://img.shields.io/badge/Star_on_GitHub-181717?style=for-the-badge&logo=github&logoColor=white)](https://github.com/surbalo1/rsl10-blinky-rtt-debug)

</div>
