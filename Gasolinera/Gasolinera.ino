#include <LiquidCrystal_I2C.h>
#include <Wire.h>

LiquidCrystal_I2C lcd(0x22, 16, 2);

const int gasPin = A0;
const int umbralAlto = 900;
const int umbralBajo= 850;
const int buzzer=4;
bool gasAlto=false;
int GA = 0;
int precio= 1;

void setup()
{
  Serial.begin(9600); // AÑADIDO

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("GASOLINA");
  lcd.setCursor(0, 1);
  lcd.print("1,20 Euros/L");
}

void loop()
{
  int nivelGas = analogRead(gasPin);

  Serial.println(nivelGas); // AÑADIDO
  delay(200); // AÑADIDO

  if(nivelGas < umbralBajo){
    gasAlto = false;
  }
  else if(nivelGas > umbralAlto){
    gasAlto = true;
  }
  
  if(gasAlto && precio==1 && GA==0){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("GAS ALTO");
    lcd.setCursor(0, 1);
    lcd.print("PELIGRO!");
    tone(4,1000);
    GA=1;
    precio=0;
  }

  if(!gasAlto && precio==0 && GA==1){
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("GASOLINA");  
    lcd.setCursor(0, 1);
    lcd.print("1,20 Euros/L");
    noTone(buzzer);  
    GA=0;
    precio=1;
  }
}