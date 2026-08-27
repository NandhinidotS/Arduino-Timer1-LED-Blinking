# Arduino Timer1 LED Blinking

## 📌 Project Overview

This project demonstrates **hardware timer operation** using **Timer1** of an Arduino Uno.

The project configures **Timer1 in CTC (Clear Timer on Compare Match) mode** to generate a precise timing interval. When the timer reaches the configured compare value, a **Timer1 Compare Match A interrupt** is triggered and the LED state is toggled.

The complete project was designed and tested using **Tinkercad Circuits**.

---

## 🎯 Project Objective

The main objective is to understand how a microcontroller's **hardware timer** can be used to generate periodic events without continuously checking the timer inside the `loop()` function.

In this project:

- Timer1 is configured in **CTC Mode**
- A **1024 prescaler** is used
- The compare value is set to **15624**
- A **Timer1 Compare Match A interrupt** is enabled
- The LED is connected to **Digital Pin 8**
- The LED toggles approximately every **1 second**

---

## 🧠 What is a Timer?

A **hardware timer** is a peripheral inside a microcontroller that counts clock pulses independently of the main program.

Instead of using `delay()`, a timer can generate an **interrupt** when a specific count is reached.

This allows the microcontroller to perform precise timing operations while keeping the main `loop()` free for other tasks.

---

## ⚙️ Timer1 Configuration

The Arduino Uno uses the **ATmega328P** microcontroller, which contains multiple hardware timers.

This project uses **Timer1**, which is a **16-bit timer**.

| Parameter | Configuration |
|---|---|
| Timer | Timer1 |
| Timer Size | 16-bit |
| Mode | CTC |
| Prescaler | 1024 |
| Compare Register | OCR1A |
| Compare Value | 15624 |
| Interrupt | Timer1 Compare Match A |
| LED Pin | Digital Pin 8 |
| CPU Clock | 16 MHz |

---

## ⏱️ Understanding the Prescaler

A **prescaler** is a clock divider between the microcontroller's **CPU clock** and the **timer**.

It divides the incoming clock pulses before they reach the timer.

The Arduino Uno operates at a **16 MHz CPU clock**.

**CPU Clock = 16,000,000 Hz**

For Timer1, the available prescaler values are:

| Prescaler | Timer Frequency | Timer Speed |
|---:|---:|---|
| 1 | 16,000,000 Hz | Very High |
| 8 | 2,000,000 Hz | High |
| 64 | 250,000 Hz | Medium |
| 256 | 62,500 Hz | Low |
| 1024 | 15,625 Hz | Very Low |

### How Prescaler Works

The prescaler divides the CPU clock before supplying clock pulses to the timer.

For example, with a prescaler of **1024**:

**Timer Frequency = 16,000,000 / 1024**

**Timer Frequency = 15,625 Hz**

Therefore, Timer1 receives **15,625 clock pulses per second**.

### Small vs Large Prescaler

A **small prescaler** divides the clock by a smaller value, so the timer receives clock pulses faster.

> **Small prescaler → Higher timer frequency → Faster counting**

A **large prescaler** divides the clock by a larger value, so the timer receives clock pulses more slowly.

> **Large prescaler → Lower timer frequency → Slower counting**

Therefore, increasing the prescaler allows the timer to count more slowly and makes it easier to generate longer time intervals.

---

## ❓ Why Did We Choose 1024?

The objective of this project is to generate an approximately **1-second timing interval**.

If we use a very small prescaler such as **1 or 8**, Timer1 counts extremely fast.

Using the maximum available prescaler of **1024** slows the timer down considerably.

With a prescaler of **1024**:

**Timer Frequency = 16,000,000 / 1024**

**Timer Frequency = 15,625 Hz**

The time for one timer count is:

**Timer Tick = 1 / 15,625**

**Timer Tick ≈ 64 µs**

For approximately 1 second:

**OCR1A = (16,000,000 / (1024 × 1)) - 1**

**OCR1A = 15,624**

Therefore, the project uses:

- **Prescaler = 1024**
- **Timer Frequency = 15,625 Hz**
- **Timer Tick ≈ 64 µs**
- **OCR1A = 15,624**
- **Compare Match Interval ≈ 1 second**

---

## 🔄 CTC Mode

**CTC** stands for **Clear Timer on Compare Match**.

In CTC mode, Timer1 continuously counts upward.

When the timer count reaches the value stored in the **OCR1A register**, a **Compare Match** occurs.

The timer then resets and starts counting again.

This creates a periodic timing event.

---

## 🔔 Timer Interrupt

The Timer1 Compare Match A interrupt is enabled using:

`TIMSK1 |= (1 << OCIE1A);`

Global interrupts are enabled using:

`sei();`

Whenever Timer1 reaches the compare value, the **Timer1 Compare Match A ISR** is executed.

The interrupt routine is:

`ISR(TIMER1_COMPA_vect)`

Inside the ISR, the LED state is toggled.

This means:

**LED OFF → LED ON**

**LED ON → LED OFF**

Therefore, the LED changes state approximately every **1 second**.

---

## 🔌 Circuit Connection

| Component | Arduino Pin |
|---|---|
| LED Anode (+) | Digital Pin 8 |
| LED Cathode (-) | GND through Resistor |

> **Note:** Use a suitable current-limiting resistor with the LED.

---

## 🛠️ Simulation Platform

### Tinkercad Circuits

The circuit was created and tested virtually using **Tinkercad Circuits**.

The simulation demonstrates:

- Timer1 configuration
- CTC mode
- Prescaler operation
- Compare match
- Timer interrupt
- LED state toggling

---

## 🧪 Expected Result

After starting the simulation:

1. Arduino configures Timer1.
2. Timer1 starts counting.
3. Timer1 counts using the selected **1024 prescaler**.
4. When the counter reaches **OCR1A = 15624**, a Compare Match occurs.
5. The Timer1 Compare Match interrupt is triggered.
6. The LED changes its state.
7. Timer1 starts counting again.
8. The process repeats continuously.

The LED therefore toggles approximately once every **1 second**.

---

## 🧮 Timer Calculation Summary

**CPU Clock = 16 MHz**

**Prescaler = 1024**

**Timer Frequency = 16,000,000 / 1024 = 15,625 Hz**

**Timer Tick = 1 / 15,625 ≈ 64 µs**

**OCR1A = 15,624**

**Compare Match Interval ≈ 1 second**

---

## 🧠 Key Learning

This project demonstrates:

- **Hardware Timer**
- **Timer1**
- **16-bit Timer**
- **CTC Mode**
- **Prescaler**
- **Clock Division**
- **Compare Match**
- **OCR1A Register**
- **Timer Interrupt**
- **Interrupt Service Routine (ISR)**
- **Register-Level Programming**
- **Non-blocking Timing**
- **Tinkercad Circuit Simulation**

---

## 🎥 Project Demonstration

📹 **Project Demonstration Video:**

[Watch the Arduino Timer1 LED Blinking Demonstration](https://drive.google.com/file/d/1ii1mMPskKKDX5aNS5fSyDk2ulb9-mWyY/view?usp=drivesdk)

---

## 🚀 Future Improvements

- Generate different time intervals using Timer1
- Control multiple LEDs using timer interrupts
- Use timer interrupts for periodic sensor readings
- Generate precise square-wave signals
- Interface timer-based events with sensors and other peripherals
