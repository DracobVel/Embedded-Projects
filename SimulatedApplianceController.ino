#include <IRremote.h>
#include <Servo.h>
#include <Stepper.h>
Servo servo;

int irpin = 3;
int ledpin = 4;
int buzzer = 5;
int servop = 6;
int arm = 90;
const int steps = 350;
int select;
int input;
unsigned long atmb;
unsigned long startb;
int count;
Stepper stepMotor(steps, A5, A3, A4, A2);

void setup() {
  Serial.begin(9600);
  
  stepMotor.setSpeed(65);

  servo.attach(servop);
  servo.write(0);

  IrReceiver.begin(irpin);
  pinMode(ledpin, OUTPUT);
  pinMode(buzzer, OUTPUT);
  

}

void synch(int delay)
{
  startb = millis();
  atmb = millis();
  while(atmb - startb < delay)
  {
    atmb = millis();
  }
    irinput();
  }

  void irinput()
{
  if (IrReceiver.decode())
  {
    IrReceiver.resume();
    Serial.println(IrReceiver.decodedIRData.command);
    input = IrReceiver.decodedIRData.command;
    switch(input)
    {
      case 22:
        select = 1;
        break;
      case 25:
        select = 2;
        break;
      case 13:
        select = 3;
        break;
      case 12:
        select = 4;
        break;
      case 24:
        select = 5;
        break;
      case 94:
        select = 6;
        break;
      case 8:
        select = 7;
        break;
      case 28:
        select = 8;
        break;
      case 90:
        select = 9;
        break;
      case 66:
        select = 10;
        break;
      case 82:
        select = 11;
        break;
      case 74:
        select = 12;
        break;
      
    } 
  }

}

void sTone(int pitch, int time){
  for (long i = 0; i < time*1000L; i += 2 * pitch)
  {
    digitalWrite(5, HIGH);
    delayMicroseconds(pitch);
    digitalWrite(5, LOW);
    delayMicroseconds(pitch);
  }
}

void loop() {
  
  irinput();

  if(select == 1)
  {
    digitalWrite(ledpin, HIGH);
    delay(500);
    digitalWrite(ledpin, LOW);
    delay(500);
    select = 3;
  }

  else if(select == 2)
  {
    digitalWrite(ledpin, LOW);
  }

  else if(select == 3)
  {
    while(select == 3)
     {
      digitalWrite(ledpin, HIGH);
      delay(200);
      digitalWrite(ledpin, LOW);
      delay(200);
      irinput();
     }
  }

  if(select == 4)
  {
    sTone(2000,1000);
    select = 6;
  }

  else if(select == 5)
  {

  }

  else if(select == 6)
  {
    sTone(1000, 200);
    irinput();
    sTone(500, 200);
    irinput();

  }


  if(select == 7)
  {
    servo.write(0);
    synch(2000);
    select = 9;
  }

  else if(select == 8)
  {
    servo.write(0);
  }

  else if(select == 9)
  {
    while(select == 9)
     {
      servo.write(90);
      synch(500);
      servo.write(180);
      synch(500);
      irinput();
     }
  }

  if(select == 10)
  {
   if(count > 0)
   {
    stepMotor.step(-steps);
    stepMotor.step(-steps);
    stepMotor.step(-steps);
    stepMotor.step(-steps);
    count--;
   }
    select = 12;
  }

  else if(select == 11)
  {
  }

  else if(select == 12)
  {
    while(select == 12)
     {
      stepMotor.step(steps);
      stepMotor.step(steps);
      count++;
      irinput();
     }
  }





  

}
