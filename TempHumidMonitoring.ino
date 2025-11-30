#include "dht.h"
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 20, 4);
dht DHT11;

void setup() 
{
  lcd.init();
  lcd.backlight();  



}

void loop() 
{
  DHT11.read11(13);
  lcd.setCursor(1,0);
  lcd.print("Temp.: ");
  lcd.print(DHT11.temperature);
  lcd.print(" C");
  lcd.setCursor(1,1);
  lcd.print("Humid.: ");
  lcd.print(DHT11.humidity);
  lcd.print("%");
  delay(1000);
  lcd.clear();
}
