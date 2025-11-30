#include <SevSeg.h>
#include <LiquidCrystal_I2C.h>
SevSeg sevseg;
s
unsigned long start;
unsigned long atm;
unsigned long period = 60000;
unsigned long count = 0;
int diff = 0;
int x;
int clockarray[720];
int i;
int j;
int choice = 0;
int seconds = 0;
unsigned long secstart;
unsigned long secatm;

void setup() {
  lcd.init();
  lcd.backlight();
  byte numDigits = 4;
  byte digitPins[] = {5,4,3,2};
  byte segmentPins[] = {13,12,11,10,9,8,7,6};
  int arraynum = 0;
  int hours = 0;
  int minutes;
  bool resistorsOnSegments = 0;
  bool updatewithDelays = 0;
  bool leadingZeros = 1;
  sevseg.begin(COMMON_CATHODE, numDigits, digitPins, segmentPins, resistorsOnSegments, updatewithDelays, leadingZeros);
  sevseg.setBrightness(90);

  pinMode(14, OUTPUT);
  pinMode(15, OUTPUT);
  pinMode(16, OUTPUT);
  pinMode(17, OUTPUT);

  for(i=0; i<12;i++)
  {
    minutes = 0;

    if(i==0)
    {
      for(j=0;j<=59;j++)
      {
        if(j==0)
        {
          clockarray[arraynum]=1200+0;
          arraynum++;
        }
        else
        {
          minutes = minutes + 1;
          clockarray[arraynum] = 1200 + minutes;
          arraynum++;
        }
      }
    }

    else
    {
      for(j=0;j<=59;j++)
      {
        if(j==0)
        {
          clockarray[arraynum] = hours + 0;
          arraynum++;
        }
        else
        {
          minutes = minutes + 1;
          clockarray[arraynum] = hours + minutes;
          arraynum++;
        }
      }
    }
    hours= hours + 100;
  } 
  
  int start = millis();
  int secstart = millis();


}

void loop() {
  sevseg.refreshDisplay();
  atm=millis();
  secatm = millis();

  if(digitalRead(14)==1)
  {
    if(choice==0)
    {
      choice = 1;
    }
    else if(choice == 1)
    {
      choice = 0;
    }
    delay(200);
  }

  if(choice==0)
  {
    if(digitalRead(15)==1)
    {
      atm = millis();

      if(atm-start>=100 && count < 720)
      {
        start = atm;
        if(count>=659)
        {
          diff = count - 660;
          count = 0 + diff;
        }

        else
        {
          count = count + 60;
        }
      }
    }

    else if(digitalRead(16)==1)
    {
      atm = millis();

      if(atm-start>=100 && count < 720)
      {
        start = atm;
        if(count>=719)
        {
          count = 0;
        }

        else
        {
          count = count + 1;
        }
      }
    }

    else if(digitalRead(17)==1)
    {
      atm = millis();

      if(atm-start>=100 && count < 720)
      {
        start = atm;
        seconds = seconds + 1;
      }
    }

  }

  if(choice==1)
  {
    if(digitalRead(15)==1)
    {
      atm = millis();

      if(atm-start>=100 && count < 720)
      {
        start = atm;
        if(count<=59)
        {
          diff = count + 1;
          count = 659 + diff;
        }

        else
        {
          count = count - 60;
        }
      }
    }

    else if(digitalRead(16)==1)
    {
      atm = millis();

      if(atm-start>=100 && count < 720)
      {
        start = atm;
        if(count<=0)
        {
          count = 719;
        }

        else
        {
          count = count - 1;
        }
      }
    }

    else if(digitalRead(17)==1)
    {
      atm = millis();

      if(atm-start>=100 && count < 720)
      {
        start = atm;
    
        if(seconds <= 0)
        {
          seconds = 59;
          lcd.clear();

          if(count <= 0)
          {
            count = 719;
          }

          else
          {
            count = count - 1;
          }

        }

        else
        {
          seconds = seconds - 1;
          lcd.clear();
        }
      }


    }

  }

  if(secatm-secstart>=1000)
  {
    secstart=secatm;
    seconds++;
  }

  if(seconds>=60 && count < 720) //if(atm-start>=period && count < 720)
  {
    seconds=0;
    lcd.clear();
    count++;
    if(count == 720)
    {
      count = 0;
    }
  }

  lcd.setCursor(0,0);
  lcd.print(seconds);
  sevseg.setNumber(clockarray[count]);
  sevseg.refreshDisplay();

}
