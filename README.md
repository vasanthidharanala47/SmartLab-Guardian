# 🔐 SmartLab Guardian: Secure and Automated Laboratory Control System

### Intelligent Laboratory Automation Using LPC2148 ARM7 Microcontroller

<p align="center">

**LPC2148 | ARM7 | Embedded C | Keil µVision | RTC | IR Communication | External Interrupts**

</p>

---

## 📌 Project Overview

SmartLab Guardian is an embedded systems project developed using the **LPC2148 ARM7 microcontroller** to automate laboratory operations, improve security, and ensure equipment safety.

The system integrates password-based authentication, RTC-based scheduling, infrared remote control, emergency shutdown, and real-time system monitoring into a single platform.

The project is designed to reduce manual intervention, prevent unauthorized equipment usage, minimize energy wastage, and improve laboratory operational efficiency.

---

## 🎯 Project Objectives

- Implement password-based laboratory access control using a keypad.
- Perform automatic equipment operation using RTC-based scheduling.
- Implement infrared communication using a TV remote and TSOP1738 IR receiver.
- Enable supervisory control of laboratory equipment.
- Implement emergency shutdown using external interrupts.
- Configure RTC date and time through an interrupt-driven editing menu.
- Display real-time system information using an LCD.
- Provide visual and audible warning indications.
- Improve laboratory security and energy efficiency.

---

## 🧠 System Block Diagram

The following block diagram represents the overall architecture of the SmartLab Guardian system and the interfacing of peripherals with the LPC2148 microcontroller.

![SmartLab Guardian Block Diagram](IMAGES/block_diagram.png)

### System Components

| Component | Function |
|---|---|
| LPC2148 | Main ARM7 microcontroller |
| Internal RTC | Maintains current date and time |
| Keypad | Password authentication and user input |
| LCD | Displays system status and information |
| TSOP1738 | Receives infrared remote signals |
| TV Remote | Supervisory equipment control |
| Emergency Switch | Activates emergency shutdown |
| RTC Edit Switch | Activates RTC configuration mode |
| External Interrupts | Handles emergency and RTC editing requests |
| LED 1 | Represents laboratory Device 1 |
| LED 2 | Represents laboratory Device 2 |
| Buzzer | Provides audible warning indications |
| Relay Driver | Supports electrical equipment switching |

---

## 🔄 Working Principle

The SmartLab Guardian system operates based on four major mechanisms:

- 🔑 **Password Authentication**
- 🕒 **RTC-Based Scheduling**
- 📡 **Infrared Remote Control**
- 🚨 **Interrupt-Driven Emergency Shutdown**

### 1. Password Authentication

- The user enters a password using the keypad.
- The system verifies the entered password.
- If the password is correct, the system proceeds to check the authorized operating time.
- If the password is incorrect, access is denied.
- The authentication status is displayed on the LCD.

### 2. RTC-Based Scheduling

- The internal RTC continuously maintains the current date and time.
- The system compares the current time with the predefined laboratory operating boundaries.
- Equipment operation is permitted only during authorized operating hours.
- Equipment access is restricted outside the configured time boundaries.

### 3. Infrared Remote Control

- A standard TV remote is used as a supervisory control device.
- The TSOP1738 IR receiver receives infrared signals from the remote.
- The LPC2148 processes the received commands.
- Authorized users can switch laboratory devices ON and OFF.
- LEDs represent the controlled laboratory equipment.

### 4. Emergency Shutdown

- An emergency switch is connected to an external interrupt.
- When the emergency switch is activated, the system immediately shuts down laboratory equipment.
- The buzzer is activated to provide an audible warning.
- The LCD displays an emergency notification.
- Equipment operation is stopped during an emergency.

### 5. RTC Configuration

- A separate external interrupt activates RTC editing mode.
- The administrator can modify the current date and time.
- The updated values are stored in the RTC registers.
- The system returns to normal operation after exiting editing mode.

---

## 🔀 System Flowchart

```mermaid
flowchart TD
    A([Power ON]) --> B[Initialize LPC2148]
    B --> C[Initialize RTC, LCD, Keypad, IR and GPIO]
    C --> D[Enter Password]
    D --> E{Password Valid?}

    E -- No --> F[Access Denied]
    F --> D

    E -- Yes --> G[Read Current RTC Time]
    G --> H{Within Authorized Hours?}

    H -- No --> I[Restrict Equipment Operation]
    I --> G

    H -- Yes --> J[Enable Supervisory Control]
    J --> K[Receive IR Remote Command]
    K --> L[Control Device 1 or Device 2]
    L --> M[Update LCD Status]
    M --> G

    N[Emergency Interrupt] --> O[Turn OFF All Devices]
    O --> P[Activate Buzzer]
    P --> Q[Display Emergency Message]

    R[RTC Edit Interrupt] --> S[Enter RTC Editing Mode]
    S --> T[Modify Date and Time]
    T --> G
```

