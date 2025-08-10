#include <Arduino.h>

const int pwmPin = 9;  
const int optoPin = 2;  

volatile unsigned long lastRise = 0;
volatile unsigned long highTime = 0;
volatile unsigned long period = 0;
volatile bool lastState = LOW;

// Square wave parameters
const unsigned long HIGH_US = 500; // High time in microseconds
const unsigned long LOW_US  = 500; // Low time in microseconds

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
  Serial.println("Frequency Duty"); // Labels for Serial Plotter

  pinMode(pwmPin, OUTPUT);
  pinMode(optoPin, INPUT_PULLUP); // opto transistor output with pull-up

  attachInterrupt(digitalPinToInterrupt(optoPin), pin2ISR, CHANGE);
}

void loop() {
  // Generate square wave on pin 9
  digitalWrite(pwmPin, HIGH);
  delayMicroseconds(HIGH_US);
  digitalWrite(pwmPin, LOW);
  delayMicroseconds(LOW_US);

  // Read opto output
  noInterrupts();
  unsigned long p = period;
  unsigned long h = highTime;
  interrupts();

  if (p > 0) {
    float freq = 1000000.0 / p;        // Hz
    float duty = (h / (float)p) * 100; // %
    Serial.print(freq, 2);
    Serial.print(" ");
    Serial.println(duty, 1); // space-separated for plotting
  }
}
