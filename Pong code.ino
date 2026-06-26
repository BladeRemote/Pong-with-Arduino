#include <Adafruit_GFX.h>
#include <Adafruit_GrayOLED.h>
#include <Adafruit_SPITFT.h>
#include <Adafruit_SPITFT_Macros.h>
#include <gfxfont.h>
#include <Adafruit_SSD1306.h>
#include <splash.h>
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// The reset pin is not used on most I2C modules, so we use -1
// Screen dimensions
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Custom character bitmap (e.g., 16x16)
const unsigned char paddle[] PROGMEM = {
  0b11000000,
  0b11000000,
  0b11000000,
  0b11000000,
  0b11000000,
  0b11000000,
  0b11000000,
  0b11000000
};
const unsigned char ball[] PROGMEM = {
  0x3C,
  0x7E,
  0xFF,
  0xFF,
  0xFF,
  0xFF,
  0x7E,
  0x3C
};
int ballx=64;
int bally=0;
int balldx=1;
int balldy=1;
int paddlely=0;
int paddlery=0;
void setup() {
  Serial.begin(9600);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C); // Common I2C address 0x3C
  display.clearDisplay();
  display.setTextSize(1);      // Set text size (1-8)
  display.setTextColor(SSD1306_WHITE);
  for (int i=0; i<4; i++){
    display.setCursor(25,25);
    display.print("Welcome to ___");
    display.display();
    delay(100);
    display.clearDisplay();
    display.display();
    delay(100);
  }
  display.print("Welcome to ___");
  display.display();
}
void loop() {
// drawBitmap(x, y, bitmap_data, width, height, color)
  display.clearDisplay();
  display.drawBitmap(ballx, bally, ball, 8, 8, WHITE);
  if(ballx==0){
    display.clearDisplay();
    display.setCursor(25,25);
    display.print("Player 2 won!");
    display.display();
    delay(1000);
    exit(0);
  }
  if (ballx==8 && abs(bally-paddlely)<=7){
    balldx=1;
    //Serial.println("Left Paddle");
  }
  if(ballx==SCREEN_WIDTH-8){
    display.clearDisplay();
    display.setCursor(25,25);
    display.print("Player 1 won!");
    display.display();
    delay(1000);
    exit(0);
  }
  if(bally==0){
    balldy=1;
    //Serial.println("Top");
  }
  if (ballx==112 && abs(bally-paddlery)<=7){
    balldx=-1;
    //Serial.println("Right paddle");
  }
  if(bally==SCREEN_HEIGHT-8){
    balldy=-1;
    //Serial.println("Bottom");
  }
  ballx+=balldx;
  bally+=balldy;
  int rawA0 = constrain(analogRead(A0), 128, 896);
  int rawA1 = constrain(analogRead(A1), 128, 896);
  paddlely = map(rawA0, 128, 896, 0, 56);
  paddlery = map(rawA1, 128, 896, 0, 56);
  display.fillRect(7,paddlely,1,8,SSD1306_WHITE);
  display.fillRect(120,paddlery,1,8,SSD1306_WHITE);
  display.display();
  delay(10);
  Serial.print(ballx);
  Serial.print(", ");
  Serial.println(bally-paddlery);
}