int ledPin[] = {13, 12, 11, 10, 9};

int b = 8;
int a = 7;
int g = 6;
int f = 5;
int c = 4;
int e = 3;
int d = 2;

int switch1 = 1;
int state1 = 0;

void setup() {

  pinMode(ledPin[0], OUTPUT);
  pinMode(ledPin[1], OUTPUT);
  pinMode(ledPin[2], OUTPUT);
  pinMode(ledPin[3], OUTPUT);
  pinMode(ledPin[4], OUTPUT);

  pinMode(b, OUTPUT);
  pinMode(a, OUTPUT);
  pinMode(g, OUTPUT);
  pinMode(f, OUTPUT);
  pinMode(c, OUTPUT);
  pinMode(e, OUTPUT);
  pinMode(d, OUTPUT);

  pinMode(switch1, INPUT);


}
void numconver(byte x){
  byte input = x;
  int output = x-8;

  for(int i = 0; i < 5; i++){
    if(bitRead(input, i)==1){
      digitalWrite(ledPin[i],HIGH);
    }
    else{
      digitalWrite(ledPin[i],LOW);
    }

  }

  displayseg(output);



}

void displayseg(int num){
  int whole = num;
  int tens = whole/10;
  segcontrol(tens);
  delay(500);
  int ones = whole%10;
  segcontrol(ones);
  delay(500);
}

void segcontrol(int val){

  if(val == 0){

     digitalWrite(a,HIGH);
     digitalWrite(b,HIGH);
     digitalWrite(c,HIGH);
     digitalWrite(d,HIGH);
     digitalWrite(e,HIGH);
     digitalWrite(f,HIGH);
     digitalWrite(g,LOW);


  }

  else if(val == 1){

     digitalWrite(a,LOW);
     digitalWrite(b,HIGH);
     digitalWrite(c,HIGH);
     digitalWrite(d,LOW);
     digitalWrite(e,LOW);
     digitalWrite(f,LOW);
     digitalWrite(g,LOW);



  }

  else if(val == 2){

     digitalWrite(a,HIGH);
     digitalWrite(b,HIGH);
     digitalWrite(c,LOW);
     digitalWrite(d,HIGH);
     digitalWrite(e,HIGH);
     digitalWrite(f,LOW);
     digitalWrite(g,HIGH);



  }

  else if(val == 3){

     digitalWrite(a,HIGH);
     digitalWrite(b,HIGH);
     digitalWrite(c,HIGH);
     digitalWrite(d,HIGH);
     digitalWrite(e,LOW);
     digitalWrite(f,LOW);
     digitalWrite(g,HIGH);



  }

  else if(val == 4){

     digitalWrite(a,LOW);
     digitalWrite(b,HIGH);
     digitalWrite(c,HIGH);
     digitalWrite(d,LOW);
     digitalWrite(e,LOW);
     digitalWrite(f,HIGH);
     digitalWrite(g,HIGH);



  }

  else if(val == 5){

     digitalWrite(a,HIGH);
     digitalWrite(b,LOW);
     digitalWrite(c,HIGH);
     digitalWrite(d,HIGH);
     digitalWrite(e,LOW);
     digitalWrite(f,HIGH);
     digitalWrite(g,HIGH);



  }

  else if(val == 6){

     digitalWrite(a,HIGH);
     digitalWrite(b,LOW);
     digitalWrite(c,HIGH);
     digitalWrite(d,HIGH);
     digitalWrite(e,HIGH);
     digitalWrite(f,HIGH);
     digitalWrite(g,HIGH);



  }

  else if(val == 7){

     digitalWrite(a,HIGH);
     digitalWrite(b,HIGH);
     digitalWrite(c,HIGH);
     digitalWrite(d,LOW);
     digitalWrite(e,LOW);
     digitalWrite(f,LOW);
     digitalWrite(g,LOW);



  }

  else if(val == 8){

     digitalWrite(a,HIGH);
     digitalWrite(b,HIGH);
     digitalWrite(c,HIGH);
     digitalWrite(d,HIGH);
     digitalWrite(e,HIGH);
     digitalWrite(f,HIGH);
     digitalWrite(g,HIGH);



  }

  else if(val == 9){

     digitalWrite(a,HIGH);
     digitalWrite(b,HIGH);
     digitalWrite(c,HIGH);
     digitalWrite(d,LOW);
     digitalWrite(e,LOW);
     digitalWrite(f,HIGH);
     digitalWrite(g,HIGH);


  }
  else {
    digitalWrite(a,LOW);
    digitalWrite(b,LOW);
    digitalWrite(c,LOW);
    digitalWrite(d,LOW);
    digitalWrite(e,LOW);
    digitalWrite(f,LOW);
    digitalWrite(g,LOW);

  }


}




void loop() {
  int state1 = digitalRead(switch1);

  if (state1==1){

    digitalWrite(ledPin[0],LOW);
    digitalWrite(ledPin[1],LOW);
    digitalWrite(ledPin[2],LOW);
    digitalWrite(ledPin[3],LOW);
    digitalWrite(ledPin[4],LOW);

    digitalWrite(a,LOW);
    digitalWrite(b,LOW);
    digitalWrite(c,LOW);
    digitalWrite(d,LOW);
    digitalWrite(e,LOW);
    digitalWrite(f,LOW);
    digitalWrite(g,LOW);
    byte inNum = 31;
    numconver(inNum);
    }


  else{
    digitalWrite(ledPin[0],LOW);
    digitalWrite(ledPin[1],LOW);
    digitalWrite(ledPin[2],LOW);
    digitalWrite(ledPin[3],LOW);
    digitalWrite(ledPin[4],LOW);

    digitalWrite(a,LOW);
    digitalWrite(b,LOW);
    digitalWrite(c,LOW);
    digitalWrite(d,LOW);
    digitalWrite(e,LOW);
    digitalWrite(f,LOW);
    digitalWrite(g,LOW);
  }



 
}
