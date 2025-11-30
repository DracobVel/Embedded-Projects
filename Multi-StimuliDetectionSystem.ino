#define BLYNK_TEMPLATE_ID "TMPL6XEgzLwQt"
#define BLYNK_TEMPLATE_NAME "Project"
#define BLYNK_AUTH_TOKEN "18BAzPxgJCzX6uTQpHvE5az7q6ByJH-E"
#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include "secrets.h"
#include "ThingSpeak.h" 

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
char keyIndex = 0;
WiFiClient client;

unsigned long start;
unsigned long atm;

int Fpin = 13;
int Lpin = A0;
int Ipin = 12;
int buz = 5;
int led = 14;
int mode = 0;
int flame;
int light;
int prox;
int flCount = 0;
int prCount1 = 0;
int prCount0 = 0;


unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

BLYNK_WRITE(V0)
{
  if(param.asInt() == 1)
  {
    mode = 1;
  }
  else
  {
    mode = 0;
  }
}

BLYNK_WRITE(V1)
{
  if(param.asInt() == 1)
  {
    prCount0=0;
    prCount1=0;
    flCount=0;
  }
  else
  {
  }
}

void setup() 
{
  Serial.begin(115200);
  while(!Serial)
  {

  }
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  pinMode(Fpin, INPUT);
  pinMode(Ipin, INPUT);
  pinMode(buz, OUTPUT);
  pinMode(led, OUTPUT);
  start = millis();
}

void sTone(int pitch, int time)
{
  for(long i = 0; i < time*1000L; i += 2*pitch)
  {
    digitalWrite(buz, HIGH);
    delayMicroseconds(pitch);
    digitalWrite(buz, LOW);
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
    Serial.println("\nConnected");
    digitalWrite(led, HIGH);
    delay(250);
    digitalWrite(led, LOW);
    sTone(1500,250);
  }

  Blynk.run();
  flame = digitalRead(Fpin);
  prox = digitalRead(Ipin);
  light = analogRead(Lpin);

  if(prox == 0)
  {
    if(mode==1)
    {
      sTone(2000, 1000);
      prCount1++;
    }
    
    else
    {
      prCount0++;
      delay(1000);
    }
    

  }

  if(flame == 0)
  {
    sTone(3000, 1000);
    flCount++;
  }

  if(light <= 150)
  {
    if(mode == 0)
    {
      digitalWrite(led, HIGH);
      delay(250);
      digitalWrite(led, LOW);
      delay(250);
    }

    else
    {
      
    }

  }

  else
  {

  }

  Serial.print("Flame: ");
  Serial.println(flame);
  Serial.print("Prox: ");
  Serial.println(prox);
  Serial.print("Light: ");
  Serial.println(light);
  Serial.print("Mode: ");
  Serial.println(mode);
  Serial.print("flCount: ");
  Serial.println(flCount);
  Serial.print("prCount0: ");
  Serial.println(prCount0);
  Serial.print("prCount1: ");
  Serial.println(prCount1);
  delay(250);
  ThingSpeak.setField(1, flCount);
  ThingSpeak.setField(2, prCount0);
  ThingSpeak.setField(3, prCount1);
  ThingSpeak.setField(4, light);
  ThingSpeak.setField(5, mode);

  atm=millis();

  if(atm - start >= 20000)
  {
    int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
    if(x == 200)
    {
      Serial.println("Update Success");
    }
    else
    {
      Serial.println("Error Code " + String(x));
    }

    start = millis();

  }

 
}
