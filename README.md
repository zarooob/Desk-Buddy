# Desk Buddy 🤖

A little desk companion with an animated face that reacts to you. Built with an Arduino Mega, a 16x2 LCD, an ultrasonic sensor and a buzzer.

▶️ **[Try it in your browser on Wokwi]([https://wokwi.com/projects/482493597089247233])**

<img width="2880" height="1800" alt="image" src="https://github.com/user-attachments/assets/e9ea0699-e8e0-4e61-b0a3-d02a8e06a193" />


## What it does

Desk Buddy uses an ultrasonic sensor to measure how far away you are, and changes its mood:

| Distance | Mood |
|---|---|
| Nobody nearby (over 100 cm) | 😴 Sleepy, then 😠 grumpy if ignored for 15 seconds |
| In front of it (20–100 cm) | 👀 Awake and smiling, blinks every few seconds |
| Very close (under 20 cm) | 😮 Surprised with a little chirp, then 💖 heart eyes if you stay for 5 seconds |

## Hardware

- Arduino Mega 2560
- LCD1602 (16x2 character display)
- HC-SR04 ultrasonic distance sensor
- Passive buzzer
- Breadboard and jumper wires
- 10k potentiometer (screen contrast)
- 220Ω resistor (backlight)

## Wiring

| Component | Pin | Arduino Mega |
|---|---|---|
| LCD | RS, E | 7, 8 |
| LCD | D4, D5, D6, D7 | 9, 10, 11, 12 |
| LCD | VSS, RW, K | GND |
| LCD | VDD, A | 5V |
| Ultrasonic | TRIG, ECHO | 6, 5 |
| Ultrasonic | VCC, GND | 5V, GND |
| Buzzer | + / − | 4, GND |

## How it works

- **Custom characters:** each eye is a 5x8 pixel design stored as binary, with 8 designs in total (open, closed, sleepy, surprised, heart, grumpy and two halves of a smile).
- **Distance sensing:** the sensor sends an ultrasonic pulse and times the echo. Dividing the time by 58 converts it to centimetres.
- **Non-blocking timing:** blinking and mood timers use `millis()` instead of `delay()`, so the robot keeps checking the sensor and reacts instantly.
- **State tracking:** it remembers its last mood so the chirp only plays once when it becomes surprised, not on repeat.

## What I learned

- **How wiring actually works.** Every part needs power, ground and signal wires to make a complete circuit. Working through the LCD's 16 pins one by one finally made that click for me.
- **Drawing with binary.** Each character on the screen is a 5x8 grid, and you design it by writing 1s and 0s for which dots are on. Designing the eyes, hearts and smile this way was my favourite part.
- **Making it feel alive.** I learned why `delay()` freezes everything, and how using `millis()` as a timer lets it blink and react to you at the same time.
- Honestly, I found the whole thing really fun. Seeing it go from a blank screen to a little character that gets grumpy when you ignore it was so cool.

## Real build

After testing in Wokwi, I built it with my Elegoo Mega kit. The real build needed two extra parts the simulation didn't: a potentiometer to set the screen contrast and a resistor for the backlight.

The main bug I hit was a wire one column off on the breadboard, which sent the contrast signal to the wrong LCD pin. Tracking that down taught me to check wiring pin by pin.


https://github.com/user-attachments/assets/45f2ad56-7b28-40cf-930e-69a74cabccb2

<img width="2160" height="2880" alt="DeskBuddy" src="https://github.com/user-attachments/assets/668fee41-8851-42fa-9689-bd8f57f2949f" />


## Next steps

- [ ] Design and 3D print a case in Tinkercad
