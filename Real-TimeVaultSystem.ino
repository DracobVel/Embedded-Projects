#include <Wire.h>
#include <Keypad.h>
#include <Servo.h>
#include <LiquidCrystal_I2C.h>
Servo servo;

#define length 7 //one greater to prevent null issues

char inpass[length];
char unlock[length]= "123456";
int inpos = 0;
int unpos = 0;
char input;

const byte rows = 4;
const byte cols = 4;


char keys [rows][cols] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

int servop = 10;

byte rowPins[rows] = {5,4,3,2}; 
byte colPins[cols] = {6,7,8,9};

Keypad lock = Keypad(makeKeymap(keys), rowPins, colPins, rows, cols);

LiquidCrystal_I2C lcd(0x27, 20, 4);

void setup() {
  lcd.backlight();
  lcd.init();

  servo.attach(servop);
  servo.write(90);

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

void serv()
{
  
  int count = 20;
  char extend;
  servo.write(0);
  delay(1000);

  lcd.setCursor(0,0);
  lcd.clear();
  lcd.print("Timer: ");
  lcd.print(count);

  while(count != 0)
  {
    delay(1000);
    count--;

    extend = lock.getKey();

    if(extend == '#')
     {
        count = count+11;
     }

    lcd.setCursor(0,0);
    lcd.clear();
    lcd.print("Timer: ");
    lcd.print(count);

  }

}

void loop() {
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
      lcd.print("CORRECT");
      lcd.setCursor(0,1);
      lcd.print("PASSWORD");
      delay(500);
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("OPENING");
      delay(500);
      lcd.clear();
      serv();
      servo.write(90);
      delay(1000);
    }
    else
    {
      lcd.setCursor(0,0);
      lcd.print("INCORRECT");
      lcd.setCursor(0,1);
      lcd.print("PASSWORD");
      delay(1000);
    }
    lcd.clear();
    reset();
  }

}