---

## 📋 System Decision Table

| Authentication | Operating Time | Emergency | System Status |
|---|---|---|---|
| Invalid | Any | No | Access Denied |
| Valid | Outside boundaries | No | Equipment Restricted |
| Valid | Within boundaries | No | Control Enabled |
| Valid | Within boundaries | Yes | Emergency Shutdown |
| Any | Any | Yes | All Devices OFF |

---

## ⚙️ Hardware Requirements

| Component | Description |
|---|---|
| LPC2148 | ARM7TDMI-S Microcontroller |
| LCD | System information display |
| Keypad | Password and configuration input |
| LEDs | Laboratory equipment representation |
| TSOP1738 | Infrared signal receiver |
| TV Remote | Wireless supervisory control |
| Buzzer | Audible emergency warning |
| Switches | Emergency shutdown and RTC editing |
| Relay Driver | Electrical equipment control |
| 32.768 kHz Crystal | RTC clock source |
| Power Supply | Hardware operation |

---

## 💻 Software Requirements

- Embedded C Programming
- Keil µVision IDE
- Keil C Compiler
- Flash Magic
- LPC2148 Development Board

---

## 🔌 Hardware Interfacing

### 1. LPC2148 Microcontroller

The LPC2148 is a 32-bit ARM7TDMI-S based microcontroller used as the central processing unit of the project.

The following peripherals are utilized:

- General Purpose Input/Output (GPIO)
- Real-Time Clock (RTC)
- External Interrupt Controller (VIC)
- External Interrupts
- Timers
- Pin Connect Block

### 2. Keypad Interfacing

The keypad is used for:

- Password entry.
- User authentication.
- RTC configuration.
- Menu navigation.

### 3. LCD Interfacing

The LCD continuously displays system information such as:

- Current time and date.
- Authentication status.
- Access granted or denied messages.
- Device ON/OFF status.
- Emergency notifications.
- RTC editing menu.

### 4. RTC Interfacing

The internal RTC maintains the following parameters:

- Seconds
- Minutes
- Hours
- Day
- Date
- Month
- Year

The RTC is used to determine whether the current time is within the authorized laboratory operating boundaries.

### 5. IR Receiver Interfacing

The TSOP1738 IR receiver receives infrared signals transmitted by the TV remote.

The received commands are processed by the microcontroller to control laboratory devices.

| Remote Command | Operation |
|---|---|
| Device 1 ON | Activates Device 1 |
| Device 1 OFF | Deactivates Device 1 |
| Device 2 ON | Activates Device 2 |
| Device 2 OFF | Deactivates Device 2 |

### 6. External Interrupt Interfacing

Two external interrupts are used in this project.

| Interrupt | Function |
|---|---|
| External Interrupt 1 | Emergency shutdown |
| External Interrupt 2 | RTC editing mode |

### 7. LED Interfacing

LEDs represent laboratory electrical equipment.

| Component | Representation |
|---|---|
| LED 1 | Laboratory Device 1 |
| LED 2 | Laboratory Device 2 |

### 8. Buzzer Interfacing

The buzzer provides an audible warning during emergency conditions.

---

## 🚨 Emergency Shutdown Logic

The emergency shutdown mechanism has the highest operational priority.

```c
if(emergency_flag)
{
    DEVICE1_OFF();
    DEVICE2_OFF();
    BUZZER_ON();
}
```

The above code represents the conceptual emergency shutdown logic.

When an emergency occurs:

1. All connected devices are turned OFF.
2. The buzzer is activated.
3. The LCD displays an emergency message.
4. Normal equipment operation is restricted.

---

## 🕒 RTC Configuration Menu

The RTC editing menu allows administrators to modify individual date and time parameters.

| Option | Parameter |
|---|---|
| 1 | Hour |
| 2 | Minute |
| 3 | Second |
| 4 | Day |
| 5 | Date |
| 6 | Month |
| 7 | Year |
| 8 | Exit |

---

## 🖥️ LCD Display Operation

The LCD displays different messages depending on the current system state.

| System Condition | Display Message |
|---|---|
| System Startup | SmartLab Guardian |
| Authentication | Enter Password |
| Correct Password | Access Granted |
| Incorrect Password | Access Denied |
| Unauthorized Time | Access Restricted |
| Device Activated | Device ON |
| Device Deactivated | Device OFF |
| Emergency | Emergency Shutdown |
| RTC Configuration | RTC Edit Mode |

