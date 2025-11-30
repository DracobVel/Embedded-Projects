#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <ESP8266WiFi.h>
#include "secrets.h"
#include "ThingSpeak.h" // always include thingspeak header file after other header files and custom macros

Servo servo;
LiquidCrystal_I2C lcd(0x27, 20, 4);


int servpin = 0;
int soilpin = A0;
float moist;

char ssid[] = SECRET_SSID;   // your network SSID (name) 
char pass[] = SECRET_PASS;   // your network password
int keyIndex = 0;            // your network key Index number (needed only for WEP)
WiFiClient  client;

unsigned long myChannelNumber = SECRET_CH_ID;
const char * myWriteAPIKey = SECRET_WRITE_APIKEY;

// Initialize our values


void setup() {
  Serial.begin(115200);  // Initialize serial
  while (!Serial) {
    ; // wait for serial port to connect. Needed for Leonardo native USB port only
  }
  
  servo.attach(servpin);
  lcd.init();
  lcd.backlight();
  //pinMode(soilstate, OUTPUT);
 // digitalWrite(soilstate, LOW);
  WiFi.mode(WIFI_STA); 
  ThingSpeak.begin(client);  // Initialize ThingSpeak
}

void start()
{
  servo.write(0);
  delay(5000);
}

void end()
{
  servo.write(180);
  delay(2000);
}

void moistval()
{
  //digitalWrite(soilstate, HIGH);
  moist = (100.00 - ((analogRead(soilpin)/1023.00)* 100.00));
  Serial.print("Moisture Percentage: ");
  Serial.print(moist);
  Serial.println("%");
 // digitalWrite(soilstate, LOW);
}


void loop() {

  //Connect or reconnect to WiFi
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
  
  moistval();

  if(moist <= 15)
  {
   lcd.setCursor(1,0);
   lcd.print(moist);
   lcd.print("%");
   lcd.setCursor(1,1);
   lcd.print("Dry");
   start();
   end();
   lcd.clear();
  }

  else if(moist >= 16 && moist <= 30)
  {
   lcd.setCursor(1,0);
   lcd.print(moist);
   lcd.print("%");
   lcd.setCursor(1,1);
   lcd.print("Moist");
   delay(250);
   lcd.clear();
  }

  else if(moist >= 31 && moist <= 69)
  {
   lcd.setCursor(1,0);
   lcd.print(moist);
   lcd.print("%");
   lcd.setCursor(1,1);
   lcd.print("Wet");
   delay(250);
   lcd.clear();
  }

  else if(moist >= 70)
  {
   lcd.setCursor(1,0);
   lcd.print(moist);
   lcd.setCursor(1,1);
   lcd.print("Very Wet");
   delay(250);
   lcd.clear();
  }
  
  // write to the ThingSpeak channel
  int x = ThingSpeak.writeField(myChannelNumber, 1, moist, myWriteAPIKey); 
  if(x == 200){
    Serial.println("Channel update successful.");
  }
  else{
    Serial.println("Problem updating channel. HTTP error code " + String(x));
  }
  
  
  
 // delay(20000); // Wait 20 seconds to update the channel again
}
