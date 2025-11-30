#include <ESP8266WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h" 

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
char keyIndex = 0;
WiFiClient client;

unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

int state;
unsigned long start;
unsigned long atm;

int buzzer = 5;
int flame = 13;
int led = 14;


void setup() 
{
  Serial.begin(115200);
  while(!Serial)
  {

  }
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
  start = millis();
  pinMode(flame, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(led, OUTPUT);

}

void sTone(int pitch, int time)
{
  for(long i = 0; i < time*1000L; i += 2*pitch)
  {
    digitalWrite(buzzer, HIGH);
    delayMicroseconds(pitch);
    digitalWrite(5, LOW);
    delayMicroseconds(pitch);
  }
}

void loop() 
{
  if(WiFi.status() != WL_CONNECTED)
  {
    Serial.print("Attempting to connect to: ");
    Serial.println(SECRET_SSID);
    while(WiFi.status() != WL_CONNECTED)
    {
      WiFi.begin(ssid, pass);
      Serial.print(".");
      delay(5000);
    }
    digitalWrite(led, HIGH);
    delay(250);
    digitalWrite(led, LOW);
    Serial.println("\nConnected");
  }

  int state = digitalRead(flame);
  Serial.println("Value: ");
  Serial.println(state);
  delay(250);

  if(state == HIGH)
  {
  }

  else
  {
    sTone(2000, 1000);
  }


  atm = millis();

  if(atm-start >= 20000)
  {
    int x = ThingSpeak.writeField(myChannelNumber, 1, state, myWriteAPIKey);
    if(x=200)
    {
      Serial.println("Update Success");
      digitalWrite(led, HIGH);
      delay(500);
      digitalWrite(led, LOW);
    }
    else
    {
      Serial.println("Error Code " + String(x));
    }

    start = millis();

  }

}
