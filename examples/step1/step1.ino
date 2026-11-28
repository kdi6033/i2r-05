// ============================================================
// step1.ino - 음성인식(STT) 교육용 데모
// 보드    : i2r-05 (ESP32-S3-WROOM-1-N16R8)
// STT     : Google Gemini 2.5 Flash API (gemini-2.5-flash)
//           (무료 API 키 - https://aistudio.google.com)
//
// 동작 원리:
//   ① 마이크로 3초 녹음 (PCM → WAV)
//   ② Base64 인코딩
//   ③ Gemini API로 전송 → "이 내용을 텍스트로 변환해줘"
//   ④ 한국어 텍스트 출력
//
// API 키 발급:
//   1. https://aistudio.google.com 접속
//   2. Google 계정 로그인
//   3. "Get API Key" 클릭 → 복사 (무료, 신용카드 불필요)
//   4. 아래 GEMINI_API_KEY에 붙여넣기
//
// 핀 연결:
//   GPIO  9 → INMP441 SD  (데이터)
//   GPIO  8 → INMP441 SCK (클럭)
//   GPIO 10 → INMP441 WS  (채널)
//   3.3V    → INMP441 VDD
//   GND     → INMP441 GND + L/R
// ============================================================

#include "NetworkClientSecure.h"
#include "WiFi.h"
#include "driver/i2s.h"
#include "mbedtls/base64.h"

// ── WiFi 설정 ──────────────────────────────────────────────
#define WIFI_SSID "i2r"
#define WIFI_PASSWORD "00000000"

// ── Gemini API 키 (aistudio.google.com 에서 무료 발급) ────
// 발급받은 키를 아래 큰따옴표 안에 넣으세요. 키는 절대 공개 저장소에 올리지 마세요.
#define GEMINI_API_KEY "여기에_API_키_입력"

// ── 마이크 핀 ──────────────────────────────────────────────
#define MIC_SD 9
#define MIC_SCK 8
#define MIC_WS 10

// ── 녹음 설정 ──────────────────────────────────────────────
#define SAMPLE_RATE 16000
#define REC_SECONDS 2                            // 2초 (할당량 절약)
#define PCM_SIZE (SAMPLE_RATE * REC_SECONDS * 2) // 64,000 bytes

#define WAV_SIZE (PCM_SIZE + 44)                 // + WAV 헤더
#define B64_SIZE (WAV_SIZE * 4 / 3 + 8)          // Base64 크기

uint8_t *wavBuf = nullptr; // WAV 오디오 버퍼 (PSRAM)
char *b64Buf = nullptr;    // Base64 버퍼 (PSRAM)

// ============================================================
// WAV 헤더 쓰기 (PCM → WAV 변환)
// WAV = 44바이트 헤더 + PCM 데이터
// ============================================================
void writeWavHeader(uint8_t *buf, uint32_t pcmSize) {
  uint32_t fileSize = pcmSize + 36;
  uint32_t byteRate = SAMPLE_RATE * 2;
  uint16_t blockAlign = 2, bitsPerSample = 16, numChannels = 1;
  uint16_t audioFormat = 1; // PCM
  uint32_t fmtSize = 16, sampleRate = SAMPLE_RATE;

  memcpy(buf, "RIFF", 4);
  memcpy(buf + 4, &fileSize, 4);
  memcpy(buf + 8, "WAVE", 4);
  memcpy(buf + 12, "fmt ", 4);
  memcpy(buf + 16, &fmtSize, 4);
  memcpy(buf + 20, &audioFormat, 2);
  memcpy(buf + 22, &numChannels, 2);
  memcpy(buf + 24, &sampleRate, 4);
  memcpy(buf + 28, &byteRate, 4);
  memcpy(buf + 32, &blockAlign, 2);
  memcpy(buf + 34, &bitsPerSample, 2);
  memcpy(buf + 36, "data", 4);
  memcpy(buf + 40, &pcmSize, 4);
}

