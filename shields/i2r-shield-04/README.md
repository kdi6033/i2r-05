# i2r-shield-04 (RS485, RS232, 3.5" IPS LCD HMI)

[← i2r-05 보드 안내로 돌아가기](../../README.md)

<img width="600" alt="i2r-shield-04 보드: LCD 커넥터 J5, microSD 소켓, RS485 단자 J7, RS232 단자 J6, I2C 커넥터 J8 J9" src="https://github.com/kdi6033/i2r-05/blob/main/images/i2r-shield-04.jpg?raw=true" />

i2r-05 보드 위에 끼워 3.5" 터치 LCD와 산업용 통신(RS485, RS232)을 쓰게 해 주는 실드입니다.

| 보드 표시 | 부품 | 하는 일 |
|---|---|---|
| J5 LCD | LCD 커넥터 | 3.5" IPS 터치 LCD(ILI9488, XPT2046) 연결 |
| (위 오른쪽) | microSD 소켓 | 파일 저장, 읽기 |
| J7 RS485 (GND, B-, A+) | 단자대 | RS485 통신 |
| SW1 | 딥 스위치 | RS485 종단 저항 켜기/끄기. 통신선의 맨 끝에 있는 장치만 ON |
| J6 RS232 (RX, TX) | 단자대 | RS232 통신 |
| J8, J9 (SCL, SDA, 5V, GND) | 핀 헤더 | I²C 센서 연결 |
| (위 가운데) | 만능 기판 구멍 | 부품을 직접 납땜해 기능 추가 |

