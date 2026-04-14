#include <SoftwareSerial.h>   // Incluimos la librería  SoftwareSerial
#include "DHT.h"
#include <Wire.h>
#include <TimeLib.h>
#include <LiquidCrystal_I2C.h>
#include <DS1307RTC.h>
#define DHTPIN 6
#define DHTTYPE DHT11
tmElements_t tm;
LiquidCrystal_I2C lcd(0x27, 20, 4);
SoftwareSerial Serial1(5, 2);
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  lcd.init();
  lcd.backlight();
  dht.begin();
  Serial.begin(9600);
  Serial1.begin(9600);
  while (!Serial) ; // wait for serial
}

void loop() {
  int adc_MQ7 = analogRead(A0); //Lemos la salida analógica del MQ
  int adc_MQ2 = analogRead(A1); //Lemos la salida analógica del MQ


  Serial.print(adc_MQ7);
  Serial.print(",");
  Serial.println(adc_MQ2);

  Serial1.print(dht.readTemperature());       //Muestra la temperatura en el puerto serie (Bluetooth)
  Serial1.print(" °C");
  Serial1.print("|");
  Serial1.print(dht.readHumidity());          //Muestra la humedad relativa en el puerto serie (Bluetooth)
  Serial1.print(" %");
  Serial1.print("|");       //Muestra la temperatura en el puerto serie (Bluetooth)
  Serial1.print(adc_MQ7);
  Serial1.print("|");
  Serial1.print(adc_MQ2);          //Muestra la humedad relativa en el puerto serie (Bluetooth)
  Serial1.print("|");
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(dht.readTemperature());
  lcd.print(" M7:");
  lcd.print(adc_MQ7);
  lcd.setCursor(0, 1);
  lcd.print("H:");
  lcd.print(dht.readHumidity());
  lcd.print(" M2:");
  lcd.print(adc_MQ2);
  delay(4000);

  lcd.backlight();
  lcd.clear();


  if (RTC.read(tm)) {
    lcd.print("Time: ");
    lcd.print(tm.Hour);
    lcd.write(':');
    lcd.print(tm.Minute);
    lcd.write(':');
    lcd.print(tm.Second);
    lcd.setCursor (0, 1);
    lcd.print("Date: ");
    lcd.print(tm.Day);
    lcd.write('/');
    lcd.print(tm.Month);
    lcd.write('/');
    lcd.print(tmYearToCalendar(tm.Year));
    delay(4000);
    lcd.clear();
  }
}
