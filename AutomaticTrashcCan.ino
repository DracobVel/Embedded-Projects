#include <Stepper.h>
#include <Servo.h>

const int steps = 350;
const int trig = 12;
const int echo = 13;
Stepper stepMotor(steps, 7, 5, 6, 4);
Servo servo;

void setup() {
  Serial.begin(9600);
  stepMotor.setSpeed(65);
  servo.attach(10);

  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);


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

void trashopen(){
  stepMotor.step(steps);
  delay(100);
  stepMotor.step(steps);
  delay(100);
  stepMotor.step(steps);
  delay(100);
}
void adjust(){
  stepMotor.step(-steps);
  delay(100);

}
void trashclose(){
  stepMotor.step(-steps);
  delay(100);
  stepMotor.step(-steps);
  delay(100);
  stepMotor.step(-steps);
  delay(100);
}
void trashcan(){
  servo.write(0); 
  delay(500);
  servo.write(100);
  delay(500);
}

void loop() {
  Serial.println(ultra());
  int start = millis();

  while (ultra()<=10){
    int current = millis();
    if(current - start >= 1000){
      start = current;

      trashopen();
      trashcan();
      trashcan();
      trashcan();
      trashclose();

    }
  }
  // put your main code here, to run repeatedly:

}