*The messages above are representative examples.*

---

## ✨ Key Features

| Feature | Description |
|---|---|
| Password Authentication | Prevents unauthorized laboratory access |
| RTC Scheduling | Time-based equipment operation |
| IR Remote Control | Wireless supervisory control |
| Emergency Shutdown | Interrupt-driven equipment shutdown |
| RTC Editing | Configurable date and time |
| LCD Display | Real-time system monitoring |
| LED Indication | Visual device status |
| Buzzer Alert | Audible emergency warning |
| External Interrupts | Immediate event handling |
| Embedded C | Modular microcontroller programming |
| Energy Efficiency | Restricts unnecessary equipment operation |

---

## 📸 Project Hardware Demonstration

### 1. Complete LPC2148 Hardware Setup

![Hardware Setup](IMAGES/hardware_setup.jpg)

### 2. Password Authentication

![Password Authentication](IMAGES/password_authentication.jpg)

### 3. RTC Time and Date Display

![RTC Display](IMAGES/rtc_display.jpg)

### 4. IR Remote Device Control

![IR Remote Control](IMAGES/ir_remote_control.jpg)

### 5. Emergency Shutdown

![Emergency Shutdown](IMAGES/emergency_shutdown.jpg)

### 6. RTC Editing Mode

![RTC Editing](IMAGES/rtc_editing.jpg)

---

## 📂 Repository Structure

```text
SmartLab-Guardian-LPC2148/
│
├── EXTERNAL_INTERRUPT/
│   └── External interrupt driver files
│
├── KEYPAD/
│   └── Keypad driver files
│
├── LCD/
│   └── LCD driver files
│
├── RTCFILES/
│   └── RTC driver files
│
├── IR_RECEIVER/
│   └── IR communication driver files
│
├── GPIO/
│   └── GPIO driver files
│
├── DELAY/
│   └── Delay driver files
│
├── IMAGES/
│   ├── block_diagram.png
│   ├── hardware_setup.jpg
│   ├── password_authentication.jpg
│   ├── rtc_display.jpg
│   ├── ir_remote_control.jpg
│   ├── emergency_shutdown.jpg
│   └── rtc_editing.jpg
│
├── DOCUMENTATION/
│   └── SmartLab_Guardian.pdf
│
├── main.c
│
└── README.md
```

---

## 🚀 How to Run the Project

### Step 1: Clone the Repository

```bash
git clone https://github.com/your-username/SmartLab-Guardian-LPC2148.git
```

### Step 2: Open the Project

- Open Keil µVision IDE.
- Create or open the LPC2148 project.
- Add the required source and header files.
- Configure the target microcontroller as LPC2148.

### Step 3: Build the Project

- Compile the Embedded C source files.
- Resolve any compilation errors.
- Generate the HEX file.

### Step 4: Flash the Microcontroller

- Connect the LPC2148 development board to the computer.
- Open Flash Magic.
- Select the LPC2148 microcontroller.
- Select the appropriate COM port.
- Load the generated HEX file.
- Program the microcontroller.

### Step 5: Execute the Project

- Power ON the development board.
- Enter the password using the keypad.
- Verify the authorized operating time.
- Control laboratory devices using the TV remote.
- Test the emergency shutdown switch.
- Verify RTC configuration mode.

---

## 🌍 Applications

- Educational laboratories.
- Engineering colleges.
- Research laboratories.
- Industrial training centers.
- Smart campus environments.
- Automated equipment management systems.
- Secure laboratory management systems.

---

## 📈 Advantages

- Improved laboratory security.
- Reduced unauthorized equipment usage.
- Reduced energy wastage.
- Real-time equipment monitoring.
- Immediate emergency shutdown.
- Wireless supervisory control.
- Easy RTC configuration.
- Cost-effective embedded system.
- Scalable and modular architecture.

---

## 🚀 Future Enhancements

- IoT-based laboratory monitoring.
- Mobile application integration.
- RFID-based authentication.
- Biometric authentication.
- Cloud-based activity logging.
- Energy consumption monitoring.
- Automatic fault detection.
- Wireless equipment monitoring.
- Multi-user access management.

---

## 👨‍💻 Author

**Vasanthi Dharanala**

Embedded Systems | ARM7 | LPC2148 | Embedded C | Microcontroller Programming

---

## 📜 Project Documentation

[View Project Documentation](DOCUMENTATION/SmartLab_Guardian.pdf)

---

⭐ If you find this project useful, consider giving this repository a star!

**Building Secure and Intelligent Embedded Systems with ARM7.**
