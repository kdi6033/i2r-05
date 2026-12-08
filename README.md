<div align="center">
  <img src="https://capsule-render.vercel.app/api?type=waving&color=auto&height=220&section=header&text=Arduino%20Board%20i2r-05&fontSize=50&animation=fadeIn&fontAlignY=38&desc=IoT%20%C2%B7%20%ED%94%BC%EC%A7%80%EC%BB%AC%20AI%20%C2%B7%20%EC%98%A8%EB%94%94%EB%B0%94%EC%9D%B4%EC%8A%A4%20AI%20%EA%B8%B0%EB%B0%98%EC%9D%98%20%EC%8A%A4%EB%A7%88%ED%8A%B8%20%EA%B3%B5%EC%9E%A5%20%EC%9E%90%EB%8F%99%ED%99%94%20%EC%86%94%EB%A3%A8%EC%85%98&descAlignY=55&descAlign=50" />
</div>

<div align="center">
  <a href="https://i2r.link">🌐 공식 홈페이지</a> &nbsp;&nbsp; | &nbsp;&nbsp;
  <a href="https://i2r.link/products">🛒 i2r 제품구매</a> &nbsp;&nbsp; | &nbsp;&nbsp;
  <a href="https://www.youtube.com/@i2r-link">▶️ YouTube</a>
</div>

---
## ✅ 1. i2r-05 AI IoT 아두이노 보드 (KC 전파인증)

🎯 개요   

i2r-05 보드를 활용하여 기본적인 하드웨어 이해부터 실습을 진행하고, Physical AI On-Device AI(온디바이스 AI) 구현합니다. 그리고 스마트팜을 하시는 분들을 위해서 각종 센서와 액튜에이터를 자동으로 연결하여 스마트폰과 PC에서 모니터링/제어 할 수 있게 합니다.

🎯 교육 목표    

- i2r-05 보드를 활용하여 하드웨어 및 펌웨어 개발의 기초를 익힘
- Wi-Fi 및 MQTT 기반의 IoT 통신을 실습하여 네트워크 프로그래밍 이해
- 머신러닝 및 On-Device AI 개념을 학습하고 실제 보드에서 실행 가능하도록 구현
- ESP32-S3의 강력한 연산 성능을 활용하여 실시간 데이터 분석 및 처리

## ✅ 2. 🤖 AI로 코드 자동 생성

<div align="center">
  <img src="https://raw.githubusercontent.com/kdi6033/i2r/main/images/claude-code-flow.svg" alt="Claude Code로 i2r 기기 AI 자동 코딩하기: 1. 처음 시작할 때 'https://github.com/kdi6033/i2r 읽고 i2r 개발을 도와줘' → 2. 새 기능이 나왔을 때 '저장소를 최신으로 업데이트해 줘' → 그다음부터는 말(음성·글)만 하면 AI가 코드 작성·컴파일·업로드까지 자동 실행" width="780" />
</div>

VS Code에 Claude Code 확장을 설치하고, 빈 폴더를 연 뒤 Claude에게 아래처럼 말합니다.

**1. 처음 시작할 때**
```
https://github.com/kdi6033/i2r 읽고 i2r 개발을 도와줘
```

**2. 새 기능이 나왔을 때** (처음 열었던 폴더에서)
```
저장소를 최신으로 업데이트해 줘
```

그다음부터는 원하는 동작을 한 문장으로 말하면 Claude가 코드 작성, 컴파일, 업로드까지 직접 합니다.

## ✅ 3. i2r-05 보드 사양

📌 ESP32-S3-WROOM-1-N16R8 설명
ESP32-S3-WROOM-1-N16R8은 Espressif Systems에서 개발한 고성능 Wi-Fi 및 Bluetooth LE 모듈입니다. 이 모듈은 ESP32-S3 SoC를 기반으로 하며, **16MB의 플래시 메모리(N16)와 8MB의 PSRAM(R8)**을 탑재하고 있습니다.

ESP32 S3 16M Flash, AI IoT 개발용 보드

<img src="https://github.com/user-attachments/assets/4ba415d9-08e6-4b2c-9396-1d3f35ffdfe2?raw=true" height="300">    

