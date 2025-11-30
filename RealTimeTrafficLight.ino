#include "SevSeg.h"
SevSeg sevseg;
int sw1=9;
int sw2=10;
int red = 11;
int yel = 12;
int green = 13;
int buz = A2;              
int time = 60;
int stime = 60;
int mode = 0;
const int trig = A4;
const int echo = A5;
const int buzzer = A3;
unsigned long atm;
unsigned long start;
unsigned long atmb;
unsigned long startb;
unsigned long period = 1000;


void setup() {
  byte numDigits = 4;
  byte digitPins[] = {LOW,LOW,A0,A1};
  byte segmentPins[] = {8,7,6,5,4,3,2,LOW};
  sevseg.begin(COMMON_CATHODE, numDigits,digitPins,segmentPins,false,0,1,0);
  sevseg.setBrightness(90);

  pinMode(sw1, INPUT);
  pinMode(sw2, INPUT);
  pinMode(red, OUTPUT);
  pinMode(yel, OUTPUT);
  pinMode(green, OUTPUT);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(buzzer, OUTPUT);
  sevseg.setNumber(time);
  start = millis();
}

int ultra()
{
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  int duration = pulseIn(echo, HIGH);
  int distance = duration*0.034/2;
  return distance;
}

void noFlash()
{
  startb = millis();
  atmb = millis();
  
  while(atmb - startb < 500)
  {
    atmb = millis();
    sevseg.refreshDisplay();
  }
}

void ringer()
{
   if(ultra()<=25)
   {
      tone(buzzer, 500, 2000);
   }

}

void loop() {
  int state1 = 11;
  int state2 = 13;
  int half = 0;
  int press1 = 0;
  int press2 = 0;

  while(mode == 0)
  {
    atm = millis();
    sevseg.refreshDisplay();
    digitalWrite(state1, HIGH);

    if(atm-start>=period)
    {
      time--;
      start = millis();
    }

    if(digitalRead(sw1)==1 && press1==0)
    {
      press1=1;
      time = time - 15 + 1; // 1 is for adjusting since count continues as button is pressed
      delay(200);
    }

    if(time<=0)
    { 
     mode = 1;
     time = stime;
     state1=state1+2;
    }

    if(state1 > 11)
    {
      digitalWrite(state1-2, LOW);
    }

    if(digitalRead(red)==HIGH)
    {
      noFlash();
      ringer();
    }
    
    digitalWrite(state1, HIGH);
    sevseg.setNumber(time);
  }

  
  while(mode == 1)
  {
    atm = millis();
    sevseg.refreshDisplay();
    digitalWrite(state2, HIGH);

    if(atm-start>=period)
    {
      time--;
      start = millis();
    }

    if(digitalRead(sw2)==1 && press2==0)
    {
      press2=1;
      time = time + 30;
      delay(200);

      if(time>30&&half==1)
      {
        state2=state2+1;
        half=0;
        digitalWrite(yel, LOW);
      }

    }

    if(time==30 && half==0)
    {
     half=1;
     state2=state2-1;
    }

    if(time<=0)
    { 
     mode = 0;
     time = stime;
     state2=state2-1;
    }
    
    if(state2<13)
    {
     digitalWrite(state2+1, LOW);
    }

    if(digitalRead(red)==HIGH)
    {
      noFlash();
      ringer();
    }

    digitalWrite(state2, HIGH);
    sevseg.setNumber(time);
  }



 
   
}
  
