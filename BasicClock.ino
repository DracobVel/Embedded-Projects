  #include <SevSeg.h>
 SevSeg sevseg;
 unsigned long start;
 unsigned long atm;
 unsigned long starts;
 unsigned long atms;
 unsigned long period = 60000;
 unsigned long count = 0;
 int diff = 0;
 int x;
 int clockarray[720];
 int i;
 int j;
 int choice = 0;
//updated this for 161P actuallly
void setup() {
  
  Serial.begin(9600);
  byte numDigits = 4;
  byte digitPins[] = {5,4,3,2};
  byte segmentPins[] = {13,12,11,10,9,8,7,6}; // 8 is 3 above from the left and 7 is 3 below from the left
  int arraynum = 0;
  int hours = 0;
  int minutes;
  bool resistorsOnSegments = 0;
  bool updatewithDelays = 0;
  bool leadingZeros = 1;
  sevseg.begin(COMMON_CATHODE, numDigits, digitPins, segmentPins, resistorsOnSegments, updatewithDelays, leadingZeros);
  sevseg.setBrightness(90);

  for(i=0; i<12;i++){
     minutes = 0;

     if(  i==0){

      for(j=0; j<=59;j++){
        if(j==0){
         clockarray[arraynum] = 1200+0;
         arraynum++;
         }
        else{
        minutes = minutes + 1;
        clockarray[arraynum] = 1200+minutes;
        arraynum++;
        }
      }
     }

     else{
      for(j=0; j<=59;j++){
        if(j==0){
         clockarray[arraynum] = hours+0;
         arraynum++;
         }
        else{
        minutes = minutes + 1;
        clockarray[arraynum] = hours+minutes;
        arraynum++;
        }

     }  

     }
      hours = hours + 100;
   }
  
  pinMode(14, OUTPUT);
  pinMode(15, OUTPUT);
  pinMode(16, OUTPUT);
  int start = millis();

}

void loop() {

   sevseg.refreshDisplay();
   atm = millis();

   if(digitalRead(14)==1){
    if(choice == 0){
      choice = 1;
    }
    else if(choice == 1){
      choice = 0;
    }
    delay(100);
   }

   if(choice==0){
      if(digitalRead(15)==1){
        atms = millis();

        if(atm-start>=100 && count < 720){
        start = atms;
        if(count >=659) {
         diff = count - 660;
         count = 0 + diff;
        }

        else{
          count = count + 60;
        }
      }
      }

      else if(digitalRead(16)==1){
        atms = millis();
        
        if(atm-start>=100 && count < 720){
        start = atms;
        if(count >=719) {
         count = 0;
        }

        else{
          count = count + 1;
        }
      }

    }


   }




   if(choice==1){
      if(digitalRead(15)==1){
        atms = millis();

        if(atm-start>=100 && count < 720){
        start = atms;
        if(count <=59) {
         diff = count + 1;
         count = 659 + diff;
        }

        else{
          count = count - 60;
        }
      }
      }

      else if(digitalRead(16)==1){
        atms = millis();
        
        if(atm-start>=100 && count < 720){
        start = atms;
        if(count <=0) {
         count = 719;
        }

        else{
          count = count - 1;
        }
      }

    }


   }



   if(atm-start>=period && count < 720){
     start = atm;
     count++;
     if(count == 720){
        count = 0;
      }
   }

   sevseg.setNumber(clockarray[count]);
   sevseg.refreshDisplay();     

  }