<img src="https://github.com/user-attachments/assets/ed673ea3-f054-4370-ae92-979a29e72c4d?raw=true" height="300">    

<img width="600" alt="i2r Shield V1" src="https://github.com/kdi6033/i2r-05/raw/main/images/esp32-s3.png?raw=true" />      

📌 i2r-05 보드 핀맵

| 기능        | GPIO |  설명         |
| --------- | ---- | ---------- |
| TX\_USB   | IO43 | USB TX     |
| RX\_USB   | IO44 | USB RX     |
| SCL (I2C) | IO17 | I2C 클럭     |
| SDA (I2C) | IO18 | I2C 데이터    |
| USB\_DN   | IO19 | USB D-     |
| USB\_DP   | IO20 |  USB D+     |
| FR\_SW    | IO45 | 기능 스위치     |
| LED\_RGB  | IO48 | 내장 RGB LED |


✅ 1. 주요 특징    

🟢 (1) CPU 및 성능    
- 듀얼코어 Xtensa® LX7 32비트 프로세서
- 최대 240MHz 클럭 속도
- AI 및 DSP 기능 향상 (벡터 연산 가속 지원)
  
🟢 (2) 메모리    
- 16MB 플래시 메모리 (N16)
- 8MB PSRAM (R8) → AI, 이미지 처리, 데이터 버퍼링에 유용
  
🟢 (3)무선 기능     
- Wi-Fi 802.11 b/g/n (2.4GHz)
- Bluetooth 5.0 LE (Low Energy)
- WPA3 보안 지원
  
🟢 (4) USB 기능    
- Full-Speed USB OTG (USB 1.1)
- USB CDC/JTAG 디버깅 지원
- USB-Serial 통신 가능 (UART 필요 없음)
  
🟢 (5) GPIO 및 확장성    
- 최대 45개의 GPIO 핀 제공
- SPI, I2C, UART, PWM, ADC, DAC 지원
- JTAG 디버깅 지원
  
🟢 (6) 저전력 설계    
- Deep Sleep 모드에서 μA 단위의 전력 소모
- ULP (Ultra-Low Power) 코프로세서 내장
  
🟢 (7) AI 및 머신러닝    
- Vector Extension (AI 가속기) 포함
- TensorFlow Lite, ESP-DSP 최적화 지원


✅ 2. ESP32-S3-WROOM-1-N16R8의 장점    
- 대용량 PSRAM (8MB) 탑재 : 이미지 처리, AI 모델, 오디오 스트리밍 등에 적합
- Wi-Fi + Bluetooth 동시 지원 : BLE를 활용한 IoT 기기 및 스마트 디바이스 개발 가능
- USB OTG 지원 : 직접 USB 장치와 통신 가능 (키보드, 마우스, 스토리지 연결)
- 보안 기능 강화 : Secure Boot, Flash Encryption, AES-XTS 암호화 지원
- ESP-IDF 및 Arduino 지원 : ESP-IDF, Arduino, MicroPython 등 다양한 개발 환경 제공

✅ 3. ESP32-S3-WROOM-1-N16R8의 활용 사례    
- AI 및 머신러닝
- 온디바이스 AI (On-Device AI)
- 얼굴 인식, 음성 인식, AIoT (AI + IoT)
- IoT 및 스마트 디바이스
- Wi-Fi 기반 스마트 홈 시스템
- BLE 센서 네트워크
- 임베디드 시스템 개발
- USB 기반 주변기기 개발
- 드론, 로봇 제어 시스템
- 실시간 데이터 처리
- MQTT 및 WebSocket을 활용한 실시간 데이터 전송
- 센서 데이터를 클라우드로 전송하여 모니터링

✅ 4. ESP32-S3-WROOM-1-N16R8 개발 환경    
- ESP-IDF (Espressif 공식 SDK)
- Arduino IDE
- Visual Code
- PlatformIO
- MicroPython
- FreeRTOS 기반 멀티태스킹 지원

arduino IDE를 사용하여 컴파일 하려면 tool 에서 보드설정은 아래와 같습니다.    

<img width="250" src="https://github.com/user-attachments/assets/786d4d17-e62d-4c16-bae7-ef9bf459cffe" />    


