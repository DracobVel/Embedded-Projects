#include "SevSeg.h"
SevSeg sevseg;
int sw1 = 11;
int sw2 = 10;
int sw3 = 9;
int sw4 = 12;
int sw5 = 13;
int team = 0;
int score = 0;


void setup() {
  byte numDigits = 4;
  byte digitPins[] = {A0,A1,A2,A3};
  byte segmentPins[] = {8,7,6,5,4,3,2,LOW};
  sevseg.begin(COMMON_CATHODE, numDigits,digitPins,segmentPins,false,0,1,0);
  sevseg.setBrightness(90);

  pinMode(sw1, INPUT);
  pinMode(sw2, INPUT);
  pinMode(sw3, INPUT);
  pinMode(sw4, INPUT);
  pinMode(sw5, INPUT);

  sevseg.setNumber(score);
}

void loop() {
  sevseg.refreshDisplay();


  if(digitalRead(sw5)==1)
  {
    if(team == 0)
    {
      team = 1;
    }

    else if(team == 1)
    {
      team = 0;
    }
    
    delay(200);
  }

  if(team == 0)
  {
    if(digitalRead(sw1)==1)
    {
      if((score/1000)%10==9 && (score/100)%10==9)
      {
      }

      else
      {
        score = score + 100;
      }
      delay(200);
    }

    else if(digitalRead(sw2)==1)
    {
      if((score/1000)%10==9 && (score/100)%10==9)
      {
      }
  
      else if((score/1000)%10==9 && (score/100)%10==8)
      {
        score = score + 100;
      }

      else 
      {
        score = score + 200;
      }
      delay(200);
    }

    else if(digitalRead(sw3)==1)
    {

      if((score/1000)%10==9 && (score/100)%10==9)
      {
      }
  
      else if((score/1000)%10==9 && (score/100)%10==8)
      {
        score = score + 100;
      }

      else if((score/1000)%10==9 && (score/100)%10==7)
      {
        score = score + 200;
      }
      
      else 
      {
        score = score + 300;
      }

      delay(200);
    }

    else if(digitalRead(sw4)==1)
    {
      if(score >= 100)
      {
        score = score - 100;
      }

      else if (score < 100)
      {
      }

      delay(200);
    }

  }

  if(team == 1)
  {
    if(digitalRead(sw1)==1)
    {
      if((score/10)%10==9 && score%10==9)
      {
      }

      else
      {
        score = score + 1;
      }

      delay(200);
    }

    else if(digitalRead(sw2)==1)
    {
      if((score/10)%10==9 && score%10==9)
      {
      }
  
      else if((score/10)%10==9 && score%10==8)
      {
        score = score + 1;
      }

      else 
      {
        score = score + 2;
      }

      delay(200);
    }

    else if(digitalRead(sw3)==1)
    {

      if((score/10)%10==9 && score%10==9)
      {
      }
  
      else if((score/10)%10==9 && score%10==8)
      {
        score = score + 1;
      }

      else if((score/10)%10==9 && score%10==7)
      {
        score = score + 2;
      }

      else 
      {
        score = score + 3;
      }

      delay(200);
    }

    else if(digitalRead(sw4)==1)
    {

      if((score/10)%10!=0 || score%10!=0)
      {
        score = score - 1;
      }

      else if((score/10)%10==0 && score%10==0)
      {
      }
      delay(200);
    }
  }


  sevseg.setNumber(score);
  sevseg.refreshDisplay();

}
