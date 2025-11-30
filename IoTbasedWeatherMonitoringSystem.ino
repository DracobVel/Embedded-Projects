#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <DHT_U.h>
#include <ESP8266WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h" 
#define dhtpin 0
#define dhttype DHT11

DHT dhtsens(dhtpin, dhttype);
LiquidCrystal_I2C lcd(0x27, 20, 4); // 5, 4

int toggle = 14;

char ssid[] = SECRET_SSID;   
char pass[] = SECRET_PASS;   
int keyIndex = 0;            
WiFiClient  client;

unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

// Initialize our values
float val1 = 0;
float val2 = 1;
//int channel = 1;

void setup() {
  Serial.begin(115200);  // Initialize serial
  while (!Serial) {
    ; // wait for serial port to connect. Needed for Leonardo native USB port only
  }

  lcd.init();
  lcd.backlight();
  WiFi.mode(WIFI_STA); 
  ThingSpeak.begin(client);  // Initialize ThingSpeak
  dhtsens.begin();
 // pinMode(14, INPUT);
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

 // if(digitalRead(14) == 1)
  //{
   // channel++;
    //if(channel > 10)
    //{
    //  channel = 1;
    //}
   // else
   // {

   // }

  //}

  //Serial.println(channel);
  val1 = dhtsens.readTemperature();
  val2 = dhtsens.readHumidity();
  ThingSpeak.setField(1, val1);
  ThingSpeak.setField(2, val2);
  //lcd.setCursor(1, 0);
  //lcd.print(channel);
  lcd.setCursor(1,0);
  lcd.print("Temp.: ");
  lcd.print(val1);
  lcd.print(" C");
  lcd.setCursor(1,1);
  lcd.print("Hum.: ");
  lcd.print(val2);
  lcd.print(" %");
  delay(500);

  Serial.println(val1);
  Serial.println(val2);

  // write to the ThingSpeak channel
  int x = ThingSpeak.writeFields(myChannelNumber, myWriteAPIKey);
  if(x == 200){
    Serial.println("Channel update successful.");
  }
  else{
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
  

  //delay(20000); // Wait 20 seconds to update the channel again
}