<br>     
custom 으로 설정하면 partition.csv 를 참조합니다. 다음은 chatgpt 또는 gemini 에게 부탁해 작성한 파일입니다. 참조하세요
<details>
    <summary>💻 partitions.csv 16M Flash 설계</summary>

```c
# Name,   Type, SubType, Offset,   Size,       Flags
nvs,      data, nvs,     0x9000,   0x5000,
otadata,  data, ota,     0xe000,   0x2000,
app0,     app,  ota_0,   0x10000,  0x600000,
app1,     app,  ota_1,   0x610000, 0x600000,
coredump, data, coredump,0xC10000, 0x10000,
spiffs,   data, spiffs,  0xC20000, 0x3D0000,
```
</details>

-----

📌 보드의 RGB Led 제어 (48번핀)
보드에는 RGB Led가 48번으로 장착되었습니다. 다음은 색상을 제어하는 프로그램 입니다.    

🔗 [▶️ 유튜브 보기 - ** ChatGPT AI IoT 아두이노 보드  RGB Led 제어 (48번핀)**](https://youtu.be/dB-iA1lIVrQ)

 [▶️ 유튜브 보기 - **Antigravity AI IoT 아두이노 보드  RGB Led 제어 (48번핀)**](https://youtu.be/Z3YIdUVMx4M)

> 보드에는 RGB Led가 48번으로 장착되었습니다.  이 Led의 색상을 제어하는 프로그램 입니다.
> 무지게, 점멸,흐름 효과 프로그램

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100">  💻 48번 RGB Led 제어    
```
esp32 s3 를 사용하고 48번핀에 RGB Led  가 연결되 있습니다. 이 한선으로 칼라를 제어 합니다. 빨강 파랑 녹색 불들어오게 프로그램 해줘
```

<br>     
<details>
    <summary>💻 아두이노 프로그램</summary>

```c
#include <Adafruit_NeoPixel.h>

#define LED_PIN 48      // RGB LED가 연결된 핀 번호
#define NUM_PIXELS 1    // 제어할 LED 개수

Adafruit_NeoPixel strip(NUM_PIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

void setup() {
  strip.begin();         // LED 제어를 위한 초기화
  strip.show();          // LED를 초기화 상태로 설정
}

void loop() {
  setColor(255, 0, 0);   // 빨강색
  delay(1000);           // 1초 대기
  setColor(0, 255, 0);   // 녹색
  delay(1000);           // 1초 대기
  setColor(0, 0, 255);   // 파랑색
  delay(1000);           // 1초 대기
}

// RGB 색상 설정 함수
void setColor(uint8_t red, uint8_t green, uint8_t blue) {
  strip.setPixelColor(0, strip.Color(red, green, blue)); // 첫 번째 LED의 색상 설정
  strip.show();                                         // 설정한 색상을 출력
}
```
</details>


Adafruit_NeoPixel 는 내부에 인터럽트를 사용하여 I2c와 충돌이 일어 나서 제어용 프로그램과 함깨 구성하면 에러가 자주 발생하여 FastLED.h 를 사용해서 Led를 제어 합니다.   
이는 I2C와 충돌이 일어 날 수 있으나 앞에 프로그램 보다는 효율적 입니다.    
다음은 무지개 효과, 점멸, 밝기를 조절하는 프로그램 입니다.    

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100"> 💻 무지게, 점멸,흐름 효과 프로그램    
```
esp32 s3 를 사용하고 48번핀에 RGB Led  가 연결되 있습니다. FastLED.h를 이용해서 무지게, 점멸,흐름 효과 프로그램 해줘
```

<br>     
<details>
    <summary>💻 아두이노 프로그램</summary>

```c
#include <FastLED.h>

#define NUM_LEDS 1         // LED 개수 (1개)
#define DATA_PIN 48        // 데이터 핀 (GPIO 48 고정)
#define LED_TYPE WS2812B   // LED 종류
#define COLOR_ORDER GRB    // 색 순서

CRGB leds[NUM_LEDS];
uint8_t gHue = 0;          // 색상 변화용 변수

void setup() {
  FastLED.addLeds<LED_TYPE, DATA_PIN, COLOR_ORDER>(leds, NUM_LEDS);
  FastLED.clear();
  FastLED.show();
}

void loop() {
  rainbowEffect();   // 🌈 무지개 효과
  blinkEffect();     // ✨ 점멸 효과
  flowingEffect();   // 💨 흐름 효과 (1개 LED용으로 동작)
}

// 🌈 무지개 효과 (1개 LED 색상 부드럽게 변화)
void rainbowEffect() {
  for (int i = 0; i < 100; i++) {
    leds[0] = CHSV(gHue++, 255, 255); // 색상 변화
    FastLED.show();
    delay(50);
  }
}

// ✨ 점멸 효과 (흰색으로 깜빡임)
void blinkEffect() {
  for (int i = 0; i < 5; i++) {
    leds[0] = CRGB::White;
    //leds[0] = CRGB(255, 255, 255);
    FastLED.show();
    delay(300);

    leds[0] = CRGB::Black;
    //leds[0] = CRGB(0, 0, 0);
    FastLED.show();
    delay(300);
  }
}

// 💨 흐름 효과 (1개 LED만 사용하여 밝기 변화 느낌)
void flowingEffect() {
  // 밝기가 점점 밝아졌다가 어두워지는 흐름 효과
  for (int b = 0; b <= 255; b += 5) {
    leds[0] = CHSV(gHue, 255, b);
    FastLED.show();
    delay(20);
  }
  for (int b = 255; b >= 0; b -= 5) {
    leds[0] = CHSV(gHue, 255, b);
    FastLED.show();
    delay(20);
  }
}
```
</details>

-----------

## ✅ 4. i2r 실드 (i2r-05에 끼워 쓰는 확장 보드)

i2r-05 보드 위에 끼워 기능을 더하는 보드입니다. 이름을 누르면 자세한 설명, 핀, 예제로 갑니다.

| 사진 | 이름 | 소개 | 주요 용도 |
|:---:|---|---|---|
| <img src="https://github.com/kdi6033/i2r-05/raw/main/images/i2r-shield-01-3.png?raw=true" width="160"> | [**i2r-shield-01**](shields/i2r-shield-01/README.md) | LED, 스위치, 가변저항, 부저, 조도, DHT11, LM35, RGB LED, 적외선 수신이 한 보드에. 납땜, 배선 없이 실험 | 아두이노 입문 실습 |
| <img src="https://github.com/kdi6033/i2r-05/raw/main/images/i2r-shield-03-main-1000.jpg?raw=true" width="160"> | [**i2r-shield-03**](shields/i2r-shield-03/README.md) | 마이크(INMP441), 스피커 앰프(MAX98357A), 서보 커넥터. Google Gemini로 듣고 말하기 | AI 음성 챗봇, Physical AI |
| <img src="https://github.com/kdi6033/i2r-05/raw/main/images/i2r-shield-04.jpg?raw=true" width="160"> | [**i2r-shield-04**](shields/i2r-shield-04/README.md) | RS485, RS232 통신과 3.5" IPS 터치 LCD(ILI9488) | 산업용 HMI, PLC 화면 |

- AI 챗봇 예제 모음과 Claude 작업 안내: [docs/chatbot.md](docs/chatbot.md)

## 📌 Gemini API 키 발급 방법

AI 챗봇(i2r-shield-03)과 Otto 로봇 대화에 쓰는 Gemini API 키를 받는 방법입니다.

**🟢 1단계: Google AI Studio 접속**

```
https://aistudio.google.com
```

- Google 계정으로 로그인

**🟢 2단계: API 키 발급**

```
왼쪽 사이드바 하단 → "Get API key" 클릭
        ↓
"새 API 키 만들기" 클릭
        ↓
키 이름: i2r-chatbot (원하는 이름)
프로젝트: 새 프로젝트 만들기
        ↓
"키 만들기" 클릭
        ↓
AIzaSy... 로 시작하는 키 복사!
```

> ⚠️ **API 키는 절대 다른 사람과 공유하지 마세요!**

👉 무료 사용 한도, Google Cloud 설정, 사용량 초과 때 할 일 같은 자세한 내용은 [i2r-shield-03 안내의 "Gemini API 키 발급 방법"](shields/i2r-shield-03/README.md#-gemini-api-키-발급-방법)을 보세요.

---

## ✅ 5. i2r-06 온도 습도 센서 보드

SHT30 온습도 센서와 OLED가 달린 ESP32-S3 보드입니다 (실드가 아닌 별도 보드). I²C로 온도와 습도를 정밀하게 잽니다.

👉 **[boards/i2r-06](boards/i2r-06/README.md)** (회로, 예제) / 펌웨어 사양서 [docs/i2r-06.md](docs/i2r-06.md)

---

## ✅ 6. Otto I2R Robot

i2r-05 보드를 사용하는 Otto I2R 로봇(서보 4개로 걷고 굴러가는 로봇)의 제작 가이드, 보정 방법, 동작 예제, 통신 규격은 별도 저장소로 옮겼습니다.

<img src="https://github.com/kdi6033/i2r-05/blob/main/images/otto01.png?raw=true" height="300">

👉 **[github.com/kdi6033/otto](https://github.com/kdi6033/otto)**

| 내용 | 위치 |
|---|---|
| 제작 가이드 (보정, 걷기, 굴리기, 춤, OLED, LED, 센서) | [docs/guide.md](https://github.com/kdi6033/otto/blob/main/docs/guide.md) |
| 통신 프로토콜 (MQTT, BLE) | [docs/protocol.md](https://github.com/kdi6033/otto/blob/main/docs/protocol.md) |

---

## ✅ 7. ESP32 S3 AI IoT  아두이노보드 크라우드 연결 및 개요
ESP32는 Bluetooth Classic과 Bluetooth Low Energy(BLE)를 모두 지원하는 강력한 무선 모듈입니다.
BLE는 저전력으로 데이터를 전송할 수 있어, IoT(사물인터넷) 기기에서 널리 사용됩니다.
블루투스는 스마트폰의 블루투스와 연결하여 와이파이 정보를 보드로 전송하여 통신 접속을 하게 합니다. 

🔗 [📺 영상 보기 - **AI IoT 아두이노 보드 와이파이, 크라우드 연결**](https://youtu.be/R9wEoO4aQpU)

> 🧠 이 영상에서는 **i2r-05 AI IoT 보드**를 Wi-Fi 및 클라우드에 연결하는 방법을 자세히 설명합니다.
> - 📡 와이파이 설정 방법
> - ☁️ 크라우드 연동 방법
> - 📱 웹앱 접속 및 제어 방법

| 상태           | LED 색상 | 설명                       |
| ------------ | ------ | ------------------------ |
| 🔴 연결되지 않음   | 빨간색    | Wi-Fi 또는 MQTT 서버에 연결 안 됨 |
| 🟢 연결 성공     | 초록색    | 와이파이, mqtt 서버에 연결됨        |
| 🔵 블루투스 연결 중 | 파란색    | 블루투스 통신 중, 와이파이 정보 입력과 제어용으로 사용 |
| 🟡 펌웨어 다운로드 중   | 노란색    | 보드의새로운 펌웨어 다운로드 중  |



🔗 [▶️ 유튜브 보기 - **AI IoT 아두이노 보드 웹앱 사용법**](https://youtu.be/R9wEoO4aQpU)

> 크라우드에 접속하여 스위치, 온도, 습도, 아나로그 센서, 조도센서 등을 원격으로 모니터링 제어 하는 방법을 소개한다.

<br>     
<details>
    <summary>💻 아두이노 프로그램</summary>

```c
  ✅ 프로그램
```
</details>

--------------------

✅ 과목 문단명
▶️[유튜브] 유튜브
📌🔰 개요 및 준비
🎯 학습 목표 및 기대 효과
📋 요약 / 정리 / 확장 학습
⚙️ 개발 환경 및 준비물
🚀 실행, 런칭
🟢	시작 신호 (녹색: 실행 의미)
📦  필요 라이브러리 설치 방법 
💻 소프트웨어 
🔍	결과 확인, 테스트
🔗 링크
🌐 확장 기능 (통신)
📚 참고 자료 및 링크
💡	팁 / 확장 아이디어
🧠 학생 과제 또는 연습 문제
🤖	로봇 프로젝트 / 자율 동작 시스템