// ============================================================
// 마이크 초기화
// ============================================================
void setupMic() {
  i2s_config_t cfg = {.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
                      .sample_rate = SAMPLE_RATE,
                      .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
                      .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,
                      .communication_format = I2S_COMM_FORMAT_STAND_I2S,
                      .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
                      .dma_buf_count = 4,
                      .dma_buf_len = 512,
                      .use_apll = false};
  i2s_driver_install(I2S_NUM_1, &cfg, 0, NULL);

  i2s_pin_config_t pins = {.bck_io_num = MIC_SCK,
                           .ws_io_num = MIC_WS,
                           .data_out_num = I2S_PIN_NO_CHANGE,
                           .data_in_num = MIC_SD};
  i2s_set_pin(I2S_NUM_1, &pins);
  Serial.println("[OK] 마이크 초기화 완료");
}

// ============================================================
// ① 녹음: INMP441 → WAV 버퍼
// ============================================================
void recordAudio() {
  Serial.println("[녹음] 🔴 말씀하세요! (2초)");
  writeWavHeader(wavBuf, PCM_SIZE); // WAV 헤더 먼저 기록

  int32_t raw[128];
  uint32_t written = 0;
  uint8_t *pcmPtr = wavBuf + 44; // 헤더 다음부터 PCM 기록

  int16_t peakMin = 0, peakMax = 0;
  uint32_t nonZeroCount = 0, totalSamples = 0;

  while (written < PCM_SIZE) {
    size_t bytesRead = 0;
    esp_err_t err = i2s_read(I2S_NUM_1, raw, sizeof(raw), &bytesRead, portMAX_DELAY);
    if (err != ESP_OK) {
      Serial.printf("[경고] i2s_read 오류: %d\n", err);
    }
    for (int i = 0; i < (int)(bytesRead / 4) && written < PCM_SIZE; i++) {
      int16_t sample = (int16_t)(raw[i] >> 14); // 32bit → 16bit
      memcpy(pcmPtr + written, &sample, 2);
      written += 2;

      totalSamples++;
      if (sample != 0) nonZeroCount++;
      if (sample < peakMin) peakMin = sample;
      if (sample > peakMax) peakMax = sample;
    }
  }
  Serial.println("[녹음] ⬛ 완료!");
  Serial.printf("[디버그] 샘플 진폭 범위: %d ~ %d, 0이 아닌 샘플: %u/%u\n",
                peakMin, peakMax, nonZeroCount, totalSamples);
  if (peakMax == 0 && peakMin == 0) {
    Serial.println("[경고] 녹음된 데이터가 전부 0입니다. 마이크 배선/전원을 확인하세요.");
  }
}

// ============================================================
// ② Base64 인코딩: WAV → 텍스트 형식으로 변환
// (인터넷으로 이진 데이터를 전송하기 위한 변환)
// ============================================================
size_t encodeBase64() {
  size_t outLen = 0;
  mbedtls_base64_encode((unsigned char *)b64Buf, B64_SIZE, &outLen, wavBuf,
                        WAV_SIZE);
  b64Buf[outLen] = '\0';
  Serial.printf("[Base64] 인코딩 완료: %d KB\n", outLen / 1024);
  return outLen;
}

// ============================================================
// ③ Gemini API로 전송 → 텍스트 받기
//
// 요청 구조:
//   오디오 파일(Base64) + "이 내용을 한국어 텍스트로 변환해줘"
//   → Gemini가 음성을 이해해서 텍스트로 반환
// ============================================================
// ★ 사용 가능한 모델 목록 조회 (한 번만 실행, 모델명 확인용)
// ============================================================
void listModels() {
  Serial.println("[모델 조회] Gemini 모델 목록 조회 중...");
  NetworkClientSecure client;
  client.setInsecure();
  if (!client.connect("generativelanguage.googleapis.com", 443)) {
    Serial.println("[오류] 연결 실패");
    return;
  }
  String path = String("/v1/models?key=") + GEMINI_API_KEY;
  client.printf("GET %s HTTP/1.0\r\n", path.c_str());
  client.println("Host: generativelanguage.googleapis.com");
  client.println();

  // 헤더 건너뛰기
  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r" || line.length() <= 1)
      break;
  }

  // 응답 전체 수신
  String response = "";
  unsigned long t = millis();
  while (millis() - t < 8000) {
    while (client.available())
      response += (char)client.read();
    if (!client.connected() && !client.available())
      break;
  }
  client.stop();

  // models/xxx 형태로 모델명만 추출 출력
  Serial.println("=== 사용 가능 모델 ===");
  int pos = 0;
  while ((pos = response.indexOf("models/", pos)) >= 0) {
    int end = response.indexOf('"', pos);
    if (end > pos)
      Serial.println("  " + response.substring(pos, end));
    pos = end;
  }
  Serial.println("=====================");
}

