#include <Arduino.h>

volatile int adcValue = 0;
volatile bool adcReady = false;

ISR(ADC_vect) {
  adcValue = ADC;      // Read ADC register
  adcReady = true;     // Signal that value is ready
}

void setup() {
  Serial.begin(115200);
  pinMode(13, OUTPUT);

  // Enable ADC interrupt
  ADCSRA |= (1 << ADIE);    // Enable ADC interrupt
  ADCSRA |= (1 << ADEN);    // Enable ADC
  ADCSRA |= (1 << ADSC);    // Start first conversion

  sei(); // Enable global interrupts
}

void loop() {
  digitalWrite(13, HIGH);
  delay(5000);
  digitalWrite(13, LOW);
  delay(1000);

  if (adcReady) {
    adcReady = false;
    Serial.println(adcValue);
    ADCSRA |= (1 << ADSC); // Start next conversion
  }
}
