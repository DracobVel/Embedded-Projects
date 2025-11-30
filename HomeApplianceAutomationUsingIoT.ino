#include <ESP8266WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h" // always include thingspeak header file after other header files and custom macros
#include "Servo.h"
#include "IRremoteESP8266.h"
#include <IRrecv.h>
#include <IRutils.h>

Servo servo;

int irpin = 14;
int ledpin = 16;
int buzzer = 5;
int servpin = 0;
int input;
IRrecv irrecv(irpin);
decode_results results;

char ssid[] = SECRET_SSID;   // your network SSID (name) 
char pass[] = SECRET_PASS;   // your network password
int keyIndex = 0;            // your network key Index number (needed only for WEP)
int sel;
WiFiClient  client;

unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

// Initialize our values
int device = 0;
int type = 0;

void setup() {
  Serial.begin(115200);  // Initialize serial
  irrecv.enableIRIn();
  while (!Serial) {
    ; // wait for serial port to connect. Needed for Leonardo native USB port only
  }
  
  WiFi.mode(WIFI_STA); 
  ThingSpeak.begin(client);  // Initialize ThingSpeak

  servo.attach(servpin);
  servo.write(0);

  pinMode(ledpin, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void irinput()
{
  if (irrecv.decode(&results))
  {
    Serial.println(results.value);
    input =  results.value;
    Serial.println("");
    switch(input)
    {
      case 16738455:
        sel = 1;
        device = 1;
        type = 1;
        break;
      case 16750695:
        sel = 2;
        device = 0;
        type = 0;
        break;
      case 16756815:
        sel = 3;
        device = 1;
        type = 2;
        break;
      case 16724175:
        sel = 4;
        device = 0;
        type = 0;
        break;
      case 16718055:
        sel = 5;
        device = 1;
        type = 3;
        break;
      case 16743045:
        sel = 6;
        device = 0;
        type = 0;
        break;
    }
    irrecv.resume();
  }
}

void sTone(int pitch, int time)
{
  for (long i = 0; i < time*1000L; i += 2*pitch)
  {
    digitalWrite(buzzer, HIGH);
    delayMicroseconds(pitch);
    digitalWrite(5, LOW);
    delayMicroseconds(pitch);
  }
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

  irinput();

  if(sel == 1)
  {
    digitalWrite(ledpin, HIGH);
    delay(500);
    digitalWrite(ledpin,LOW);
    delay(500);
  }

  else if(sel == 2)
  {
    digitalWrite(ledpin, LOW);
    delay(500);
  }

  else if(sel == 3)
  {
    sTone(2000, 1000);
  }


  else if(sel == 4)
  {
   
  }

  else if(sel == 5)
  {
   servo.write(90);
   delay(500);
   servo.write(180);
   delay(500);
   irinput();
  }


  else if(sel == 6)
  {
    servo.write(0);
    delay(500);
  }

  Serial.println(device);
  Serial.println(type);

  // set the fields with the values
  ThingSpeak.setField(1, device);
  ThingSpeak.setField(2, type);

  // write to the ThingSpeak channel
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if(x == 200){
    Serial.println("Channel update successful.");
  }
  else{
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }

  irinput();
  
  delay(500); // Wait 20 seconds to update the channel again
}