> ⚠️ **핀 확인 필요**: 이 문서는 예전 README 5장(3.5" IPS LCD HMI)과 7장(i2r-shield-04)을 합친 것입니다.
> 두 장의 터치 핀이 서로 다르고(5장: TCS 14, TDO 15, IRQ 16 / 7장: TCS 7, TDO 6, IRQ 5),
> 예제 `examples/hmi-i2r`, `examples/hmi-i2r-01`의 핀도 또 다릅니다. 실제 shield-04 보드의 핀으로 맞춰야 합니다.

## 1. 3.5" IPS LCD 제어


i2r-05 보드로 3.5" IPS LCD를 제어하는 방법을 설명합니다.

---

📌 1. 부품 목록

| 부품 | 사양 |
|------|------|
| MCU | i2r-06 (ESP32-S3 기반) |
| LCD | 3.5인치 IPS SPI LCD (320×480) |
| 디스플레이 IC | ILI9488 |
| 터치 IC | XPT2046 (저항막 방식) |
| PLC | i2r-02 (ESP32 기반, 4채널 입출력) |

---

📌 2. LCD 핀 연결 

상업용 PCB 설계 시 ESP32-S3의 **8~16번 핀(연속된 9개 핀)**을 활용하여 가장 효율적이고 안정적으로 설계하는 핀맵입니다.

| i2r-06 (ESP32-S3) | LCD 핀 번호 | LCD 핀 이름 | 역할 및 배선 가이드 (PCB 설계 시 주의점) |
|:------:|:-----------:|:-----------:|:------|
| **5V** | 1 | VDD | **반드시 5V** (3.3V 시 터치 오작동) |
| GND | 2 | GND | 공통 접지 |
| **GPIO 8** | 3 | CS | LCD Chip Select |
| **GPIO 9** | 4 | RST | LCD 리셋 |
| **GPIO 10** | 5 | DC | 데이터/커맨드 선택 |
| **GPIO 11** | 6 & 12 | SDI & TDI | **MOSI 공유**: PCB에서 LCD 6번과 12번을 묶어서 ESP 11번에 연결 |
| **GPIO 12** | 7 & 10 | SCK & TCK | **SCK 공유**: PCB에서 LCD 7번과 10번을 묶어서 ESP 12번에 연결 |
| **GPIO 13** | 8 | BL | 백라이트 제어 |
| ❌ **연결 금지** | **9** | **SDO** | **절대 연결 금지 (N.C)**: ILI9488 하드웨어 버그로 버스 충돌 유발 |
| **GPIO 14** | 11 | TCS | 터치 Chip Select |
| **GPIO 15** | 13 | TDO | **MISO**: 터치 데이터 출력 |
| **GPIO 16** | 14 | PEN (IRQ) | 터치 인터럽트 |

----
TFT_eSPI 라이브러리를 설치하고 \Arduino\libraries\TFT_eSPI\
이 폴더 안에 있는 기존 User_Setup.h를 프로젝트의 User_Setup.h로 덮어쓰기:
TFT_eSPI 라이브러리에 "내 LCD 드라이버와 연결 핀이 이것"이라고 알려주는 필수 설정 파일입니다.


<br>     
<details>
    <summary>💻 User_Setup.h </summary>

```c
// TFT_eSPI User_Setup - AliExpress 3.5" IPS ILI9488 (i2r-06 ESP32-S3)
// 핀 연결 가이드: lcd_github.md 참조

#define USER_SETUP_INFO "IPS-ILI9488 3.5 i2r-06-ESP32S3"

// ----- Section 1: Driver -----
#define ILI9488_DRIVER

// 3.5" 320x480 (portrait)
#define TFT_WIDTH  320
#define TFT_HEIGHT 480

// IPS 패널 색 반전
#define TFT_INVERSION_ON

// ----- Section 2: Pins (Commercial PCB Layout) -----
#define TFT_CS    8    // LCD CS (LCD 3번)
#define TFT_RST   9    // LCD Reset (LCD 4번)
#define TFT_DC    10   // LCD Data/Command (LCD 5번)
#define TFT_MOSI  11   // LCD SDI + 터치 TDI 공유 (LCD 6, 12번)
#define TFT_SCLK  12   // LCD SCK + 터치 TCK 공유 (LCD 7, 10번)
#define TFT_BL    13   // 백라이트 (LCD 8번)
#define TFT_MISO  15   // 터치 TDO (LCD 13번)
#define TFT_BACKLIGHT_ON HIGH

// 터치 (XPT2046)
#define TOUCH_CS  14   // 터치 CS (LCD 11번)
#define TOUCH_IRQ  16   // 터치 IRQ (LCD 14번)

// ----- Section 3: ESP32-S3 SPI -----
// ESP32-S3에서 Octal Flash/PSRAM 사용 시 SPI2(FSPI)가 시스템에 예약되므로,
// 충돌을 피하기 위해 반드시 SPI3(HSPI)를 사용하도록 강제 지정합니다.
#define USE_HSPI_PORT

// ----- Section 4: SPI speed -----
#define SPI_FREQUENCY       20000000
#define SPI_READ_FREQUENCY  16000000
#define SPI_TOUCH_FREQUENCY  2500000

// ----- Section 5: Fonts -----
#define LOAD_GLCD   // Font 1
#define LOAD_FONT2  // Font 2
#define LOAD_FONT4  // Font 4
#define LOAD_FONT6  // Font 6
#define LOAD_FONT7  // Font 7
#define LOAD_FONT8  // Font 8
#define LOAD_GFXFF  // FreeFonts
#define SMOOTH_FONT
```
</details>



<br>     
<details>
    <summary>💻 예제1: 2초마다 배경색을 빨강→초록→파랑으로 순환하며 화면 중앙에 "Hello world"를 흰색으로 표시합니다. </summary>

```c
// i2r-06 (ESP32-S3) + 3.5" IPS ILI9488 LCD "Hello world" 테스트
// 핀: SCK=15, MOSI=16, MISO=12, CS=10, DC=21, RST=9, BL=14
// 터치: TCS=13, TIRQ=11

#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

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

```
</details>



<br>     
<details>
    <summary>💻 에제2: 터치 버튼을 누를 때마다 버튼 색이 빨강(OFF)↔초록(ON)으로 토글되는 터치 UI 예제입니다. </summary>

```c
// i2r-06 (ESP32-S3) + 3.5" IPS LCD 상업용 핀맵 예제
// 핀: SCK=12, MOSI=11, MISO=15, CS=8, DC=10, RST=9, BL=13
// 터치: TCS=14, TIRQ=16

#include <TFT_eSPI.h>

TFT_eSPI tft = TFT_eSPI();

bool buttonState = false;
bool lastTouchState = false;

// 버튼 UI 영역 (화면 중앙, 480x320 기준)
const int btnX = 140;
const int btnY = 110;
const int btnW = 200;
const int btnH = 100;

void drawButton() {
  uint16_t btnColor = buttonState ? TFT_GREEN : TFT_RED;
  String btnText = buttonState ? "ON" : "OFF";
  
  // 버튼 배경 그리기
  tft.fillRoundRect(btnX, btnY, btnW, btnH, 15, btnColor);
  
  // 버튼 텍스트 그리기
  tft.setTextColor(TFT_WHITE);
  tft.drawCentreString(btnText, btnX + btnW / 2, btnY + btnH / 2 - 12, 4);
}

bool getTouchCoords(int16_t &x, int16_t &y) {
  uint16_t rx = 0, ry = 0;
  
  // TIRQ 핀이 LOW이면 터치된 상태
  if (digitalRead(TOUCH_IRQ) == LOW) {
    if (tft.getTouchRaw(&rx, &ry)) {
      // lcd_github.md 캘리브레이션 실측값 기반 좌표 매핑
      // rx: Y축 raw 값, ry: X축 raw 값
      x = map(ry, 204, 3781, 0, 480);
      y = map(rx, 3808, 311, 0, 320);
      
      // 화면 밖으로 나가는 값 잘라내기
      x = constrain(x, 0, 479);
      y = constrain(y, 0, 319);
      return true;
    }
  }
  return false;
}

void setup() {
  Serial.begin(115200);

  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, TFT_BACKLIGHT_ON);
  pinMode(TOUCH_IRQ, INPUT_PULLUP); // 터치 인터럽트 핀 풀업

  tft.init();
  tft.setRotation(1); // 가로 모드 (480x320)
  tft.fillScreen(TFT_BLACK);

  // 상단 제목 출력
  tft.setTextColor(TFT_WHITE);
  tft.drawCentreString("Touch Button Test", 240, 40, 4);

  // 첫 버튼 그리기
  drawButton();
}

void loop() {
  int16_t x, y;
  bool isTouched = getTouchCoords(x, y);

  // 터치가 시작된 순간(Edge)만 감지
  if (isTouched && !lastTouchState) {
    Serial.printf("Touch Detected at (X: %d, Y: %d)\n", x, y);
    
    // 터치된 좌표가 버튼 영역 안인지 확인
    if (x >= btnX && x <= btnX + btnW && y >= btnY && y <= btnY + btnH) {
      buttonState = !buttonState; // 상태 반전 (ON/OFF)
      drawButton();               // 버튼 화면 갱신
      Serial.println(buttonState ? "Button Toggled: ON" : "Button Toggled: OFF");
    }
  }
  
  lastTouchState = isTouched;
  delay(20); // 터치 디바운싱
}

```
</details>

---

## 2. 다른 핀맵 (예전 7장, 터치 핀이 다름)


📌 2. LCD 핀 연결 

상업용 PCB 설계 시 ESP32-S3의 **8~16번 핀(연속된 9개 핀)**을 활용하여 가장 효율적이고 안정적으로 설계하는 핀맵입니다.

| i2r-06 (ESP32-S3) | LCD 핀 번호 | LCD 핀 이름 | 역할 및 배선 가이드 (PCB 설계 시 주의점) |
|:------:|:-----------:|:-----------:|:------|
| **5V** | 1 | VDD | **반드시 5V** (3.3V 시 터치 오작동) |
| GND | 2 | GND | 공통 접지 |
| **GPIO 8** | 3 | CS | LCD Chip Select |
| **GPIO 9** | 4 | RST | LCD 리셋 |
| **GPIO 10** | 5 | DC | 데이터/커맨드 선택 |
| **GPIO 11** | 6 & 12 | SDI & TDI | **MOSI 공유**: PCB에서 LCD 6번과 12번을 묶어서 ESP 11번에 연결 |
| **GPIO 12** | 7 & 10 | SCK & TCK | **SCK 공유**: PCB에서 LCD 7번과 10번을 묶어서 ESP 12번에 연결 |
| **GPIO 13** | 8 | BL | 백라이트 제어 |
| ❌ **연결 금지** | **9** | **SDO** | **절대 연결 금지 (N.C)**: ILI9488 하드웨어 버그로 버스 충돌 유발 |
| **GPIO 7** | 11 | TCS | 터치 Chip Select |
| **GPIO 6** | 13 | TDO | **MISO**: 터치 데이터 출력 |
| **GPIO 5** | 14 | PEN (IRQ) | 터치 인터럽트 |

----
TFT_eSPI 라이브러리를 설치하고 \Arduino\libraries\TFT_eSPI\
이 폴더 안에 있는 기존 User_Setup.h를 프로젝트의 User_Setup.h로 덮어쓰기:
TFT_eSPI 라이브러리에 "내 LCD 드라이버와 연결 핀이 이것"이라고 알려주는 필수 설정 파일입니다.

---

[← i2r-05 보드 안내로 돌아가기](../../README.md)
