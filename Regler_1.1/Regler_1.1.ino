/*
* Modular BLDC Motor driver without native library
* Version: 1.1 (Basic, without Back EMF, MOSFET driver edition)
* Created by Georg Schierholt
* Licensed under GNU GPL Version 3
*/

#define S_HIGH 2
#define S_LOW 1
#define S_FLOATING 0

// Pins to control the MOSFET driver
const int PIN_N_1 = 9;
const int PIN_P_1 = 8;
const int PIN_N_2 = 5;
const int PIN_P_2 = 4;
const int PIN_N_3 = 3;
const int PIN_P_3 = 2;

const int PIN_EN = 10
const int PIN_FAULT = A6;

// Some constants 
const int delayMilli = 5;


void setup() {
  // MOSFET driver pins
  pinMode(PIN_N_1, OUTPUT);
  pinMode(PIN_P_1, OUTPUT);
  pinMode(PIN_N_2, OUTPUT);
  pinMode(PIN_P_2, OUTPUT);
  pinMode(PIN_N_3, OUTPUT);
  pinMode(PIN_P_3, OUTPUT);
  
  pinMode(PIN_EN, OUTPUT);
  pinMode(PIN_FAULT, INPUT);
  reset();
}

void loop() {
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
    digitalWrite(PIN_N_1, HIGH);
    digitalWrite(PIN_P_1, LOW);
  } else if (status == S_LOW) {
    digitalWrite(PIN_N_1, LOW);
    digitalWrite(PIN_P_1, HIGH);
  } else {
    digitalWrite(PIN_N_1, HIGH);
    digitalWrite(PIN_P_1, HIGH);
  }
}

// Set status of the second MOSFET Half Bridge
void triWrite_2(int status){
  if (status == S_HIGH) {
    digitalWrite(PIN_N_2, HIGH);
    digitalWrite(PIN_P_2, LOW);
  } else if (status == S_LOW) {
    digitalWrite(PIN_N_2, LOW);
    digitalWrite(PIN_P_2, HIGH);
  } else {
    digitalWrite(PIN_N_2, HIGH);
    digitalWrite(PIN_P_2, HIGH);
  }
}

// Set status of the third MOSFET Half Bridge
void triWrite_3(int status){
  if (status == S_HIGH) {
    digitalWrite(PIN_N_3, HIGH);
    digitalWrite(PIN_P_3, LOW);
  } else if (status == S_LOW) {
    digitalWrite(PIN_N_3, LOW);
    digitalWrite(PIN_P_3, HIGH);
  } else {
    digitalWrite(PIN_N_3, HIGH);
    digitalWrite(PIN_P_3, HIGH);
  }
}
