#include <Arduino.h>

// Define the GPIO pin connected to the HW-517 TRIG pin
const int pwmPin = 12;

// PWM properties for ESP32
const int freq = 5000;       // Frequency of the PWM signal (5 kHz is good for LEDs)
const int ledChannel = 0;    // ESP32 has 16 independent channels (0-15)
const int resolution = 8;    // 8-bit resolution means values from 0 to 255

void setup() {
  // Configure the PWM channel with frequency and resolution
  ledcSetup(ledChannel, freq, resolution);
  
  // Attach the PWM channel to the physical GPIO pin
  ledcAttachPin(pwmPin, ledChannel);
}

void loop() {
  // Fade in: gradually increase the duty cycle
  for(int dutyCycle = 0; dutyCycle <= 255; dutyCycle++){   
    ledcWrite(ledChannel, dutyCycle); // Apply the value to the channel
    delay(10);                        // Wait 10 milliseconds
  }
  
  // Fade out: gradually decrease the duty cycle
  for(int dutyCycle = 255; dutyCycle >= 0; dutyCycle--){
    ledcWrite(ledChannel, dutyCycle);   
    delay(10);
  }
}