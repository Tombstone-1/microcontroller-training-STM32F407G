# STM32F407G Discovery Learning Project 🚀

Welcome to the STM32F407G Discovery Board Learning Repository!  
This is a structured, progressive learning project that starts with the **basics of embedded systems** using STM32F4 and goes all the way to **interfacing external peripherals and building live mini-projects**.

---

## 📁 Repository Structure

```bash
STM32F407_Learning/
│
├── 01_Basics/
│   ├── Blink_LED/
│   ├── Button_Input/
│   └── Delay_Function/
│
├── 02_Peripherals/
│   ├── GPIO/
│   ├── LCD_16x2/
│   ├── Motor_Driver_L298N/
│   ├── Keypad_4x4/
│   ├── UART/
│   ├── I2C/
│   ├── SPI/
│   ├── STM_to_Arduino_UART/
│   ├── ADC/
│   ├── DAC/
│   ├── Interrupts/
│   │   ├── External/
│   │   └── Internal/
│   ├── PWM/
│   ├── PWM_Intensity_Control/
│   └── Timer_100ms/
│
├── 03_Projects/
│   ├── I2C_LCD_PCF8574/
│   └── MPU6050_Raw_Read/
│
├── lib/
│   └── Custom Drivers and Utilities
│
├── Discovery-pinout.png
├── stm32f4-mems.png
├── .gitignore
├── README.md
└── LICENSE
```

## 🧠 What You'll Learn

This project is designed to build your embedded systems skills from the ground up:
---

### 🟢 Basic Level
- How to blink an LED
- Using onboard buttons
- Creating delay functions using timers
- GPIO read/write
- Interfacing with:
- 16x2 LCD (8 bit and 4 bit)
- L298N Motor Driver
- 4x4 Matrix Keypad

### 🔵 Intermediate Level
- UART Serial Communication
- I2C Protocol
- SPI Protocol
- STM32-to-Arduino UART communication
- ADC (Analog to Digital Conversion)
- DAC (Digital to Analog Conversion)
- External Interrupts (e.g., button press)
- Internal Interrupts (e.g., timer overflow)
- PWM Generation
- PWM Intensity Control
- Timer to generate precise 100ms intervals

### 🔴 Advanced / Project Level
- Project 1: Displaying messages on I2C LCD (PCF8574)
- Project 2: Reading raw sensor data from MPU6050 (accelerometer + gyroscope)

---

## 🛠️ Tools & Technologies
- Microcontroller: STM32F407G-DISC1
- IDE: STM32CubeIDE
- Programmer: ST-Link (onboard)
- Language: C
- Libraries: CMSIS, HAL
- Debugger: ST-Link Utility

---

## 🚀 Getting Started
📦 Prerequisites:

- STM32F407 Discovery Board
- STM32CubeIDE installed
- ST-Link USB drivers
- Basic knowledge of C programming


## 🔧 Setup

1. Clone the repository:
```bash
git clone https://github.com/tombstone-1/STM32F407G-Discovery-Learning-Project.git
```

2. Open project in  **STM32CubeIDE**, and import the folders as existing projects.
3. Connect your board via USB.
4. Build and flash the desired example or project.

## 📚 References

- STM32F407 Datasheet
- STM32CubeIDE Documentation
- MPU6050 Register Map
- PCF8574 Datasheet

## License

This project is released under the MIT License for all original code written by the author.

Note: STM32CubeIDE-generated code, including HAL drivers and system files, are licensed under STMicroelectronics' SLA0048 license. See /Drivers and /Startup folders for details.