// ============================================================
// Gemini에 한 번 보내기. 오류면 [할당량 초과], [서버 과부하], [오류] ... 를 돌려줌
String geminiSTTOnce(size_t b64Len) {
  Serial.println("[STT] Gemini API 전송 중...");

  NetworkClientSecure client;
  client.setInsecure();

  if (!client.connect("generativelanguage.googleapis.com", 443)) {
    return "[오류] Gemini 서버 연결 실패";
  }

  // JSON body 구성 (오디오 + 텍스트 프롬프트)
  String jsonHead = "{\"contents\":[{\"parts\":["
                    "{\"inline_data\":{\"mime_type\":\"audio/wav\",\"data\":\"";

  String jsonTail = "\"}},"
                    "{\"text\":\"이 오디오의 한국어 내용을 텍스트로만 "
                    "출력해줘. 설명 없이 말한 내용만.\"}]"
                    "}]}";

  uint32_t bodyLen = jsonHead.length() + b64Len + jsonTail.length();

  // HTTP 헤더 전송
  // gemini-2.5-flash: ListModels로 확인된 사용 가능 모델!
  String path = String("/v1beta/models/gemini-2.5-flash:generateContent?key=") +
                GEMINI_API_KEY;
  client.printf("POST %s HTTP/1.0\r\n", path.c_str());
  client.println("Host: generativelanguage.googleapis.com");
  client.println("Content-Type: application/json");
  client.printf("Content-Length: %d\r\n\r\n", bodyLen);

  // JSON body 전송 (청크 단위)
  client.print(jsonHead);
  for (size_t i = 0; i < b64Len; i += 1024) {
    size_t chunk = min((size_t)1024, b64Len - i);
    client.write((uint8_t *)b64Buf + i, chunk);
  }
  client.print(jsonTail);

  // 전체 응답 수신 (헤더 + 본문 모두)
  String response = "";
  unsigned long t = millis();
  while (millis() - t < 15000) {
    while (client.available())
      response += (char)client.read();
    if (!client.connected() && !client.available())
      break;
  }
  client.stop();

  Serial.println("[DEBUG] 응답길이: " + String(response.length()));

  // HTTP 헤더와 본문 분리: \r\n\r\n 이후가 JSON 본문
  int bodyStart = response.indexOf("\r\n\r\n");
  String body = (bodyStart >= 0) ? response.substring(bodyStart + 4) : response;

  Serial.println("[DEBUG] 바디: " + body.substring(0, 400)); // 바디 내용 확인

  // API 오류 확인 (429 사용량 초과, 503 서버 혼잡)
  if (body.indexOf("\"error\"") >= 0) {
    if (body.indexOf("RESOURCE_EXHAUSTED") >= 0 || body.indexOf("429") >= 0)
      return "[할당량 초과]";
    if (body.indexOf("UNAVAILABLE") >= 0 || body.indexOf("503") >= 0)
      return "[서버 과부하]";
    return "[응답 실패]";
  }

  // JSON 파싱: Gemini 2.5는 "text": "값" (공백 포함) 형식
  // "text":"값" 또는 "text": "값" 모두 처리
  int idx = body.indexOf("\"text\":");
  if (idx < 0) {
    return "[인식 실패]";
  }
  // 콜론 이후 첫 번째 " 찾기 (공백 무시)
  int quoteStart = body.indexOf("\"", idx + 7);
  if (quoteStart < 0)
    return "[인식 실패]";
  quoteStart++; // " 다음부터 시작
  int quoteEnd = body.indexOf("\"", quoteStart);
  if (quoteEnd < 0)
    return "[인식 실패]";
  return body.substring(quoteStart, quoteEnd);
}

