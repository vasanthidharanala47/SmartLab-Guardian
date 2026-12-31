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
| LED 1 | P0.4 |
| LED 2 | P0.5 |
| Buzzer | P0.6|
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

### 8.1 Main Operating Flow

```mermaid
%%{init: {"theme":"base","flowchart":{"curve":"basis","nodeSpacing":50,"rankSpacing":45},"themeVariables":{"lineColor":"#64748b","fontSize":"15px"}}}%%
flowchart TD
    A(["🚀 START"]) ==> B["⚙️ Initialize System<br/>LCD · Keypad · RTC · IR · Interrupts"]
    B ==> C[/"🔑 Enter Password"/]
    C ==> D{"Password<br/>correct?"}
    D -- No --> E["⛔ Access Denied"]
    E -.-> C
    D == Yes ==> F["🕒 Read RTC Time"]
    F ==> G{"Within allowed<br/>time?"}
    G -- No --> H["🔒 Access Restricted"]
    H -.-> F
    G == Yes ==> I["📋 Main Menu"]
    I ==> J[/"📡 Read Keypad / IR Command"/]
    J ==> K{"Emergency<br/>active?"}
    K -- Yes --> L["🚫 Block ON Commands"]
    K == No ==> M{"Valid<br/>command?"}
    M == Yes ==> N["💡 Control Equipment"]
    N ==> O["🖥️ Update LCD Status"]
    O -.-> I
    L -.-> I
    M -- No --> I

    classDef start fill:#0f172a,stroke:#0f172a,color:#ffffff,stroke-width:2px
    classDef step fill:#eff6ff,stroke:#3b82f6,color:#0f172a,stroke-width:2px
    classDef ask fill:#fffbeb,stroke:#f59e0b,color:#0f172a,stroke-width:2px
    classDef good fill:#ecfdf5,stroke:#10b981,color:#0f172a,stroke-width:2px
    classDef bad fill:#fef2f2,stroke:#ef4444,color:#0f172a,stroke-width:2px

    class A start
    class B,C,F,I,J step
    class D,G,K,M ask
    class N,O good
    class E,H,L bad
```

### 8.2 Interrupt Handling

```mermaid
%%{init: {"theme":"base","themeVariables":{"lineColor":"#64748b","fontSize":"15px"}}}%%
flowchart LR
    A(["🚨 EINT0<br/>Emergency Switch"]) ==> B["LED1 & LED2 OFF<br/>Buzzer ON"] ==> C["Block ON Commands"]
    D(["✏️ EINT1<br/>RTC Edit Switch"]) ==> E["Edit Date & Time<br/>using Keypad"] ==> F["Save to RTC"]

    classDef red fill:#fef2f2,stroke:#ef4444,color:#0f172a,stroke-width:2px
    classDef purple fill:#f5f3ff,stroke:#8b5cf6,color:#0f172a,stroke-width:2px

    class A,B,C red
    class D,E,F purple
```

**Figure 2:** Main operating flow and interrupt handling of SmartLab Guardian.

## 9 Project Hardware Demonstration

### 1. Complete LPC2148 Hardware Setup

![Hardware Setup](IMAGES/hardware_setup.jpg)

### 2. Password Authentication

![Password Authentication](IMAGES/password_authentication.jpg)

### 3. RTC Time and Date Display

![RTC Display](IMAGES/rtc_display.jpg)

### 4. IR Remote Device Control

![IR Remote Control](IMAGES/ir_remote_control.jpg)

### 5. Emergency Shutdown

![Emergency Shutdown](images/EMERGENCY_PROTEUS_SIMULATION.png)

### 6. RTC Editing Mode

![RTC Editing](images/RTC_EDIT.jpeg)

---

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

## 12. Author

**Vasanthi Dharanala**

Embedded Systems | ARM7 | LPC2148 | Embedded C

---

<p align="center">
  <b>SMARTLAB GUARDIAN</b><br>
</p>
