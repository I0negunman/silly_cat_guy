#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

// Пины для Wemos D1 mini (используются аппаратные D5=SCK и D7=MOSI)
#define TFT_CS   D8
#define TFT_DC   D2
#define TFT_RST  D1 // Укажите -1, если пин RST дисплея не подключен или соединен с RST платы

// Инициализация через аппаратный SPI (максимальная скорость)
Adafruit_GC9A01A tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  tft.begin();
  tft.setRotation(0); // Ориентация экрана (0..3)
  tft.fillScreen(GC9A01A_BLACK);

  // Рисуем круг по центру экрана 240x240
  
}

void loop() {
  eye_animation(tft);
  delay(500);
}


