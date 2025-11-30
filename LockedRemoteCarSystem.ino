#include <Wire.h>
#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <IRremote.h>

#define length 7
char inpass[length];
char unlock[length]= "123456";
int inpos=0;
char input;

const byte rows = 3;
const byte cols = 3;

char keys [rows][cols] = {
  {'1','2','3'},
  {'4','5','6'},
  {'#','0','*'}
};

byte rowPins[rows] = {11,12,13};
byte colPins[rows] = {8,9,10};

Keypad lock = Keypad(makeKeymap(keys), rowPins, colPins, rows, cols);

LiquidCrystal_I2C lcd(0x27, 20, 4);

int irpin = A3;
int choice;
int mode = 0;
int select = 0;
int time = 0;
int buzzer = A2;

int attempts = 0;

int in1 = 2;
int in2 = 4;
int enA = 3;
int in3 = 5;
int in4 = 7;
int enB = 6;

void setup() {
  Serial.begin(9600);

  lcd.backlight();
  lcd.init();

  IrReceiver.begin(irpin);
  pinMode(buzzer, OUTPUT);

  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enB, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

}


void irinput()
{
  if(IrReceiver.decode())
  {
    IrReceiver.resume();
    Serial.println(IrReceiver.decodedIRData.command);
    choice = IrReceiver.decodedIRData.command;

    switch(choice)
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

      case 24:
         select = 4; //up
         break;
      
      case 8:
         select = 5; //left
         break;

      case 90:
         select = 6; //right
         break;

      case 82:
         select = 7; //down
         break;
    }
  }
}

void sTone(int pitch, int time)
{
  for (long i = 0; i < time*1000L; i += 2*pitch)
  {
    digitalWrite(buzzer, HIGH);
    delayMicroseconds(pitch);
    digitalWrite(buzzer, LOW);
    delayMicroseconds(pitch);
  }
}

void reset()
{
  while(inpos != 0)
  {
    inpass[inpos] = 0;
    inpos--;
  }
  return;
}

void loop() {


  if(mode == 0)
  {
    lcd.setCursor(0,0);
    lcd.print("PASSWORD: ");

    input = lock.getKey();
    
    if(input)
    {
      if(input != '*')
      {
        inpass[inpos] = input;
        lcd.setCursor(inpos,1);
        lcd.print(inpass[inpos]);
        inpos++;
      }

    }

    if(inpos >= 7)
    {
      lcd.clear();
      reset();
    }

    if(input == '*')
    {
      lcd.clear();
      if(!strcmp(inpass, unlock))
      {
        lcd.setCursor(0,0);
        lcd.print("PASSWORD");
        lcd.setCursor(0,1);
        lcd.print("ACCEPTED"); 
        delay(500);
        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("UNLOCKING");
        delay(500);
        attempts = 0;
        mode = 1;
      }
      else
      {
        lcd.setCursor(0,0);
        lcd.print("INCORRECT");
        lcd.setCursor(0,1);
        lcd.print("PASSWORD"); 
        delay(500);

        if(attempts != 2)
        {
          attempts++;
        }

        else if (attempts >= 2)
        {
          sTone(2000, 2000);
          lcd.setCursor(0,0);
          lcd.print("WAIT FOR");
          lcd.setCursor(0,1);
          lcd.print("NEXT ATTEMPT"); 
          delay(2000);
          attempts = 0;

        }
        
      }
      lcd.clear();
      reset();
    }
  }

  else if (mode == 1)
  {

    lcd.setCursor(0,0);
    lcd.print("UNLOCKED");
    lcd.setCursor(0,1);
    lcd.print("MODE"); 
    irinput();

    if(time != 1)
    {
      select = 0;
      time = 1;
    }


    if(select == 1)
    {
      digitalWrite(in1, LOW);
      digitalWrite(in2, LOW);
      digitalWrite(in3, LOW);
      digitalWrite(in4, LOW);
      digitalWrite(enA, 100);
      digitalWrite(enB, 100);
      delay(50);
    }

    if(select == 2)
    {
      digitalWrite(in1, LOW);
      digitalWrite(in2, LOW);
      digitalWrite(in3, LOW);
      digitalWrite(in4, LOW);
      digitalWrite(enA, 100);
      digitalWrite(enB, 100);
      delay(50);
      mode = 0;
      select = 0;
      time = 0;
      lcd.clear();
    }

    if(select == 3)
    {
      sTone(2000, 1000);
    }

    if(select == 4)
    {
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
      digitalWrite(in3, LOW);
      digitalWrite(in4, HIGH);
      digitalWrite(enA, 100);
      digitalWrite(enB, 100);
      delay(500);
    }

    if(select == 5)
    {
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      digitalWrite(in3, LOW);
      digitalWrite(in4, HIGH);
      digitalWrite(enA, 100);
      digitalWrite(enB, 100);
      delay(500);
    }

    if(select == 6)
    {
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
      digitalWrite(in3, HIGH);
      digitalWrite(in4, LOW);
      digitalWrite(enA, 100);
      digitalWrite(enB, 100);
      delay(500);
    }

    if(select == 7)
    {
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      digitalWrite(in3, HIGH);
      digitalWrite(in4, LOW);
      digitalWrite(enA, 100);
      digitalWrite(enB, 100);
      delay(500);
    }


    
  }



}
