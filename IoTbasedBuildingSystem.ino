#include <LiquidCrystal_I2C.h>
#include <ESP8266WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h" 

LiquidCrystal_I2C lcd(0x27, 20, 4);

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
char keyIndex = 0;
WiFiClient client;

const int trigpin1 = 13;
const int echopin1 = 15;
const int trigpin2 = 12;
const int echopin2 = 14;

const int LED1 = 16;
const int LED2 = 0;
const int LED3 = 2;

long duration1;
int distance1;
long duration2;
int distance2;

int count;

unsigned long start;
unsigned long atms;


unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

void setup() 
{
  Serial.begin(115200);
  while(!Serial)
  {

  }
  lcd.init();
  lcd.backlight();
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
  pinMode(trigpin1, OUTPUT);
  pinMode(echopin1, INPUT);
  pinMode(trigpin2, OUTPUT);
  pinMode(echopin2, INPUT);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);

  start = millis();

}

int sensor1()
{
  digitalWrite(trigpin1, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpin1, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigpin1, LOW);

  duration1 = pulseIn(echopin1, HIGH);
  distance1 = duration1*0.034/2;
  return distance1;
}

int sensor2()
{
  digitalWrite(trigpin2, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpin2, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigpin2, LOW);

  duration2 = pulseIn(echopin2, HIGH);
  distance2 = duration2*0.034/2;
  return distance2;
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
  }

    Serial.print("1: ");
    Serial.println(sensor1());
    delay(500);
    Serial.print("2: ");
    Serial.println(sensor2());
    delay(500);




    if(sensor1() <= 13)
    {
      if(count>=12)
      {

        Serial.println("Max occupant reached");
        lcd.setCursor(1,0);
        lcd.print("Max Occupants");
        delay(1000);
        lcd.clear();
      }
      else
      {
        count++;
        Serial.println("Occupant Entered");
        lcd.setCursor(1,0);
        lcd.print("Occupants");
        lcd.setCursor(1,1);
        lcd.print("Entered");
        delay(1000);
        lcd.clear();
      }
    }

    if(sensor2() <= 13)
    {
      if(count<=0)
      {
        Serial.println("Empty Room");
        lcd.setCursor(1,0);
        lcd.print("Room Empty");
        delay(1000);
        lcd.clear();
      }
      else
      {
        count--;
        Serial.println("Occupant Exited");
        lcd.setCursor(1,0);
        lcd.print("Occupants");
        lcd.setCursor(1,1);
        lcd.print("Exited");
        delay(1000);
        lcd.clear();
      }
    }

    lcd.setCursor(1,0);
    lcd.print("Max 12");
    lcd.setCursor(1,1);
    lcd.print("Occupants: ");
    lcd.print(count);
    Serial.print("Count: ");
    Serial.println(count);
    delay(1000);
    lcd.clear();

    if(count<=0)
    {
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
      digitalWrite(LED3, LOW);
    }

    if(count > 0 && count <= 4)
    {
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, LOW);
      digitalWrite(LED3, LOW);
    }

    if(count > 4 && count <= 8)
    {
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, HIGH);
      digitalWrite(LED3, LOW);
    }

    if(count > 8 && count <= 11)
    {
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, HIGH);
      digitalWrite(LED3, HIGH);  
    }

    if(count == 12)
    {
      digitalWrite(LED1, LOW);
      digitalWrite(LED2, LOW);
      digitalWrite(LED3, LOW);
      delay(500);
      digitalWrite(LED1, HIGH);
      digitalWrite(LED2, HIGH);
      digitalWrite(LED3, HIGH);  
      delay(500);
    }


    atms = millis();

    if(atms-start >= 20000)
    {
     int x = ThingSpeak.writeField(myChannelNumber,1,count,myWriteAPIKey);
     if(x==200)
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
