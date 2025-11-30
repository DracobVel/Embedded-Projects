#include <Servo.h>
#include "dht.h"

dht DHT11;
Servo servo;

int loc;

void setup() {
  pinMode(A4,INPUT);
  servo.attach(2);

}

void loop() {
 DHT11.read11(3);
 
 if((DHT11.temperature >= 60 && DHT11.humidity >= 72) && analogRead(A4) >= 530 ){

   for(loc = 0; loc <= 180 ; loc++){
     servo.write(loc);
     delay(5);
    }

 }

 }



