# Traffic Light System with Speed Detection (Arduino)

This project is a smart traffic light system built using an Arduino board, ultrasonic sensor, dual traffic lights, LCD display, and an ARGB LED strip.
It detects cars, measures their speed, and automatically adjusts the traffic light behavior for safer, smarter intersections.

## Features

**Dual Traffic Light System**  
Two independent traffic lights, each with:  
* Red LED  
* Yellow LED  
* Green LED  

They operate in a standard cycle, but react intelligently when a vehicle is detected.

**Car Detection (HC-SR04 Ultrasonic Sensor)**  
The system detects if an object (car) approaches within a threshold distance.
When a car is detected:  

* Traffic Light 1 → Immediate RED
* Traffic Light 2 → 2-second yellow flashing, then GREEN

**Speed Measurement**  
The ultrasonic sensor also measures speed of the approaching object by monitoring distance change over time.
Smoothed speed is calculated using a low-pass filter: smoothedSpeed = 0.1 * newSpeed + 0.9 * previousSpeed

**Real-Time LCD Display**  
A 1602A I2C LCD displays:  

Traffic System  
Speed: XX.X cm/s

**ARGB LED Strip “Speed Bar”**  
The WS2812B LED strip lights up based on speed:  

* Low speed → few LEDs on  
* High speed → many LEDs on  

All LEDs green for clarity. This creates an intuitive visual speed indicator.

## Hardware Used  
                      
* 1 Arduino board                       
* 6 LEDs (Red, Yellow, Green) (2 traffic lights)  
* 6 200Ω resistors	                     
* 1 HC-SR04 ultrasonic sensor	         
* 1 1602A LCD with I2C module	         
* 1 (10 LEDS) WS2812B ARGB strip	      
* 18 Jumper wires	                      

## How It Works ?  
1. Ultrasonic sensor checks distance
2. If distance < threshold (15 cm) → Car detected
3. Traffic lights react:
    - Light 1 → Red
    - Light 2 → Flash Yellow → Green
4. Speed is calculated and smoothed
5. LCD displays speed
6. ARGB strip lights up according to speed value

Everything is timed using millis() (non-blocking), so multiple systems run smoothly in parallel.
If car doesn't detected bıth traffic light system continue to work normally.