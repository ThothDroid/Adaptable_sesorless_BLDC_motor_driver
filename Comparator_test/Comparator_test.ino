void setup() {
  Serial.begin(9600);

  pinMode(12, OUTPUT);

  // Set up comparator
  DIDR1 |= (1<<AIN0D);      // Disable digital inputs on AIN0 and AIN1 to save power
  ADCSRA &= ~(1<<ADEN);     // Disable ADC because we use the analog pins for the comparator
  ADCSRB |= (1<<ACME);      // Set ACME to use external analog input at AIN1 (-ve input)
  // comparator settings
  ACSR = (0 << ACD) |       // Enable analog comparator
        (0 << ACBG) |       // Use external input for AIN0 (+ve input)
        (0 << ACO) |        // Analog comparator output: OFF
        (1 << ACI) |        // Clear any previous interrupts
        (0 << ACIE) |       // Disable analog comparator interrupt
        (0 << ACIC) |       // Disable input capture
        (0 << ACIS1) |
        (0 << ACIS0);       // Comparator interrupt on output toggle by setting ACIS1 and ACIS0 to 0

  selectPin(A3);
}

void loop() {
  Serial.println(readComparator());
  if (readComparator()) {
    digitalWrite(12, HIGH);
  } else {
    digitalWrite(12, LOW);
  }
  delay(100);
}


// Check state of comparator
int readComparator(){
  return ACSR & (1<<ACO);
}

// Change input pin for comparator
void selectPin(uint8_t pin){
  uint8_t settings = 0x0;
  switch (pin) {
    case 14:
      settings = 0x0;
      break;
    case 15:
      settings = 0x01;
      break;
    case 16:
      settings = 0x02;
      break;
    case 17:
      settings = 0x03;
      break;
    case 18:
      settings = 0x04;
      break;
    case 19:
      settings = 0x05;
      break;
    case 20:
      settings = 0x06;
      break;
    case 21:
      settings = 0x07;
      break;
  }

  ADMUX &= 0xF0;
  ADMUX |= settings;
}