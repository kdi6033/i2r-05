# i2r-06 온도 습도 센서 보드 (SHT30)

[← i2r-05 보드 안내로 돌아가기](../../README.md)

> 펌웨어 사양서: [docs/i2r-06.md](../../docs/i2r-06.md)


🎯 개요
SHT30은 Sensirion의 **SHT3X 시리즈 디지털 온습도 센서**로,  
**I²C 통신**을 사용하여 온도와 습도를 정밀하게 측정할 수 있습니다.  
ESP32, 아두이노 기반 **IoT PLC 및 환경 모니터링 시스템**에 적합합니다.

🤖 Claude Code 사용 Physical AI i2r-06 자동 프로그램
```
https://github.com/kdi6033/i2r-05/blob/main/CLAUDE.md
읽고 [원하는 동작을 한국어로 설명]
```

---

🎯 주요 사양

- 전원 전압: **2.4V ~ 5.5V**
- 통신 방식: **I²C** (Address 0x44)
- 온도 정확도: **±0.3°C**
- 습도 정확도: **±3.0%RH**
- 온도 측정 범위: **-40°C ~ 125°C**
- 습도 측정 범위: **0 ~ 100%RH**
- 해상도: **0.1°C / 0.1%RH**

---

🎯 배선 색상

| 선 색상 | 기능 | i2r-05 핀번호 |
|--------|------|------|
| **갈색** | VCC (전원) | 5V |
| **블랙** | GND (접지) | GND |
| **노랑** | SCL (I²C 클럭) | 17 |
| **파랑** | SDA (I²C 데이터) | 18 |

---

🎯 활용 예

- ESP32 기반 IoT PLC 온습도 측정  
- MQTT 클라우드 환경 모니터링  
- 스마트팜 / 공장 환경 센싱

-----

<img src="https://github.com/kdi6033/i2r-05/blob/main/images/i2r-06-circut.png?raw=true" height="240">

<br>     
<details>
    <summary>💻 아두이노 온도 습도 측정 프로그램</summary>

```c
#include <Wire.h>

// SHT30 I2C 주소 (기본값: 0x44, 설정에 따라 0x45일 수 있음)
#define SHT30_ADDRESS 0x44

// i2r-05 핀 설정
#define SDA_PIN 18
#define SCL_PIN 17

void setup() {
  Serial.begin(115200);
  while (!Serial); // 시리얼 모니터 연결 대기

  // I2C 초기화 (SDA, SCL)
  Wire.begin(SDA_PIN, SCL_PIN);
  
  Serial.println("SHT30 온습도 센서 테스트 시작...");
}

void loop() {
  // 측정 명령 전송 (High repeatability, Clock stretching disabled: 0x2C06)
  Wire.beginTransmission(SHT30_ADDRESS);
  Wire.write(0x2C);
  Wire.write(0x06);
  byte error = Wire.endTransmission();

  if (error != 0) {
    Serial.println("SHT30 센서를 찾을 수 없습니다. 연결을 확인하세요.");
    delay(2000);
    return;
  }

  // 측정 시간 대기 (0x2C06 모드는 변환 시간이 필요함)
  delay(50); 

  // 데이터 요청 (6바이트: 온도 MSB, LSB, CRC, 습도 MSB, LSB, CRC)
  Wire.requestFrom(SHT30_ADDRESS, 6);

  if (Wire.available() == 6) {
    // 온도 데이터 읽기
    uint16_t tempRaw = (Wire.read() << 8) | Wire.read();
    uint8_t tempCrc = Wire.read(); // CRC 무시

    // 습도 데이터 읽기
    uint16_t humiRaw = (Wire.read() << 8) | Wire.read();
    uint8_t humiCrc = Wire.read(); // CRC 무시

    // 온도 계산 공식: -45 + 175 * (S_T / 2^16 - 1)
    float temperature = -45 + (175 * ((float)tempRaw / 65535.0));

    // 습도 계산 공식: 100 * (S_RH / 2^16 - 1)
    float humidity = 100 * ((float)humiRaw / 65535.0);

    // 결과 출력
    Serial.print("온도: ");
    Serial.print(temperature, 1);
    Serial.print(" °C \t");
    Serial.print("습도: ");
    Serial.print(humidity, 1);
    Serial.println(" %RH");
  } else {
    Serial.println("데이터 수신 실패");
  }

  delay(2000); // 2초마다 측정
}

```
</details>

🎯 온도 습도를 Oled에 표시하는 프로그램


<br>     
<details>
    <summary>💻 아두이노 온도 습도 Oled에 모니터링 프로그램</summary>

