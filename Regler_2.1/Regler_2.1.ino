/*
* Modular BLDC Motor driver without native library
* Version: 2.1 (Advanced, with Back EMF and Timer1 to wait after zero crossing)
* Created by Georg Schierholt
* Licensed under GNU GPL Version 3
*/

#define S_HIGH 2
#define S_LOW 1
#define S_FLOATING 0

// Pins to control the MOSFET Half Bridges
const int PIN_N_1 = 9;
const int PIN_P_1 = 8;
const int PIN_N_2 = 5;
const int PIN_P_2 = 4;
const int PIN_N_3 = 3;
const int PIN_P_3 = 2;

// Pins to measure the Back EMFs
const int PIN_IN_1 = A1;
const int PIN_IN_2 = A2;
const int PIN_IN_3 = A3;

// Some constants 
const int delayMilli = 5;
const int startCount = 8;

// Number between 1 and 6 which saves the rotation angle of the rotor
int state = 1;
int lastState = 6;

int comparatorState = 0;


void setup() {
  // MOSFET Pins
  pinMode(PIN_N_1, OUTPUT);
  pinMode(PIN_P_1, OUTPUT);
  pinMode(PIN_N_2, OUTPUT);
  pinMode(PIN_P_2, OUTPUT);
  pinMode(PIN_N_3, OUTPUT);
  pinMode(PIN_P_3, OUTPUT);
  // Back EMF Pins
  pinMode(PIN_IN_1, INPUT);
  pinMode(PIN_IN_2, INPUT);
  pinMode(PIN_IN_3, INPUT);
  
  reset();

  // For debugging
  Serial.begin(115200);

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

  // Start sequence
  for(int i = 0; i < startCount; i++){
    triWrite_1(S_HIGH);
    triWrite_2(S_FLOATING);
    triWrite_3(S_LOW);
    delay(delayMilli);
    triWrite_1(S_FLOATING);
    triWrite_2(S_HIGH);
    triWrite_3(S_LOW);
    delay(delayMilli);
    triWrite_1(S_LOW);
    triWrite_2(S_HIGH);
    triWrite_3(S_FLOATING);
    delay(delayMilli);
    triWrite_1(S_LOW);
    triWrite_2(S_FLOATING);
    triWrite_3(S_HIGH);
    delay(delayMilli);
    triWrite_1(S_FLOATING);
    triWrite_2(S_LOW);
    triWrite_3(S_HIGH);
    delay(delayMilli);
    triWrite_1(S_HIGH);
    triWrite_2(S_LOW);
    triWrite_3(S_FLOATING);
    delay(delayMilli);
  }
  reset();
  
}

void loop() {
  // Measure state depending on the BackEMFs
  if(comparatorState != readComparator()){
    
    Serial.print(micros());
    Serial.print(" ComparatorState: ");
    Serial.println(comparatorState);
    
    // Debounce BEMF
    for(int i = 0; i < 10; i++){
      if(state==1||state==3||state==5){
        if(!readComparator()) i -= 1;
      } else{
        if(readComparator()) i -= 1;
      }
      Serial.print(micros());
      Serial.print(" Comparator: ");
      Serial.println(readComparator());
    }
    
    nextState();
    comparatorState = readComparator();

    // wait for 30 electrical degrees
    //delayMicroseconds(200000);
  }

  // Apply state
  switch(state){
    case 1:
      triWrite_1(S_HIGH);
      triWrite_2(S_FLOATING);
      triWrite_3(S_LOW);
      selectPin(PIN_IN_2);
      break;
    case 2:
      triWrite_1(S_FLOATING);
      triWrite_2(S_HIGH);
      triWrite_3(S_LOW);
      selectPin(PIN_IN_1);
      break;
    case 3:
      triWrite_1(S_LOW);
      triWrite_2(S_HIGH);
      triWrite_3(S_FLOATING);
      selectPin(PIN_IN_3);
      break;
    case 4:
      triWrite_1(S_LOW);
      triWrite_2(S_FLOATING);
      triWrite_3(S_HIGH);
      selectPin(PIN_IN_2);
      break;
    case 5:
      triWrite_1(S_FLOATING);
      triWrite_2(S_LOW);
      triWrite_3(S_HIGH);
      selectPin(PIN_IN_1);
      break;
    case 6:
      triWrite_1(S_HIGH);
      triWrite_2(S_LOW);
      triWrite_3(S_FLOATING);  
      selectPin(PIN_IN_3);
      break;
  }

  if(state != lastState){
    Serial.print(micros());
    Serial.print(" State: ");
    Serial.println(state);
    lastState = state;
  }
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

// Set all Pins to GND
void reset(){
  digitalWrite(PIN_N_1, LOW);
  digitalWrite(PIN_N_2, LOW);
  digitalWrite(PIN_N_3, LOW);
  digitalWrite(PIN_P_1, LOW);
  digitalWrite(PIN_P_2, LOW);
  digitalWrite(PIN_P_3, LOW);
}

// Set status of the first MOSFET Half Bridge
void triWrite_1(int status){
  if (status == S_HIGH) {
    digitalWrite(PIN_N_1, LOW);
    digitalWrite(PIN_P_1, HIGH);
  } else if (status == S_LOW) {
    digitalWrite(PIN_N_1, HIGH);
    digitalWrite(PIN_P_1, LOW);
  } else {
    digitalWrite(PIN_N_1, LOW);
    digitalWrite(PIN_P_1, LOW);
  }
}

// Set status of the second MOSFET Half Bridge
void triWrite_2(int status){
  if (status == S_HIGH) {
    digitalWrite(PIN_N_2, LOW);
    digitalWrite(PIN_P_2, HIGH);
  } else if (status == S_LOW) {
    digitalWrite(PIN_N_2, HIGH);
    digitalWrite(PIN_P_2, LOW);
  } else {
    digitalWrite(PIN_N_2, LOW);
    digitalWrite(PIN_P_2, LOW);
  }
}

// Set status of the third MOSFET Half Bridge
void triWrite_3(int status){
  if (status == S_HIGH) {
    digitalWrite(PIN_N_3, LOW);
    digitalWrite(PIN_P_3, HIGH);
  } else if (status == S_LOW) {
    digitalWrite(PIN_N_3, HIGH);
    digitalWrite(PIN_P_3, LOW);
  } else {
    digitalWrite(PIN_N_3, LOW);
    digitalWrite(PIN_P_3, LOW);
  }
}

// loop one step through state
void nextState(){
    state++;
  if(state > 6){
    state = 1;
  }
}
