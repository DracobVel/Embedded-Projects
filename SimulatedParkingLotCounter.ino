#include <Stepper.h>
#include <Servo.h>
#include "SevSeg.h"
      
const int steps = 350;
const int trig01 = 2;
const int echo01 = 3;
const int trig02 = 4;
const int echo02 = 5;
Stepper stepMotor(steps, 5, A4, 4, A5);
SevSeg sevseg;
Servo servo;
int empty = 15;
int fill = 0;

void setup() {
  stepMotor.setSpeed(65);
  byte numDigits = 4;
  byte digitPins[] = {A0,A1,A2,A3};
  byte segmentPins[] = {13,12,11,10,9,8,7,LOW};
  sevseg.begin(COMMON_CATHODE, numDigits,digitPins,segmentPins,false,0,1,0);
  sevseg.setBrightness(90);
  servo.attach(6);

  pinMode(trig01, OUTPUT);
  pinMode(echo01, INPUT);
  pinMode(trig02, OUTPUT);
  pinMode(echo02, INPUT);

  sevseg.setNumber(15);
  

}

int ultra01(){
  digitalWrite(trig01, LOW);
  delayMicroseconds(2);
  digitalWrite(trig01, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig01, LOW);

  int duration = pulseIn(echo01, HIGH);
  int distance = duration*0.34/2;
  return distance;
}

int ultra02(){
  digitalWrite(trig02, LOW);
  delayMicroseconds(2);
  digitalWrite(trig02, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig02, LOW);

  int duration = pulseIn(echo02, HIGH);
  int distance = duration*0.34/2;
  return distance;
}

int numchecker(){
  int value = (fill*100)+empty;
  return value;
}

void servomove(){
    servo.write(0);
    delay(5000);
    servo.write(90);
    delay(1000);
}

void steppermove(){
  stepMotor.step(-steps);
  stepMotor.step(-steps);
  delay(5000);
  stepMotor.step(steps);
  stepMotor.step(steps);
  stepMotor.step(steps);
  stepMotor.step(steps);
  delay(1000);
}


void loop() {

  sevseg.refreshDisplay();
  int start = millis();

 while(ultra01()<=50){
    int current1 = millis();
    if(current1 - start>=1000){
      start = current1;
      fill++;
      empty--;
      if(fill > 15){
        fill--;
        empty++;
        continue;
      }
      sevseg.setNumber(numchecker());
      sevseg.refreshDisplay();
      servomove();
    }
  }

 while(ultra02()<=50){
    int current2 = millis();
    if(current2 - start>=500){
      start = current2;
      fill--;
      empty++;
      if(empty > 15){
        fill++;
        empty--;
        continue;
      }
      sevseg.setNumber(numchecker());
      sevseg.refreshDisplay();
      steppermove();
    }
  }
  
}
