// i2r-06 (ESP32-S3) + 3.5" IPS ILI9488 LCD "Hello world" 테스트
// 핀 (1~14 범위 사용): SCK=12, MOSI=11, MISO=13, CS=10, DC=8, RST=9, BL=14
// 터치: TCS=7, TIRQ=6

#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

#ifndef TFT_BL
  #define TFT_BL 14  // 기본 백라이트 핀 (i2r-06 보드 기준)
#endif
#ifndef TFT_BACKLIGHT_ON
  #define TFT_BACKLIGHT_ON HIGH
#endif

void setup() {
  Serial.begin(115200);

  // 백라이트 켜기
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, TFT_BACKLIGHT_ON);

  // TFT 초기화
  tft.init();
  tft.setRotation(1); // 가로 모드
  tft.fillScreen(TFT_BLACK);

  // 텍스트 설정 (흰색, 배경 투명)
  tft.setTextColor(TFT_WHITE);
  
  // 화면 정중앙에 "Hello world" 출력 (폰트 크기 4)
  tft.drawCentreString("Hello world", 240, 160, 4);

  Serial.println("Hello world Displayed!");
}

int color_state = 0;

void loop() {
  delay(2000); // 2초 대기
  
  // 색상 변경 테스트
  if (color_state == 0) {
    tft.fillScreen(TFT_RED);
    color_state = 1;
  } else if (color_state == 1) {
    tft.fillScreen(TFT_GREEN);
    color_state = 2;
  } else {
    tft.fillScreen(TFT_BLUE);
    color_state = 0;
  }
  
  // 배경이 바뀔 때마다 글자를 다시 그려줍니다
  tft.setTextColor(TFT_WHITE);
  tft.drawCentreString("Hello world", 240, 160, 4);
}
