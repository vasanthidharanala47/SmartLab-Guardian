# SMARTLAB GUARDIAN
### Secure and Automated Laboratory Control System

<p align="center">
  <img src="https://img.shields.io/badge/Controller-LPC2148-blue?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Architecture-ARM7-orange?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Language-Embedded%20C-green?style=for-the-badge" />
</p>

<p align="center">
  <b>Password Authentication | RTC Scheduling | IR Remote Control | Emergency Protection</b>
</p>

---

## 1. Project Overview

**SmartLab Guardian** is a microcontroller-based laboratory automation and security system developed using the **NXP LPC2148 ARM7 microcontroller**.

The main objective of this project is to provide secure laboratory access, automate equipment operation based on predefined time schedules, and implement an emergency response mechanism.

The system uses a 4×4 matrix keypad for password authentication, an internal Real-Time Clock (RTC) for time-based access control, an infrared TV remote for equipment control, and external interrupts for emergency handling.

An LCD displays system information, authentication status, time, and equipment status.

## 2. Key Features

- **Password Authentication:** Provides secure access using a 4×4 matrix keypad.
- **RTC-Based Scheduling:** Controls equipment operation according to predefined time intervals.
- **IR Remote Control:** Allows equipment operation using an infrared TV remote.
- **LCD Display:** Displays menus, time, authentication messages, and equipment status.
- **Emergency Interrupt:** Provides high-priority emergency handling using EINT0.
- **RTC Time Editing:** Allows date and time modification through EINT1.
- **Equipment Status Monitoring:** Displays the status of two controlled output channels.
- **Buzzer Indication:** Provides an audible warning during emergency conditions.

## 3. System Block Diagram

The LPC2148 acts as the central processing unit. It receives inputs from the keypad, switches, and IR receiver, processes the information, and controls the LCD, LEDs, and buzzer.

```mermaid
flowchart TB

    subgraph INPUT["INPUT SECTION"]
        A["4×4 Matrix Keypad"]
        B["Emergency Switch"]
        C["RTC Edit Switch"]
        D["IR Receiver (TSOP1738)"]
        E["TV Remote"]
    end

    subgraph PROCESSING["PROCESSING UNIT"]
        F["NXP LPC2148<br/>ARM7 Microcontroller"]
        G["Internal Real-Time Clock"]
    end

    subgraph OUTPUT["OUTPUT SECTION"]
        H["16×2 LCD Display"]
        I["LED 1 - Equipment 1"]
        J["LED 2 - Equipment 2"]
        K["Buzzer"]
    end

    A --> F
    B --> F
    C --> F
    E --> D
    D --> F
    G <--> F

    F --> H
    F --> I
    F --> J
    F --> K
```

**Figure 1:** Functional block diagram of SmartLab Guardian.

## 4. Hardware Requirements

| Component | Description |
|---|---|
| LPC2148 | ARM7 Microcontroller |
| 16×2 LCD | Display Unit |
| 4×4 Matrix Keypad | Password and Menu Input |
| TSOP1738 | IR Receiver |
| TV Remote | Wireless Control |
| LED 1 and LED 2 | Equipment Status Indicators |
| Buzzer | Emergency Alert |
| Push Buttons | Emergency and RTC Editing |
| Power Supply | Circuit Power |

## 5. Software Requirements

| Software | Purpose |
|---|---|
| Embedded C | Firmware Development |
| Keil uVision | Code Development and Compilation |
| Flash Magic | Programming LPC2148 |
| Proteus (if used) | Circuit Simulation |

## 6. Pin Configuration

The following pin assignments were used during project development.

| Device | LPC2148 Pin |
|---|---|
| Keypad Row 1 | P1.16 |
| Keypad Row 2 | P1.17 |
| Keypad Row 3 | P1.18 |
| Keypad Row 4 | P1.19 |
| Keypad Column 1 | P1.20 |
| Keypad Column 2 | P1.21 |
| Keypad Column 3 | P1.22 |
| Keypad Column 4 | P1.23 |
| LED 1 | P0.22 |
| LED 2 | P0.21 |
| Buzzer | P0.19 |
| Emergency Switch | P0.1 / EINT0 |
| RTC Edit Switch | P0.3 / EINT1 |

**Note:** Verify the LCD and TSOP1738 signal connections against the final hardware circuit before adding their pin assignments.

## 7. Working Principle

### Step 1: System Initialization

- Initialize the LPC2148 peripherals.
- Configure GPIO pins.
- Initialize LCD and keypad.
- Initialize the internal RTC.
- Configure external interrupts.
- Set the output devices to their initial safe states.

