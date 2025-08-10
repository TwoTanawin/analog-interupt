#include <Arduino.h>

const int pwmPin = 9;  
const int optoPin = 2;  

volatile unsigned long lastRise = 0;
volatile unsigned long highTime = 0;
volatile unsigned long period = 0;
volatile bool lastState = LOW;

void pin2ISR() {
  unsigned long now = micros();
  bool state = digitalRead(optoPin);

  if (state == HIGH && lastState == LOW) {
    // Rising edge
    period = now - lastRise;
    lastRise = now;
  } 
  else if (state == LOW && lastState == HIGH) {
    // Falling edge
    highTime = now - lastRise;
  }

  lastState = state;
}

void setup() {
  Serial.begin(115200);
  Serial.println("System Start ...");

  pinMode(pwmPin, OUTPUT);
  analogWrite(pwmPin, 128); // ~50% duty at ~490 Hz

  pinMode(optoPin, INPUT_PULLUP); // opto transistor output with pull-up

  attachInterrupt(digitalPinToInterrupt(optoPin), pin2ISR, CHANGE);
}

void loop() {
  noInterrupts();
  unsigned long p = period;
  unsigned long h = highTime;
  interrupts();

  if (p > 0) {
    float freq = 1000000.0 / p;        // Hz
    float duty = (h / (float)p) * 100; // %
    Serial.print("Frequency: ");
    Serial.print(freq, 2);
    Serial.print(" Hz, Duty Cycle: ");
    Serial.print(duty, 1);
    Serial.println(" %");
  }

  delay(500);
}
