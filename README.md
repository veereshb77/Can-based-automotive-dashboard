# Can-based-automotive-dashboard
CAN-Based Automotive Dashboard using PIC18F4580 microcontrollers and Embedded C. Implemented multi-ECU communication using CAN protocol to monitor vehicle speed, RPM, gear position, and turn indicators in real time.
# CAN-Based Automotive Dashboard

## 📌 Project Overview
The CAN-Based Automotive Dashboard is an embedded systems project developed using **PIC18F4580 microcontrollers and Embedded C**. It uses three Electronic Control Units (ECUs) communicating through the CAN (Controller Area Network) protocol to monitor and display vehicle parameters in real time.

## 🚗 Features
- **Speed Monitoring:** Reads analog input using ADC and displays vehicle speed.
- **Gear Position Detection:** Detects gear positions using a matrix keypad.
- **RPM Monitoring:** Reads engine RPM values and transmits them through CAN.
- **Turn Indicators:** Supports Left, Right, OFF, and Hazard modes.
- **CAN Communication:** Enables data exchange between three ECUs using unique message IDs.
- **Dashboard Display:** Displays speed, RPM, gear position, and turn indicator status on a 16x2 Character LCD.
- **Timer Interrupts:** Controls indicator blinking functionality.

## 🔧 Hardware Components
- PIC18F4580 Microcontrollers (3 ECUs)
- 16x2 Character LCD (CLCD)
- Matrix Keypad
- ADC Input
- CAN Communication Interface

## 💻 Software & Technologies
- Embedded C
- MPLAB X IDE
- XC8 Compiler
- PIC18F4580
- CAN Protocol
- ADC
- Timer0 and Interrupts
- GPIO

## 🏗️ System Architecture

The project is divided into three ECUs:

| ECU | Functionality |
|---|---|
| ECU 1 | Speed monitoring and gear position detection |
| ECU 2 | RPM monitoring and turn indicator control |
| ECU 3 | Receives CAN messages and updates the dashboard display |

## 📡 CAN Message IDs

| Parameter | CAN Message ID |
|---|---|
| Speed | 0x10 |
| Gear | 0x20 |
| RPM | 0x30 |
| Engine Temperature | 0x40 |
| Indicator | 0x50 |

## ⚙️ Working Principle
1. ECU 1 reads speed and gear position inputs.
2. ECU 2 reads RPM and processes indicator inputs.
3. Both ECUs transmit the corresponding data through CAN communication.
4. ECU 3 receives CAN messages and identifies them using message IDs.
5. The dashboard updates the LCD with the received vehicle information.
6. Timer0 interrupt functionality is used for indicator blinking.

## 📂 Project Structure

```text
CAN-Based-Automotive-Dashboard/
│
├── ECU_01.X/
│   ├── adc.c / adc.h
│   ├── can.c / can.h
│   ├── clcd.c / clcd.h
│   ├── ecu1_sensor.c / ecu1_sensor.h
│   ├── matrix_keypad.c / matrix_keypad.h
│   └── main.c
│
├── ECU_02.X/
│   ├── adc.c / adc.h
│   ├── can.c / can.h
│   ├── clcd.c / clcd.h
│   ├── ecu2_sensor.c / ecu2_sensor.h
│   ├── matrix_keypad.c / matrix_keypad.h
│   └── main.c
│
└── ECU_03.X/
    ├── can.c / can.h
    ├── clcd.c / clcd.h
    ├── ecu_03.c / ecu_03.h
    ├── timer.c / timer.h
    ├── isr.c
    └── main.c
```

## 🎯 Learning Outcomes
- Understanding multi-ECU automotive architecture.
- Practical implementation of CAN communication.
- PIC18F4580 peripheral interfacing.
- ADC, LCD, and matrix keypad interfacing.
- Embedded C programming and interrupt handling.
- Real-time data transmission and monitoring.

## 👨‍💻 Author
**Veereshkumar Benakanahalli**

Electronics and Communication Engineering  
GitHub: [veereshb77](https://github.com/veereshb77)

---

⭐ If you find this project useful, consider giving the repository a star!
