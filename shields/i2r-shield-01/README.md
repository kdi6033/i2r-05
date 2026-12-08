# i2r-shield-01 (아두이노 학습용 실드)

[← i2r-05 보드 안내로 돌아가기](../../README.md)


<img width="600" alt="i2r Shield V1" src="https://github.com/kdi6033/i2r-05/raw/main/images/i2r-shield-01-3.png?raw=true" />    

 Arduino 기반의 다목적 학습 보드로, 추가적인 납땜이나 복잡한 배선 없이 다양한 실험을 수행할 수 있습니다. 보드에 내장된 다양한 모듈을 활용하여, 코드를 다운로드하는 것만으로 실험을 완료할 수 있도록 설계되었습니다.
 
| i2r-05 | name | 설명 |
|--------|-------|-------|
| 47 | LED1 D13 파랑 | 여러 개의 LED가 포함되어 있어 디지털 출력 실험 가능 |
| 38 | LED2 D12 빨강 | 여러 개의 LED가 포함되어 있어 디지털 출력 실험 가능 |
| 8 | SW1 D2 | 입력 실험을 위한 버튼 제공 |
| 9 | SW2 D3 | 입력 실험을 위한 버튼 제공 |
| 1 | Rotation A0 | 가변 저항을 이용한 아날로그 입력 실험 가능 |
| 11 | Buzzer D5 | 소리를 내는 장치로, 알람 및 음향 실험 가능 |
| 2 | Light A1 | 조도 센서를 이용한 빛 감지 실험 가능 |
| 10 | DHT11 D4 | 	온도 측정 실험 가능 |
| 4  | LM35 A2 | 	온도 측정 실험 가능 |
| 15 | RGB LED red D9 | 빨간색 Led 입력 핀 |
| 21 | RGB LED green D10 | 녹색 Led 입력 핀 |
| 16 | RGB LED blue D11 | 파란색 Led 입력 핀 |
| 12 | IR Receiver D6 | 	적외선 리모컨을 이용한 제어 가능 |
| 14 | D8           | 디지털핀 |
| 13 | D7           | 디지털핀 |
| 5 | A3           | 아나로그핀 |


------------------------------------------------------

## 📌 1. Led 제어 (47, 38 번핀)
ESP32-S3 보드의 47번 핀과 38번 핀에 연결된 LED를 1초 간격으로 교차로 점등하는 Arduino 프로그램입니다.    

