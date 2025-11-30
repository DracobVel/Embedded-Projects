
#include <ESP8266WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h" // always include thingspeak header file after other header files and custom macros

char ssid[] = SECRET_SSID;   // your network SSID (name) 
char pass[] = SECRET_PASS;   // your network password
int keyIndex = 0;            // your network key Index number (needed only for WEP)
WiFiClient  client;

unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

// Initialize our values

int lednum = 0;
int read = 0;

//String myStatus = "";

int lightpin = A0;
int ledpin1 = 16;
int ledpin2 = 5;
int ledpin3 = 4;
int ledpin4 = 0;
int ledpin5 = 2;
int ledpin6 = 14;
int ledpin7 = 12;
int ledpin8 = 13;
int ledpin9 = 15;

void setup() {
  Serial.begin(115200);  // Initialize serial
  while (!Serial) {
    ; // wait for serial port to connect. Needed for Leonardo native USB port only
  }
  
  WiFi.mode(WIFI_STA); 
  ThingSpeak.begin(client);  // Initialize ThingSpeak

  pinMode (ledpin1, OUTPUT);
  pinMode (ledpin2, OUTPUT);
  pinMode (ledpin3, OUTPUT);
  pinMode (ledpin4, OUTPUT);
  pinMode (ledpin5, OUTPUT);
  pinMode (ledpin6, OUTPUT);
  pinMode (ledpin7, OUTPUT);
  pinMode (ledpin8, OUTPUT);
  pinMode (ledpin9, OUTPUT);

}

void loop() {

  // Connect or reconnect to WiFi
  if(WiFi.status() != WL_CONNECTED){
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(SECRET_SSID);
    while(WiFi.status() != WL_CONNECTED){
      WiFi.begin(ssid, pass);  // Connect to WPA/WPA2 network. Change this line if using open or WEP network
      Serial.print(".");
      delay(5000);     
    } 
    Serial.println("\nConnected.");
  }

  read = analogRead(lightpin);
  Serial.println(read);
  Serial.println(lednum);

  if((read >= 0) && (read < 300))
  {
    digitalWrite(ledpin1, HIGH);
    digitalWrite(ledpin2, HIGH);
    digitalWrite(ledpin3, HIGH);
    digitalWrite(ledpin4, HIGH);
    digitalWrite(ledpin5, HIGH);
    digitalWrite(ledpin6, HIGH);
    digitalWrite(ledpin7, HIGH);
    digitalWrite(ledpin8, HIGH);
    digitalWrite(ledpin9, HIGH);
    lednum = 10;
  }
  
  else if ((read >= 300) && (read < 600))
  {
    digitalWrite(ledpin1, HIGH);
    digitalWrite(ledpin2, HIGH);
    digitalWrite(ledpin3, HIGH);
    digitalWrite(ledpin4, HIGH);
    digitalWrite(ledpin5, HIGH);
    digitalWrite(ledpin6, LOW);
    digitalWrite(ledpin7, LOW);
    digitalWrite(ledpin8, LOW);
    digitalWrite(ledpin9, LOW);
    lednum = 5;
  }

  else if ((read >= 600) && (read < 1000))
  {
    digitalWrite(ledpin1, HIGH);
    digitalWrite(ledpin2, LOW);
    digitalWrite(ledpin3, LOW);
    digitalWrite(ledpin4, LOW);
    digitalWrite(ledpin5, LOW);
    digitalWrite(ledpin6, LOW);
    digitalWrite(ledpin7, LOW);
    digitalWrite(ledpin8, LOW);
    digitalWrite(ledpin9, LOW);
    lednum = 1;
  }

  else
  {
    digitalWrite(ledpin1, LOW);
    digitalWrite(ledpin2, LOW);
    digitalWrite(ledpin3, LOW);
    digitalWrite(ledpin4, LOW);
    digitalWrite(ledpin5, LOW);
    digitalWrite(ledpin6, LOW);
    digitalWrite(ledpin7, LOW);
    digitalWrite(ledpin8, LOW);
    digitalWrite(ledpin9, LOW);
    lednum = 0;
  }



  // set the fields with the values
  ThingSpeak.setField(1, lednum);
  ThingSpeak.setField(2, read);


  // figure out the status message
 // if(number1 > number2){
   // myStatus = String("field1 is greater than field2"); 
 // }
  //else if(number1 < number2){
    //myStatus = String("field1 is less than field2");
  //}
  //else{
   // myStatus = String("field1 equals field2");
  //}
  
  // set the status
  //ThingSpeak.setStatus(myStatus);
  
  // write to the ThingSpeak channel
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if(x == 200){
    Serial.println("Channel update successful.");
  }
  else{
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
  
  // change the values
 // number1++;
  //if(number1 > 99){
   // number1 = 0;
 // }
  //number2 = random(0,100);


  delay(2500); // Wait 20 seconds to update the channel again
}