```c
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// 1. SHT30 설정
#define SHT30_ADDRESS 0x44

// 2. LCD 설정 (1.3인치 SH1106 I2C OLED, SCL=17, SDA=18)
// U8g2 하드웨어 I2C 생성자 (회전, 리셋, SCL, SDA)
U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE, 17, 18);

// 3. 아이콘 비트맵 데이터
// Bluetooth 아이콘 (9x13)
const unsigned char bt_icon[] U8X8_PROGMEM = {
  0x08, 0x00, 0x18, 0x00, 0x28, 0x00, 0x48, 0x00,
  0x88, 0x00, 0x50, 0x00, 0x20, 0x00, 0x50, 0x00,
  0x88, 0x00, 0x48, 0x00, 0x28, 0x00, 0x18, 0x00, 0x08, 0x00
};

// Rounder Wifi Icon (16x13)
const unsigned char wifi_rounder[] U8X8_PROGMEM = {
  0x00, 0x00, 
  0xF0, 0x0F, // ....########....
  0x0C, 0x30, // ..##........##..
  0x02, 0x40, // .#............#.
  0x00, 0x00, // ................
  0xE0, 0x07, // .....######.....
  0x18, 0x18, // ...##......##...
  0x00, 0x00, // ................
  0xC0, 0x03, // ......####......
  0x20, 0x04, // .....#....#.....
  0x00, 0x00, // ................
  0x80, 0x01, // .......##.......
  0x80, 0x01, // .......##.......
};

// 전역 변수
float temperature = 0.0;
float humidity = 0.0;
unsigned long lastMeasureTime = 0;
const long interval = 2000; // 2초 간격 측정

void setup(void) {
  Serial.begin(115200);
  
  // U8g2 초기화 (내부적으로 Wire.begin(18, 17)을 처리함)
  u8g2.begin();
  u8g2.enableUTF8Print(); 
  
  Serial.println("System Initialized");
}

void loop(void) {
  unsigned long currentMillis = millis();

  // 2초마다 센서 데이터 갱신
  if (currentMillis - lastMeasureTime >= interval) {
    lastMeasureTime = currentMillis;
    readSHT30();
  }

  u8g2.clearBuffer();

  // 1. 텍스트 출력 (한글)
  // '온' 글자가 korean1에 누락될 수 있으므로 korean2 사용
  u8g2.setFont(u8g2_font_unifont_t_korean2); 
  
  // 온도 표시 (화면 잘림 방지 여백 추가)
  u8g2.setCursor(5, 20);
  u8g2.print("온도 : ");
  u8g2.print(temperature, 1);
  u8g2.print(" °C");

  // 습도 표시
  u8g2.setCursor(5, 40);
  u8g2.print("습도 : ");
  u8g2.print(humidity, 1);
  u8g2.print(" %");

  // 2. 하단 아이콘 (WiFi, BT) - 하단 배치 (Y ~ 64)
  // 화면 높이 64, 아이콘 높이 13 -> y = 64-13 = 51 (여유있게 50)
  
  // WiFi 아이콘 (우측 하단 끝 쯤)
  // X = 128 - 16(width) - 10(margin) = 102
  u8g2.drawXBM(102, 50, 16, 13, wifi_rounder);
  
  // Bluetooth 아이콘 (Wifi 옆)
  // X = 102 - 9(width) - 10(margin) = 83
  u8g2.drawXBM(83, 51, 9, 13, bt_icon); 

  // 하단 상태 텍스트 (옵션)
  u8g2.setFont(u8g2_font_t0_11_tf); // 작은 영문 폰트
  u8g2.setCursor(0, 60);
  u8g2.print("Monitor");

  u8g2.sendBuffer();
}

void readSHT30() {
  // 측정 명령 전송
  Wire.beginTransmission(SHT30_ADDRESS);
  Wire.write(0x2C);
  Wire.write(0x06);
  if (Wire.endTransmission() != 0) {
    Serial.println("SHT30 Error");
    return;
  }

  // 데이터 시트상 측정 대기 시간 필요
  delay(50); 

  Wire.requestFrom(SHT30_ADDRESS, 6);

  if (Wire.available() == 6) {
    uint16_t tempRaw = (Wire.read() << 8) | Wire.read();
    Wire.read(); // CRC
    uint16_t humiRaw = (Wire.read() << 8) | Wire.read();
    Wire.read(); // CRC

    temperature = -45 + (175 * ((float)tempRaw / 65535.0));
    humidity = 100 * ((float)humiRaw / 65535.0);
    
    Serial.print("T: "); Serial.print(temperature);
    Serial.print(" H: "); Serial.println(humidity);
  }
}

```
</details>

---

[← i2r-05 보드 안내로 돌아가기](../../README.md)