🔗 [▶️ 유튜브 보기 - **AI IoT 아두이노 보드 와이파이 연결과 LED**](https://youtu.be/pZmccYi0Sho)

🔗 [▶️ 유튜브 보기 - **Antigravity 와 LED**](https://youtu.be/2vXIVVjECGM)

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100"> 💻  47, 38번 Led 제어    
```
esp32 s3 보드 47, 38번 핀에 led가 연결되어 있습니다. 1초 간격으로 교차로 점등하게 프록램 해줘요
```


<br>     
<details>
    <summary>💻 아두이노 프로그램</summary>

```c
#define LED1_PIN 47 // 첫 번째 LED 핀 번호
#define LED2_PIN 38 // 두 번째 LED 핀 번호

void setup() {
  pinMode(LED1_PIN, OUTPUT); // LED1 핀을 출력 모드로 설정
  pinMode(LED2_PIN, OUTPUT); // LED2 핀을 출력 모드로 설정

  digitalWrite(LED1_PIN, LOW); // LED1 초기 상태 꺼짐
  digitalWrite(LED2_PIN, LOW); // LED2 초기 상태 꺼짐
}

void loop() {
  digitalWrite(LED1_PIN, HIGH); // LED1 켜기
  digitalWrite(LED2_PIN, LOW);  // LED2 끄기
  delay(1000);                 // 1초 대기

  digitalWrite(LED1_PIN, LOW); // LED1 끄기
  digitalWrite(LED2_PIN, HIGH); // LED2 켜기
  delay(1000);                 // 1초 대기
}
```
</details>

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100"> 💻 와이파이 연결과 Led    
```
와이파이 연결프로그램 만들어줘 ssid:i2r pw:00000000
처음에 빨간색 led, 연결되면 파란색 led 불들어오게 프로그램 해줘
led는 low 일 때 on 됩니다.
```

<br>     
<details>
    <summary>💻 아두이노 프로그램 </summary>

```c
#include <WiFi.h>

// Wi-Fi 설정
const char* ssid = "i2r";
const char* password = "00000000";

// LED 핀 설정 (LOW일 때 ON)
const int RED_LED_PIN = 47;
const int BLUE_LED_PIN = 38;

void setup() {
  Serial.begin(115200);

  // LED 핀을 출력으로 설정
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BLUE_LED_PIN, OUTPUT);

  // 초기 상태: 빨간 LED ON, 파란 LED OFF
  digitalWrite(RED_LED_PIN, LOW);   // 빨간색 ON
  digitalWrite(BLUE_LED_PIN, HIGH); // 파란색 OFF

  // Wi-Fi 연결 시도
  WiFi.begin(ssid, password);
  Serial.print("Wi-Fi 연결 시도 중");

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 20) {
    delay(500);
    Serial.print(".");
    retry++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ Wi-Fi 연결 성공!");
    digitalWrite(RED_LED_PIN, HIGH);   // 빨간색 OFF
    digitalWrite(BLUE_LED_PIN, LOW);   // 파란색 ON
  } else {
    Serial.println("\n❌ Wi-Fi 연결 실패!");
    // 빨간 LED 유지
  }
}

void loop() {
  // 연결 상태 유지 확인용
}

```
</details>

-------------------------------------------------------------------------

## 📌 2. 스위치 입력 (8, 9 번핀)
ESP32-S3 보드의 8번 핀과 9번 핀에 연결된 스위치를 감지하고, 스위치를 누를 때마다 시리얼 포트로 해당 상태를 출력하는 Arduino 프로그램입니다.  
🔗 [▶️ 유튜브 보기 - **AI IoT 아두이노 보드 스위치 입력**](https://youtu.be/KBWlxocToo8)    
🔗 [▶️ 유튜브 보기 - **Antigravity IoT 아두이노 보드 스위치 입력**](https://youtu.be/rGXK1YXbcC0)

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100"> 💻 8, 9번 스위치 입력    
```
esp32 s3 보드 8, 9 번핀에 스위치가 연결되어 있습니다. 스위치를 누르면 시리얼포트로 이를 알려줘
```
<br>     
<details>
    <summary>💻 아두이노 프로그램 </summary>

```c
#define SWITCH1_PIN 8  // 첫 번째 스위치 핀 번호
#define SWITCH2_PIN 9  // 두 번째 스위치 핀 번호

void setup() {
  Serial.begin(115200);              // 시리얼 통신 초기화
  pinMode(SWITCH1_PIN, INPUT_PULLUP); // 스위치1 핀을 입력 모드로 설정 및 내부 풀업 저항 활성화
  pinMode(SWITCH2_PIN, INPUT_PULLUP); // 스위치2 핀을 입력 모드로 설정 및 내부 풀업 저항 활성화
}

void loop() {
  if (digitalRead(SWITCH1_PIN) == LOW) { // 스위치1이 눌렸을 때 (풀업 상태에서 LOW)
    Serial.println("Switch 1 Pressed");
    delay(200); // debounce 방지를 위한 딜레이
  }
  if (digitalRead(SWITCH2_PIN) == LOW) { // 스위치2가 눌렸을 때 (풀업 상태에서 LOW)
    Serial.println("Switch 2 Pressed");
    delay(200); // debounce 방지를 위한 딜레이
  }
}

```
</details>

💡  왜 Pull-up / Pull-down 이 필요한가?
디지털 입력 핀(GPIO)이 **떠 있는 상태(floating)**이면 전압이 불안정해서
- HIGH인지 LOW인지 알 수 없음
- 노이즈에 따라 상태가 불규칙하게 바뀜
- 오동작 가능성 있음
그래서 입력 핀에 기본값을 주는 회로가 필요합니다.
그게 바로 Pull-up / Pull-down 저항입니다.

💡  Pull-up / Pull-down의 차이
| 이름            | 기본 상태 | 스위치 누르면 | 설명                                     |
| ------------- | ----- | ------- | -------------------------------------- |
| **Pull-up**   | HIGH  | LOW     | 내부에서 Vcc(3.3V)에 연결됨. 스위치를 누르면 GND로 떨어짐 |
| **Pull-down** | LOW   | HIGH    | 내부에서 GND에 연결됨. 스위치를 누르면 Vcc로 올라감       |

💡 실제 프로젝트에서 추천
| 연결 방식        | 권장 설정               | 이유                |
| ------------ | ------------------- | ----------------- |
| 스위치를 GND에 연결 | `INPUT_PULLUP` 사용   | 노이즈에 강하고 안전한 방식   |
| 스위치를 Vcc에 연결 | `INPUT_PULLDOWN` 사용 | 드뭄, 일부 상황에서 사용 가능 |


🔗 [▶️ 유튜브 보기 - **IoT 스위치 만들기**](https://youtu.be/7TIiey674zA)

-------------------------------------------------------------------------

## 📌 3. 아나로그 입력 (1 번핀)
🔗 [▶️ 유튜브 보기 - **Antigravity IoT 아두이노 보드 아나로그 입력**](https://youtu.be/o4VF_i8oHuc)
ESP32-S3 보드의 1번 핀에 아날로그 입력이 연결하여 해당 값을 읽어서 시리얼 포트로 출력하는 Arduino 프로그램입니다.
<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100"> 💻 1번 아나로그 입력    
```
https://github.com/kdi6033 i2r-05 보드 1 번핀에 아나로그 입력이 연결되어 있습니다. 입력 값을 시리얼포트로 알려줘
```
- ANALOG_PIN은 1번 핀으로 설정하여 ADC1 채널을 사용합니다.
- analogReadResolution(12)를 사용하여 아날로그 입력 값을 **12비트 해상도(0 ~ 4095)**로 읽습니다. 기본값은 12비트입니다.
- analogRead(ANALOG_PIN) 함수로 아날로그 값을 읽습니다. 읽은 값은 0에서 4095 범위의 정수로 반환됩니다.

<br>     
<details>
    <summary>💻 아두이노 프로그램 </summary>

```c
#define ANALOG_PIN 1  // 아날로그 입력 핀 번호

void setup() {
  Serial.begin(115200);       // 시리얼 통신 초기화
  analogReadResolution(12);   // 12비트 해상도 설정 (0 ~ 4095)
}

void loop() {
  int analogValue = analogRead(ANALOG_PIN);  // 아날로그 값 읽기
  Serial.print("Analog Value: ");
  Serial.println(analogValue);              // 값을 시리얼로 출력
  delay(500);                               // 500ms 대기
}
```
</details>

## 📌 4. Buzzer 출력 (11 번핀)

🔗 [▶️ 유튜브 보기 - **Antigravity IoT 아두이노 보드 Buzzer 출력**](https://youtube.com/shorts/og0Jyk87y6g)

ESP32-S3 보드의 11번 핀에 연결된 부저를 제어하기 위해 Arduino 코드를 작성했습니다. 부저는 PWM 신호를 통해 제어되며, 이를 통해 다양한 음을 생성할 수 있습니다.    

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100">  11번 Buzzer 출력    
```
https://github.com/kdi6033 i2r-05 보드 11 번핀에 Buzzer가 연결되어 있습니다. 음악연주하는 프로그램 만들어줘
```

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100">  음악연주   
```
부져로 음악연주하는 프로그램 만들어줘
```
ESP32-S3의 부저를 사용해 간단한 음악을 연주하는 프로그램을 작성할 수 있습니다. 아래는 아두이노의 tone() 함수를 사용하여 **"Twinkle Twinkle Little Star"**를 연주하는 예제입니다. 

<br>     
<details>
    <summary>💻 아두이노 프로그램 </summary>

```c
#define BUZZER_PIN 11  // 부저가 연결된 핀 번호

// 음계의 주파수 정의 (도, 레, 미, 파, 솔, 라, 시)
#define NOTE_C4  262
#define NOTE_D4  294
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494
#define NOTE_C5  523

// 멜로디 음계 배열
int melody[] = {
  NOTE_C4, NOTE_C4, NOTE_G4, NOTE_G4, NOTE_A4, NOTE_A4, NOTE_G4,
  NOTE_F4, NOTE_F4, NOTE_E4, NOTE_E4, NOTE_D4, NOTE_D4, NOTE_C4
};

// 각 음계의 지속 시간 (4분의 1, 8분의 1 등)
int noteDurations[] = {
  4, 4, 4, 4, 4, 4, 2,
  4, 4, 4, 4, 4, 4, 2
};

void setup() {
  pinMode(BUZZER_PIN, OUTPUT); // 부저 핀을 출력 모드로 설정
}

void loop() {
  // 멜로디 재생
  for (int i = 0; i < sizeof(melody) / sizeof(melody[0]); i++) {
    int noteDuration = 1000 / noteDurations[i];  // 음 길이 계산
    tone(BUZZER_PIN, melody[i], noteDuration);   // 음 출력
    delay(noteDuration * 1.3);                   // 음 사이 간격 (지속 시간의 30% 추가)
    noTone(BUZZER_PIN);                          // 음 끄기
  }

  delay(2000); // 전체 멜로디 끝난 후 2초 대기
}

```
</details>

<br>     
<details>
    <summary>💻 아두이노 프로그램 슈퍼마리오 </summary>

```c
/*
  i2r-05 Buzzer Music Example
  Pin 11 is connected to the buzzer.
*/

#include "pitches.h"

#define BUZZER_PIN 11
#define REST 0

// Tempo changes the speed of the song. Higher is faster.
int tempo = 200;

// Melody: Super Mario Bros Theme
// Format: Note, Duration (4 = quarter, 8 = eighth, 12 = dotted eighth, etc.)
// Negative duration indicates a dotted note (e.g. -4 means dotted quarter note)
int melody[] = {
  NOTE_E5,8, NOTE_E5,8, REST,8, NOTE_E5,8, REST,8, NOTE_C5,8, NOTE_E5,8, REST,8,
  NOTE_G5,4, REST,4, NOTE_G4,8, REST,4, 
  NOTE_C5,4, NOTE_G4,8, REST,4, NOTE_E4,4,
  NOTE_A4,4, NOTE_B4,4, NOTE_AS4,8, NOTE_A4,4,
  NOTE_G4,8, NOTE_E5,8, NOTE_G5,8, NOTE_A5,4, NOTE_F5,8, NOTE_G5,8,
  REST,8, NOTE_E5,4, NOTE_C5,8, NOTE_D5,8, NOTE_B4,4,
  REST,4
};

// Calculate the number of notes (array size / 2 because each note has pitch + duration)
int notes = sizeof(melody) / sizeof(melody[0]) / 2;

void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void loop() {
  // Parsing the melody array
  for (int i = 0; i < notes * 2; i = i + 2) {

    // First element in the pair is the note
    int note = melody[i];
    // Second element in the pair is the duration
    int divider = melody[i + 1];
    
    // Calculate the duration of the note in ms
    // wholenote (in ms) = (60000 * 4) / tempo
    int noteDuration = 0;
    int wholenote = (60000 * 4) / tempo;
    
    if (divider > 0) {
      // regular note, just divide
      noteDuration = (wholenote) / divider;
    } else if (divider < 0) {
      // dotted notes are represented with negative duration
      noteDuration = (wholenote) / abs(divider);
      noteDuration *= 1.5; // increases the duration in half for dotted notes
    }

    // We only play the note for 90% of the duration, leaving 10% as a pause
    if (note != REST) {
      tone(BUZZER_PIN, note, noteDuration * 0.9);
    }
    
    // Wait for the specific duration before playing the next note.
    delay(noteDuration);
    
    // Stop the waveform generation before the next note.
    noTone(BUZZER_PIN);
  }
  
  // Wait a few seconds before replaying
  delay(2000);
}

```
</details>

<br>     
<details>
    <summary>💻 아두이노 프로그램 pitches.h </summary>

```c

/*************************************************
 * Public Constants
 *************************************************/

#define NOTE_B0  31
#define NOTE_C1  33
#define NOTE_CS1 35
#define NOTE_D1  37
#define NOTE_DS1 39
#define NOTE_E1  41
#define NOTE_F1  44
#define NOTE_FS1 46
#define NOTE_G1  49
#define NOTE_GS1 52
#define NOTE_A1  55
#define NOTE_AS1 58
#define NOTE_B1  62
#define NOTE_C2  65
#define NOTE_CS2 69
#define NOTE_D2  73
#define NOTE_DS2 78
#define NOTE_E2  82
#define NOTE_F2  87
#define NOTE_FS2 93
#define NOTE_G2  98
#define NOTE_GS2 104
#define NOTE_A2  110
#define NOTE_AS2 117
#define NOTE_B2  123
#define NOTE_C3  131
#define NOTE_CS3 139
#define NOTE_D3  147
#define NOTE_DS3 156
#define NOTE_E3  165
#define NOTE_F3  175
#define NOTE_FS3 185
#define NOTE_G3  196
#define NOTE_GS3 208
#define NOTE_A3  220
#define NOTE_AS3 233
#define NOTE_B3  247
#define NOTE_C4  262
#define NOTE_CS4 277
#define NOTE_D4  294
#define NOTE_DS4 311
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_GS4 415
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_DS5 622
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_AS5 932
#define NOTE_B5  988
#define NOTE_C6  1047
#define NOTE_CS6 1109
#define NOTE_D6  1175
#define NOTE_DS6 1245
#define NOTE_E6  1319
#define NOTE_F6  1397
#define NOTE_FS6 1480
#define NOTE_G6  1568
#define NOTE_GS6 1661
#define NOTE_A6  1760
#define NOTE_AS6 1865
#define NOTE_B6  1976
#define NOTE_C7  2093
#define NOTE_CS7 2217
#define NOTE_D7  2349
#define NOTE_DS7 2489
#define NOTE_E7  2637
#define NOTE_F7  2794
#define NOTE_FS7 2960
#define NOTE_G7  3136
#define NOTE_GS7 3322
#define NOTE_A7  3520
#define NOTE_AS7 3729
#define NOTE_B7  3951
#define NOTE_C8  4186
#define NOTE_CS8 4435
#define NOTE_D8  4699
#define NOTE_DS8 4978
```
</details>


[Buzzer 음악 제작 참조사이트](https://github.com/robsoncouto/arduino-songs/tree/master)

🔗 [▶️ 유튜브 보기 - **🤖🎶 Gemini Antigravity: AI와 함께하는 아두이노 음악 연주 프로그램**](https://youtube.com/shorts/t_A86b2qr3I)

[Buzzer 참조할 만한 추천 사이트](https://github.com/robsoncouto/arduino-songs/tree/master) 

## 📌 5. Light 센서 (2 번핀)

ESP32-S3 보드의 11번 핀에 연결된 부저를 제어하기 위해 Arduino 코드를 작성했습니다. 부저는 PWM 신호를 통해 제어되며, 이를 통해 다양한 음을 생성할 수 있습니다.    

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100">  Light 센서
```
https://github.com/kdi6033 i2r-05 보드 2 번핀에 Light 센서가 연결되어 있습니다. 조도를 출력하는 프로그램해줘
```
- LIGHT_SENSOR_PIN 설정: 센서가 연결된 핀 번호를 #define으로 정의합니다.
- analogReadResolution(12): ESP32-S3의 ADC는 최대 12비트 해상도를 지원합니다. 이를 설정해 ADC 값이 0~4095 범위로 출력되도록 합니다.
- Serial 출력: 읽은 ADC 값과 전압 값을 시리얼 모니터에 출력합니다

<br>     
<details>
    <summary>💻 아두이노 프로그램</summary>

```c
const int lightSensorPin = 2; // 조도 센서 핀 (Pin 2)

void setup() {
  Serial.begin(115200); // 시리얼 통신 초기화
  pinMode(lightSensorPin, INPUT); // 핀 모드 설정
}

void loop() {
  int sensorValue = analogRead(lightSensorPin); // 조도 센서 값 읽기 (0 ~ 4095)
  
  Serial.print("Illuminance Value: ");
  Serial.println(sensorValue); // 시리얼 모니터에 출력
  
  delay(500); // 0.5초 대기
}
```
</details>


## 📌 6. DHT11 온습도 센서 (10 번핀)

이 프로그램은 DHT 라이브러리를 사용하여 온도와 습도를 읽고 시리얼 모니터에 출력합니다.   

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100">  DHT11 온습도 센서
```
sp32 s3 보드 10 번핀에  DHT11 온습도 센서가 연결되어 있습니다. 온습도를 출력하는 프로그램해
```
- 라이브러리 설치 : DHT sensor library by Adafruit 
- #define DHTTYPE DHT11: DHT 센서의 타입을 지정합니다.
- 데이터 읽기:
readHumidity(): 습도를 읽습니다.
readTemperature(): 온도를 읽습니다
- 출력 형식: 온도는 °C, 습도는 % 단위로 출력됩니다.
- 지연 시간: 센서의 데이터 갱신 주기(최대 2초)에 맞춰 delay(2000)을 사용하여 2초마다 값을 읽습니다.

<br>     
<details>
    <summary>💻 아두이노 프로그램</summary>

```c
#include "DHT.h"  //DHT sensor library by Adafruit

#define DHTPIN 10       // DHT 센서가 연결된 핀 번호
#define DHTTYPE DHT11   // 사용하는 센서의 유형 (DHT11)

// DHT 센서 객체 생성
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);  // 시리얼 통신 초기화
  dht.begin();           // DHT 센서 초기화
  Serial.println("DHT11 센서를 이용한 온습도 측정 시작");
}

void loop() {
  float humidity = dht.readHumidity();     // 습도 값 읽기
  float temperature = dht.readTemperature(); // 온도 값 읽기

  // DHT 센서 데이터 유효성 확인
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("센서로부터 데이터를 읽을 수 없습니다!");
  } else {
    Serial.print("온도: ");
    Serial.print(temperature);
    Serial.println(" °C");

    Serial.print("습도: ");
    Serial.print(humidity);
    Serial.println(" %");
  }

  delay(2000); // 2초마다 측정
}
```
</details>

🔗 [Buzzer 음악 만들기 참조 사이트](https://github.com/robsoncouto/arduino-songs/tree/master)

## 📌 7. LM35 온도 센서 (4 번핀)

LM35 온도 센서는 아날로그 출력 타입의 온도 센서입니다. 온도를 섭씨(°C)로 측정하며, 출력 전압은 섭씨 1도당 10mV입니다. 이를 ESP32-S3의 4번 핀에 연결하여 값을 읽고 온도를 출력하는 프로그램은 다음과 같이 작성할 수 있습니다.


🔗 [▶️ 유튜브 보기 - **🤖🎶 Gemini Antigravity: AI와 함께하는 LM35 온도 센서 프로그램**](https://youtube.com/shorts/PyqmXhaykfk)

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100">  LM35 온도 센서
```
https://github.com/kdi6033 i2r-05 보드 LM35 센서가 4번핀에 연결되어 있어요 프로그램 해주세요
```

<br>     
<details>
    <summary>💻 아두이노 프로그램</summary>

```c
  #define LM35_PIN 4  // LM35 센서의 출력 핀이 연결된 ESP32-S3의 핀 번호

void setup() {
  Serial.begin(115200);           // 시리얼 통신 초기화
  analogReadResolution(12);       // 12비트 ADC 해상도 설정 (0~4095)
  Serial.println("LM35 온도 센서 사용 예제");
}

void loop() {
  int adcValue = analogRead(LM35_PIN);    // LM35 센서에서 아날로그 값 읽기
  float voltage = (adcValue / 4095.0) * 3.3;  // ADC 값을 전압으로 변환 (ESP32-S3의 참조 전압: 3.3V)
  float temperature = voltage * 100.0;       // 전압을 온도로 변환 (1V = 100°C)

  Serial.print("ADC 값: ");
  Serial.print(adcValue);
  Serial.print(" | 전압: ");
  Serial.print(voltage, 2);
  Serial.print(" V | 온도: ");
  Serial.print(temperature, 2);
  Serial.println(" °C");

  delay(1000);  // 1초 대기
}
```
</details>

## 📌 8. RGB Led 센서 (15,21,16 번핀 red,green,blue)

이 프로그램은 RGB LED의 각 핀에 대해 LED의 밝기를 제어합니다. 빨강, 초록, 파랑, 흰색의 조합을 통해 다양한 색상을 순차적으로 출력합니다.

<img src="https://github.com/user-attachments/assets/8d3ef6cc-9df4-47de-a5eb-6bd3402c9eb4" alt="chatGPT" width="100">  RGB Led 센서
```
https://github.com/kdi6033 i2r-05 보드 15,21,16 이 차례로 red, green, blue 가 연결되어 있습니다. led 프로그램 해줘
```
아두이노 프로그램
```
// Define the RGB LED pins
const int redPin = 15;
const int greenPin = 21;
const int bluePin = 16;

void setup() {
  // Initialize the RGB LED pins as output
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);
}

void loop() {
  // Red
  setColor(255, 0, 0); // Turn the RGB LED red
  delay(1000);         // Wait for a second
  // Green
  setColor(0, 255, 0); // Turn the RGB LED green
  delay(1000);         // Wait for a second
  // Blue
  setColor(0, 0, 255); // Turn the RGB LED blue
  delay(1000);         // Wait for a second
  // White
  setColor(255, 255, 255); // Turn the RGB LED white
  delay(1000);             // Wait for a second
  // Off
  setColor(0, 0, 0); // Turn the RGB LED off
  delay(1000);       // Wait for a second
}


// Function to set the color of the RGB LED
void setColor(int redValue, int greenValue, int blueValue) {
  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, blueValue);
}
```

---

[← i2r-05 보드 안내로 돌아가기](../../README.md)
