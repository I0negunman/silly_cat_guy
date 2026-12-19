typedef enum {
    CURIOUS,
    TIME,
} eye_state_t;

struct EyeFrame {
    int x1, y1, w1, h1;
    int x2, y2, w2, h2;
};

static EyeFrame eye_animation_curious[] = {
    {100, 150, 20, 30, 150, 150, 20, 30},
    {80, 150, 20, 30, 130, 150, 20, 30},
    {60, 150, 15, 30, 110, 150, 20, 30},
    {80, 150, 20, 30, 130, 150, 20, 30},
    {100, 150, 20, 30, 150, 150, 20, 30},
    {120, 150, 20, 30, 170, 150, 20, 30},
    {140, 150, 20, 30, 190, 150, 15, 30},
    {120, 150, 20, 30, 170, 150, 20, 30},
    {100, 150, 20, 30, 150, 150, 20, 30},
    {80, 150, 20, 30, 130, 150, 20, 30},
};

static eye_state_t eye_state = CURIOUS;
static int eye_animation_curious_frame = 0;
static EyeFrame frame;
static EyeFrame prev_frame = eye_animation_curious[sizeof(eye_animation_curious)/sizeof(*eye_animation_curious) - 1];


void eye_animation(Adafruit_GC9A01A &tft) {
  switch (eye_state){
    case CURIOUS:
    
    if (eye_animation_curious_frame < (sizeof(eye_animation_curious)/sizeof(*eye_animation_curious) - 1)) {
      frame = eye_animation_curious[eye_animation_curious_frame];

      drawEllipse(tft, frame.x1, frame.y1, frame.w1, frame.h1, GC9A01A_CYAN);
      drawEllipse(tft, frame.x2, frame.y2, frame.w2, frame.h2, GC9A01A_CYAN); 
      delay(50);
      drawEllipse(tft, prev_frame.x1, prev_frame.y1, prev_frame.w1, prev_frame.h1, GC9A01A_BLACK);
      drawEllipse(tft, prev_frame.x2, prev_frame.y2, prev_frame.w2, prev_frame.h2, GC9A01A_BLACK); 
      drawEllipse(tft, frame.x1, frame.y1, frame.w1, frame.h1, GC9A01A_CYAN);
      drawEllipse(tft, frame.x2, frame.y2, frame.w2, frame.h2, GC9A01A_CYAN); 

      prev_frame = eye_animation_curious[eye_animation_curious_frame];
      eye_animation_curious_frame++;
      return;
    }
    else {
      if (eye_animation_curious_frame == (sizeof(eye_animation_curious)/sizeof(*eye_animation_curious) - 1)) {
        tft.setTextSize(7);
        tft.setTextColor(GC9A01A_CYAN);
        tft.setCursor(175, 110);
        tft.println("!");
        eye_animation_curious_frame++;
        return;
      }
      if (eye_animation_curious_frame == (sizeof(eye_animation_curious)/sizeof(*eye_animation_curious))) {
        tft.fillScreen(GC9A01A_BLACK);
        tft.setTextSize(5);
        tft.setCursor(40, 130);
        tft.println("Hello!");
        eye_animation_curious_frame++;
        return;
        //eye_animation_curious_frame = 0;
        eye_state = TIME;
      }
      return;
    }
  }
}


void drawEllipse(Adafruit_GC9A01A &tft, int16_t x0, int16_t y0, int16_t rx, int16_t ry, uint16_t color) {
  int32_t x = 0;
  int32_t y = ry;
  int32_t rx2 = (int32_t)rx * rx;
  int32_t ry2 = (int32_t)ry * ry;
  int32_t fx2 = 4 * rx2;
  int32_t fy2 = 4 * ry2;
  int32_t s;

  tft.startWrite();

  // Регион 1
  for (x = 0, y = ry, s = 2 * ry2 + rx2 * (1 - 2 * ry); ry2 * x <= rx2 * y; x++) {
    tft.writePixel(x0 + x, y0 + y, color);
    tft.writePixel(x0 - x, y0 + y, color);
    tft.writePixel(x0 + x, y0 - y, color);
    tft.writePixel(x0 - x, y0 - y, color);
    if (s >= 0) {
      s += fx2 * (1 - y);
      y--;
    }
    s += ry2 * ((4 * x) + 6);
  }

  // Регион 2
  for (x = rx, y = 0, s = 2 * rx2 + ry2 * (1 - 2 * rx); rx2 * y <= ry2 * x; y++) {
    tft.writePixel(x0 + x, y0 + y, color);
    tft.writePixel(x0 - x, y0 + y, color);
    tft.writePixel(x0 + x, y0 - y, color);
    tft.writePixel(x0 - x, y0 - y, color);
    if (s >= 0) {
      s += fy2 * (1 - x);
      x--;
    }
    s += rx2 * ((4 * y) + 6);
  }

  tft.endWrite();
}