### Step 2: Password Authentication

- The LCD prompts the user to enter a password.
- The user enters the password through the 4×4 keypad.
- The controller validates the entered password.
- If the password is incorrect, access is rejected.
- If the password is correct, the system proceeds to the authorized operating flow.

### Step 3: RTC-Based Access Control

- The LPC2148 reads the current time from its internal RTC.
- The current time is compared with the configured access time.
- Equipment operation is permitted during the allowed period.
- Normal equipment activation is denied outside the permitted period.

### Step 4: Equipment Control Using IR Remote

- The TV remote transmits an infrared signal.
- The TSOP1738 receiver detects the signal.
- The LPC2148 decodes the RC5 command.
- Based on the received command, the corresponding equipment output is controlled.
- The LCD displays the equipment status.

### Step 5: RTC Time and Date Editing

- The RTC edit switch activates the EINT1 interrupt.
- The system enters the RTC editing flow.
- The user can modify the required date and time fields using the keypad.
- The updated values are written to the internal RTC.

### Step 6: Emergency Handling

- The emergency switch activates EINT0.
- Emergency handling receives priority over normal operation.
- LED1 and LED2 are turned OFF.
- The buzzer is activated.
- Normal equipment ON commands are blocked while the emergency condition remains active.

## 8. System Flowchart

```mermaid
flowchart TD

    A([START]) --> B["Initialize LPC2148"]
    B --> C["Initialize LCD, Keypad, RTC and IR"]
    C --> D["Configure External Interrupts"]
    D --> E["Enter Password"]

    E --> F{"Password Correct?"}

    F -->|No| G["Display Access Denied"]
    G --> E

    F -->|Yes| H["Read RTC Time"]
    H --> I{"Within Allowed Time?"}

    I -->|No| J["Display Access Restricted"]
    J --> H

    I -->|Yes| K["Display Main Menu"]

    K --> L["Read Keypad / IR Command"]
    L --> M{"Emergency Active?"}

    M -->|Yes| N["LED1 OFF, LED2 OFF<br/>Buzzer ON"]
    N --> O["Block Normal ON Commands"]

    M -->|No| P{"Valid Command?"}
    P -->|Yes| Q["Control Equipment"]
    P -->|No| K

    Q --> R["Update LCD Status"]
    R --> K

    O --> K
```

## 9. Project Output

The following section is reserved for actual hardware output photographs.

**Replace the image filenames with your own photographs.**

### 9.1 Hardware Setup

![Hardware Setup](Hardware/Images/Hardware_Setup.jpg)

### 9.2 LCD Display

![LCD Display](Hardware/Images/LCD_Display.jpg)

### 9.3 Keypad Authentication

![Keypad Output](Hardware/Images/Keypad_Output.jpg)

### 9.4 Equipment Control

![Equipment Output](Hardware/Images/Equipment_Output.jpg)

### 9.5 Emergency Condition

![Emergency Output](Hardware/Images/Emergency_Output.jpg)

> Add your actual project photographs inside the `Hardware/Images/` folder using the same filenames, or update the image paths above.

## 10. Testing and Validation

| Test Case | Expected Result |
|---|---|
| Power ON | LCD initializes and outputs enter safe state |
| Correct Password | Authentication succeeds |
| Incorrect Password | Access denied |
| Allowed RTC Time | Equipment operation permitted |
| Outside RTC Time | Equipment activation restricted |
| Valid IR Command | Corresponding output responds |
| Emergency Switch | Both LEDs OFF and buzzer ON |
| RTC Edit Switch | RTC editing mode requested |
| IR ON During Emergency | Equipment remains OFF |

## 11. Future Enhancements

- Add multiple user authentication.
- Implement access event logging.
- Add non-volatile storage for settings.
- Integrate a watchdog timer.
- Add a hardware-independent emergency shutdown circuit.
- Replace demonstration LEDs with appropriately isolated equipment control modules.

## 12. Project Documentation

Complete project documentation, including system architecture, hardware requirements, pin configuration, software design, algorithms, and testing details:

[View Complete Project Documentation](Documentation/SmartLab_Guardian_Complete_Project_Documentation.pdf)

## 13. Author

**Vasanthi Dharanala**

Embedded Systems | ARM7 | LPC2148 | Embedded C

---

<p align="center">
  <b>SMARTLAB GUARDIAN</b><br>
  Secure and Automated Laboratory Control System
</p>
