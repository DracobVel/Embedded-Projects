#include <ESP8266WiFi.h>
#include <LiquidCrystal_I2C.h>
#include "secrets.h"
#include "ThingSpeak.h" 

LiquidCrystal_I2C lcd(0x27, 20, 4);

char ssid[] = SECRET_SSID;
char pass[] = SECRET_PASS;
char keyIndex = 0;
WiFiClient client;

unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;
unsigned long start;
unsigned long atm;

//#define pin 13
int signal = A0;

int level = 0;

void setup() {
  Serial.begin(115200);
  while(!Serial)
  {

  }
  lcd.init();
  lcd.backlight();
  WiFi.mode(WIFI_STA);
  ThingSpeak.begin(client);
  start = millis();
}

void sensor() 
{
  level = (520.00-((analogRead(signal)/1023.00)* 520.00));
  Serial.print("Volume: ");
  Serial.print(level);
  Serial.println(" L");
} 

void loop() {
  if(WiFi.status() != WL_CONNECTED)
  {
    Serial.print("Attempting to connect to: ");
    Serial.println(SECRET_SSID);
    while(WiFi.status() != WL_CONNECTED)
    {
      WiFi.begin(ssid,pass);
      Serial.print(".");
      delay(5000);
    }
    Serial.println("\nConnected.");
  }
  
  sensor();

  if(level <= 100)
  {
    lcd.setCursor(1,0);
    lcd.print(level);
    lcd.print(" L");
    lcd.setCursor(1,1);
    lcd.print("Low");
    delay(1000);
    lcd.clear();
  }


  else if(level >= 101 && level <= 249)
   {
    lcd.setCursor(1,0);
    lcd.print(level);
    lcd.print(" L");
    lcd.setCursor(1,1);
    lcd.print("Medium");
    delay(1000);
    lcd.clear();
   }

  else if(level >= 250)
   {
    lcd.setCursor(1,0);
    lcd.print(level);
    lcd.print(" L");
    lcd.setCursor(1,1);
    lcd.print("High");
    delay(1000);
    lcd.clear();
   }

   atm = millis();

  if(atm-start>=60000)
  {
     int x = ThingSpeak.writeField(myChannelNumber, 1, level, myWriteAPIKey);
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
