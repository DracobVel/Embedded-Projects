#include <IRremote.h>
int irpin = 13;
int input;
int select = 0;
int in1 = 2;
int in2 = 4;
int enA = 3;
int in3 = 5;
int in4 = 7;
int enB = 6;

void setup() {
  Serial.begin(9600);
  IrReceiver.begin(irpin);

  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

}

void irinput ()
{
  if(IrReceiver.decode())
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
        select = 0;
        break;
    }

  }
}

void loop() 
{
  irinput();

  if(select == 1)
  {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    digitalWrite(enA, 100);
    digitalWrite(enB, 100);
    delay(1500);

  }

  if(select == 2)
  {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    digitalWrite(enA, 100);
    digitalWrite(enB, 100);
    delay(1500);
  }

  if(select == 3)
  {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    digitalWrite(in3, HIGH);
    digitalWrite(in4, LOW);
    digitalWrite(enA, 100);
    digitalWrite(enB, 100);
    delay(1500);
  }

  if(select == 4)
  {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    digitalWrite(in3, LOW);
    digitalWrite(in4, HIGH);
    digitalWrite(enA, 100);
    digitalWrite(enB, 100);
    delay(1500);
  }

  if(select == 0)
  {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    digitalWrite(in3, LOW);
    digitalWrite(in4, LOW);
    digitalWrite(enA, 100);
    digitalWrite(enB, 100);
    delay(100);
  }
  

}
