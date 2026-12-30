#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>
#include <ESP8266WiFi.h>
#include <time.h>

// Пины для Wemos D1 mini (используются аппаратные D5=SCK и D7=MOSI)
#define TFT_CS   D8
#define TFT_DC   D2
#define TFT_RST  D1 // Укажите -1, если пин RST дисплея не подключен или соединен с RST платы

// Инициализация через аппаратный SPI (максимальная скорость)
Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_RST);
int timezone = 10800;
int dst = 0; 

const char* ssid = "FCCPS";//"katz_core";
const char* password = "Clinic@1";//"katz_goida";

bool connected = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("GC9A01A Test!");
  tft.begin();
  tft.setRotation(2); // Ориентация экрана (0..3)
  tft.fillScreen(GC9A01A_BLACK);
  WiFi.begin(ssid, password);
  
}

void loop() {
  eye_animation(tft);
}