// ============================================================
// 오류면 최대 3번 다시 시도 (llm, llm_action과 같은 방식)
// 안내: docs/api-limit.md
// ============================================================
#define API_RETRY_COUNT 3

String geminiSTT(size_t b64Len) {
  String text;
  for (int attempt = 1; attempt <= API_RETRY_COUNT; attempt++) {
    text = geminiSTTOnce(b64Len);
    bool busy = (text == "[할당량 초과]" || text == "[서버 과부하]");
    bool netFail = text.startsWith("[오류]");
    if (!busy && !netFail)
      return text;
    if (attempt < API_RETRY_COUNT) {
      int waitMs = busy ? 3000 : 1500;
      Serial.printf("[STT] %s %dms 후 재시도 (%d/%d)...\n", text.c_str(), waitMs,
                    attempt, API_RETRY_COUNT);
      delay(waitMs);
    }
  }
  return text;
}

// 오류 표시 → 안내 문구 (llm, llm_action이 소리로 말하는 문구와 같음)
String friendlyText(const String &text) {
  if (text == "[인식 실패]")
    return "잘 들리지 않았습니다. 다시 말씀해 주세요.";
  if (text == "[할당량 초과]")
    return "API 사용량이 초과되었습니다. 잠시 후에 다시 대화해 주세요.";
  if (text == "[서버 과부하]")
    return "서버가 혼잡합니다. 잠시 후에 다시 시도해 주세요.";
  if (text == "[응답 실패]" || text.startsWith("[오류]"))
    return "죄송합니다. 오류가 발생하여 응답을 받을 수 없습니다.";
  return text;
}

// ============================================================
// WiFi 연결
// ============================================================
bool connectWiFi() {
  Serial.printf("[WiFi] %s 연결 중...\n", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int retry = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (++retry > 30)
      return false;
  }
  Serial.printf("\n[WiFi] 연결됨! IP: %s\n", WiFi.localIP().toString().c_str());
  return true;
}

// ============================================================
// setup()
// ============================================================
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("==============================");
  Serial.println("  음성인식 데모 (Gemini STT)  ");
  Serial.println("==============================");

  // PSRAM에 버퍼 할당
  if (!psramFound()) {
    Serial.println("[오류] PSRAM 없음! Tools → PSRAM → OPI PSRAM");
    while (1)
      ;
  }
  wavBuf = (uint8_t *)ps_malloc(WAV_SIZE);
  b64Buf = (char *)ps_malloc(B64_SIZE);
  Serial.printf("[PSRAM] WAV: %dKB, Base64: %dKB 할당 완료\n", WAV_SIZE / 1024,
                B64_SIZE / 1024);

  setupMic();
  connectWiFi();
  // listModels();  // 모델 확인 완료: gemini-2.5-flash

  Serial.println();
  Serial.println("──────────────────────────────");
  Serial.println("Enter → 2초 녹음 → 텍스트 출력");
  Serial.println("예) \"안녕하세요\" 라고 말해보세요");
  Serial.println("──────────────────────────────");
}

// ============================================================
// loop()
// ============================================================
void loop() {
  if (Serial.available()) {
    while (Serial.available())
      Serial.read();

    recordAudio();                   // ① 녹음
    size_t b64Len = encodeBase64();  // ② Base64 변환
    String text = geminiSTT(b64Len); // ③ Gemini STT

    Serial.println("──────────────────────────────");
    Serial.print("[인식 결과] ");
    Serial.println(friendlyText(text));
    Serial.println("──────────────────────────────");
    Serial.println("Enter 키를 누르면 다시 녹음합니다...");
  }
}
