int ledPin1[] =  {13, 12, 11, 10};

int ledPin2[] =  {9, 8, 7, 6, 5};

int switch1 = 4;
int state1 = 0;

int switch2 = 3;
int state2 = 0;

int switch3 = 2;
int state3 = 0;

int switch4 = 1;
int state4 = 0;
void setup() {

  pinMode(ledPin1[0], OUTPUT);
  pinMode(ledPin1[1], OUTPUT);
  pinMode(ledPin1[2], OUTPUT);
  pinMode(ledPin1[3], OUTPUT);

  pinMode(ledPin2[0], OUTPUT);
  pinMode(ledPin2[1], OUTPUT);
  pinMode(ledPin2[2], OUTPUT);
  pinMode(ledPin2[3], OUTPUT);
  pinMode(ledPin2[4], OUTPUT);

  pinMode(switch1, INPUT);
  pinMode(switch2, INPUT);
  pinMode(switch3, INPUT);
  pinMode(switch4, INPUT);

}

void numconver(byte x){
  byte input = x;
  byte output = input+4;

  for (int i = 0; i < 4; i++){
    if(bitRead(input, i)==1){
      digitalWrite(ledPin1[i], HIGH); 
    }

  else{
      digitalWrite(ledPin1[i], LOW); 
    } 
  }

  for (int i = 0; i < 5; i++){
    if(bitRead(output , i)==1){
      digitalWrite(ledPin2[i], HIGH); 
    }

  else{
      digitalWrite(ledPin2[i], LOW); 
    } 
  }

}



void loop() {
 
 state1 = digitalRead(switch1);
 state2 = digitalRead(switch2);
 state3 = digitalRead(switch3);
 state4 = digitalRead(switch4);

 if(state1==1){
   if (state2==1){
      digitalWrite(ledPin1[0], LOW);
      digitalWrite(ledPin1[1], LOW);
      digitalWrite(ledPin1[2], LOW);
      digitalWrite(ledPin1[3], LOW);

      digitalWrite(ledPin2[0], LOW);
      digitalWrite(ledPin2[1], LOW);
      digitalWrite(ledPin2[2], LOW);
      digitalWrite(ledPin2[3], LOW);
      digitalWrite(ledPin2[4], LOW);
      byte inNum = 15;
      numconver(inNum);
   }

   else{
      digitalWrite(ledPin1[0], LOW);
      digitalWrite(ledPin1[1], LOW);
      digitalWrite(ledPin1[2], LOW);
      digitalWrite(ledPin1[3], LOW);

      digitalWrite(ledPin2[0], LOW);
      digitalWrite(ledPin2[1], LOW);
      digitalWrite(ledPin2[2], LOW);
      digitalWrite(ledPin2[3], LOW);
      digitalWrite(ledPin2[4], LOW);
      byte inNum = 12;
      numconver(inNum);
   }
 }

 else if(state2==1){
  byte inNum = 8;
  numconver(inNum);
 }

 else if(state3==1){
  byte inNum = 4;
  numconver(inNum);
 }

 else if(state4==1){
  byte inNum = 0;
  numconver(inNum);
 }

 else{
   digitalWrite(ledPin1[0], LOW);
   digitalWrite(ledPin1[1], LOW);
   digitalWrite(ledPin1[2], LOW);
   digitalWrite(ledPin1[3], LOW);

   digitalWrite(ledPin2[0], LOW);
   digitalWrite(ledPin2[1], LOW);
   digitalWrite(ledPin2[2], LOW);
   digitalWrite(ledPin2[3], LOW);
   digitalWrite(ledPin2[4], LOW);
 }


    

    



}
