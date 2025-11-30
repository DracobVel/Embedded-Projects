#include <LiquidCrystal_I2C.h>
#include <Servo.h>
Servo servo;
LiquidCrystal_I2C lcd(0x27, 20, 4);
int  test = 0;
int sensorState = 7;
int sensorPin = A0;

void setup() {
  Serial.begin(9600);
  servo.attach(12);
  lcd.init();
  lcd.backlight();
  pinMode(sensorState, OUTPUT);
  digitalWrite(sensorState, LOW);

}
void on()
{
 servo.write(180);
 delay(500);
}
void off()
{
  servo.write(90);
  delay(1000);
}

int moistureVal()
{
  digitalWrite(sensorState, HIGH);
  delay(10);
  int val = analogRead(sensorPin);
  digitalWrite(sensorState, LOW);
  return val;
}

void loop() {
  Serial.print("Analog output: ");
  Serial.println(moistureVal());

  while(moistureVal() >= 561)
  {
    lcd.setCursor(1,0);
    lcd.print("Dry");
    on();
    Serial.print("Analog output: ");
    Serial.println(moistureVal());
    delay(1000);
    lcd.clear();
  }

  if(moistureVal() >= 401 && moistureVal()<= 560)
  {
    lcd.setCursor(1,0);
    lcd.print("Moist");
    delay(1000);
    lcd.clear();
  }
  else if(moistureVal() >= 301 && moistureVal()<= 400)
  {
    lcd.setCursor(1,0);
    lcd.print("Recently");
    lcd.setCursor(1,1);
    lcd.print("Watered");
    delay(1000);
    lcd.clear();
  }
  else if(moistureVal() <= 300)
  {
    lcd.setCursor(1,0);
    lcd.print("Drowning");
    delay(1000);
    lcd.clear();
  }

  off();

}
