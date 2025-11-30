#include <Servo.h>

const int trig = 12;
const int echo = 13;
int led1 = 3;
int led2 = 4;
int servo1 = 6;
int servo2 = 7;

Servo arm01;
Servo arm02;

void setup() {
  Serial.begin(9600);
  arm01.attach(servo1);
  arm02.attach(servo2);

  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);

  pinMode (led1, OUTPUT);
  pinMode (led2, OUTPUT);
}

void armsdown(){
  arm01.write(180);
  arm02.write(0); 
  delay(500);
}

void armsup(){
  arm01.write(90);
  arm02.write(90);
  delay(500);
}

int ultra(){
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  int duration = pulseIn(echo, HIGH);
  int distance = duration*0.034/2;
  return distance;
}

void loop() {

  Serial.println(ultra());
  int start = millis();

  while(ultra()<=50){
    Serial.println(ultra());
    int current = millis();

    if(current - start >= 1000){
      start = current;
      
      digitalWrite(led1, HIGH);
      digitalWrite(led2, HIGH);
      armsdown();
    }

  }
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  armsup();


}
