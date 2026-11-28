// ============================================================
// step3.ino - ESP32-S3 한국어 TTS 음성 출력
// 보드    : i2r-05 (ESP32-S3)
// 라이브러리: ESP32-audioI2S
//            Arduino IDE → 라이브러리 관리자 → "ESP32-audioI2S" 검색 후 설치
// ============================================================
//
// 동작 원리:
//   ESP32-S3 → WiFi → Google TTS → MP3 스트림 수신
//                                → I2S 디코딩 → MAX98357A → 스피커
//
// 핀 연결 (CONNECTION.md 기준)
//   GPIO 13 → MAX98357A DIN   (오디오 데이터)
//   GPIO 12 → MAX98357A BCLK  (비트 클럭)
//   GPIO 11 → MAX98357A LRCLK (채널 클럭)
//   GPIO 14 → MAX98357A SD    (HIGH = ON)
// ============================================================

#include "Arduino.h"
#include "Audio.h" // ESP32-audioI2S 라이브러리
#include "WiFi.h"

// ── WiFi 설정 (본인 환경에 맞게 수정) ────────────────────
#define WIFI_SSID "i2r"
#define WIFI_PASSWORD "00000000"

// ── MAX98357A 핀 설정 ──────────────────────────────────────
#define PIN_I2S_BCLK 12
#define PIN_I2S_LRC 11
#define PIN_I2S_DOUT 13
#define PIN_I2S_SD 14

// ── Audio 객체 ────────────────────────────────────────────
Audio audio;

// ============================================================
// 한국어 TTS - URL 인코딩된 텍스트를 구글 TTS로 스트리밍
//
// 사용 예)
//   speakKorean("안녕하세요");     // 한글 직접 입력
//   speakUrl("%EC%95%88%EB%85%95%ED%95%98%EC%84%B8%EC%9A%94");  // URL인코딩
// ============================================================

// UTF-8 문자열 → URL 인코딩 변환
String urlEncode(const String &text) {
  String encoded = "";
  const char *src = text.c_str();
  while (*src) {
    uint8_t c = (uint8_t)*src;
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
        (c >= '0' && c <= '9') || c == '-' || c == '_' || c == '.' ||
        c == '~') {
      encoded += (char)c;
    } else {
      char hex[4];
      sprintf(hex, "%%%02X", c);
      encoded += hex;
    }
    src++;
  }
  return encoded;
}

// Google TTS로 한국어 음성 재생
void speakKorean(const String &text) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[ERROR] WiFi 연결 없음!");
    return;
  }

  String encoded = urlEncode(text);
  // Google Translate TTS (무료, 짧은 문장 지원)
  // ※ 주의: 공식 Cloud TTS API 가 아니라 구글 번역기가 쓰는 "비공식" 주소이고, 암호화 없는 http 로 호출한다.
  //   구글이 사전 예고 없이 막거나 바꿀 수 있어서, 갑자기 소리가 안 나면 이 주소 문제일 수 있다.
  //   (오래 쓸 제품은 공식 Google Cloud Text-to-Speech API 를 쓰는 것이 안전하다)
  String url = "http://translate.google.com/translate_tts"
               "?ie=UTF-8&client=tw-ob&tl=ko&q=" +
               encoded;

  Serial.println("────────────────────────────────");
  Serial.print("[TTS] 텍스트: ");
  Serial.println(text);
  Serial.print("[TTS] URL: ");
  Serial.println(url);

  audio.connecttohost(url.c_str());
}

// ============================================================
// WiFi 연결
// ============================================================
bool connectWiFi() {
  Serial.printf("[WiFi] 연결 시도: %s\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (++retry > 30) {
      Serial.println("\n[ERROR] WiFi 연결 실패!");
      return false;
    }
  }
  Serial.printf("\n[WiFi] 연결됨! IP: %s\n", WiFi.localIP().toString().c_str());
  return true;
}

// ============================================================
// PSRAM 체크
// ============================================================
void checkPsram() {
  if (psramFound()) {
    Serial.printf("[PSRAM] 감지됨! 크기: %d bytes (%.1f MB)\n",
                  ESP.getPsramSize(), ESP.getPsramSize() / 1048576.0f);
    Serial.printf("[PSRAM] 여유: %d bytes\n", ESP.getFreePsram());
  } else {
    Serial.println("┌─────────────────────────────────────────────┐");
    Serial.println("│ [경고] PSRAM을 찾을 수 없습니다!             │");
    Serial.println("│ Arduino IDE에서 PSRAM을 활성화하세요:        │");
    Serial.println("│   Tools → PSRAM → OPI PSRAM                 │");
    Serial.println("│ 활성화하지 않으면 OOM 에러가 발생합니다.     │");
    Serial.println("└─────────────────────────────────────────────┘");
  }
  Serial.printf("[RAM] 여유 힙: %d bytes (%.0f KB)\n", ESP.getFreeHeap(),
                ESP.getFreeHeap() / 1024.0f);
}

// ============================================================
// Setup
// ============================================================
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("=================================");
  Serial.println("  ESP32-S3 한국어 TTS 스피커     ");
  Serial.println("=================================");

  // ① PSRAM 확인 (OOM 방지용)
  checkPsram();

  // ② MAX98357A 앰프 활성화
  pinMode(PIN_I2S_SD, OUTPUT);
  digitalWrite(PIN_I2S_SD, HIGH);
  Serial.println("[OK] 앰프 활성화 (SD=HIGH)");

  // ③ WiFi 연결
  if (!connectWiFi()) {
    Serial.println("[FAIL] WiFi 없이는 TTS 불가. SSID/PW 확인 후 재시작.");
    return;
  }

  // ④ I2S 오디오 초기화
  audio.setPinout(PIN_I2S_BCLK, PIN_I2S_LRC, PIN_I2S_DOUT);
  audio.setVolume(18); // 볼륨: 0(무음) ~ 21(최대)

  // PSRAM 유무 확인
  if (psramFound()) {
    Serial.println("[OK] PSRAM 사용 → 고품질 스트리밍");
  } else {
    Serial.println(
        "[경고] PSRAM 없음 (N16R8이라면 Tools→PSRAM→OPI PSRAM 설정 필요)");
  }

  Serial.println("[OK] I2S 오디오 초기화 완료");
  Serial.printf("[RAM] 남은 힙: %d KB\n", ESP.getFreeHeap() / 1024);
  delay(500);

  // ⑤ 부팅 시 음성 테스트
  speakKorean("안녕하세요! 스피커 테스트입니다.");

  Serial.println();
  Serial.println("─────────────────────────────────");
  Serial.println("시리얼 모니터 (115200 baud) 사용법:");
  Serial.println("  텍스트 입력 후 Enter → 해당 내용 음성 출력");
  Serial.println("  예) 안녕하세요");
  Serial.println("  예) 오늘 날씨가 맑네요");
  Serial.println("─────────────────────────────────");
}

// ============================================================
// Loop - 시리얼 입력으로 임의 텍스트 TTS 출력
// ============================================================
void loop() {
  audio.loop(); // I2S 스트리밍 유지 (반드시 필요)

  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    if (input.length() > 0) {
      Serial.printf("[입력] \"%s\"\n", input.c_str());
      speakKorean(input);
    }
  }
}

// ============================================================
// ESP32-audioI2S 콜백 함수 (디버깅 정보 출력)
// ============================================================
void audio_info(const char *info) { Serial.printf("[Audio] %s\n", info); }

void audio_eof_mp3(const char *info) { Serial.println("[Audio] 재생 완료"); }

void audio_showstation(const char *info) {
  Serial.printf("[Station] %s\n", info);
}
