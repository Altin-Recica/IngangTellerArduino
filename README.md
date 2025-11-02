# Store Security (Entrance Counter) with Arduino

This Arduino project counts the number of people entering and leaving a space and provides visual and audible feedback when the maximum capacity is reached.

## Features

* **Set maximum capacity**: Press `button_0` to increase the value and `button_1` to confirm and start the counter.
* **Count entries and exits**: One sensor increments the counter (entry), the other decrements it (exit).
* **Display**: 4-digit 7-segment display shows the current counter or “OVERFLOW” when capacity is reached.
* **LED indication**:

  * 1–25% → LED1 on
  * 26–50% → LED1+2
  * 51–75% → LED1+2+3
  * 76–100% → LED1+2+3+4
* **Buzzer**: Sounds when the maximum capacity is reached; pitch adjustable with a potentiometer.
* **Struct `TOESTAND`**: Tracks `max`, `counter`, and `seconds`.
* **Dynamic array**: Records every change in the counter for logging.
* **Serial monitor**: Continuously displays the current counter, max, and time.

## Hardware

* Arduino (e.g., Uno)
* Multifunction shield with:

  * 4-digit 7-segment display
  * 4 LEDs
  * 3 buttons
  * Potentiometer
  * Buzzer
* Two digital sensors or HC-SR04 ultrasonic sensors

## Software Overview

* Interrupts for buttons and sensors
* Timers for seconds and automatic reset
* Use of pointers and functions with pass-by-value and pass-by-reference
* Dynamic memory allocation (`malloc`/`calloc`/`free`)
* Arrays for e.g., buzzer frequencies
* Custom libraries for shield functionalities
