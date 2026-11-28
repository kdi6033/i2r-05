// ============================================================
// llm_action.ino - ESP32-S3 한국어 음성 대화 챗봇 (모터 제어 액션 추가)
// 보드  : i2r-05 (ESP32-S3-WROOM-1-N16R8)
//
// 동작 흐름:
//   Enter 누름 → 🎤 녹음(2초) → Gemini STT(음성→텍스트)
//   → Gemini LLM(대화 및 로봇 동작 판별) → 🔊 Google TTS(텍스트→음성) → 동작 실행
//
// 하드웨어 연결:
//   [마이크 INMP441]            [스피커 MAX98357A]
//   GPIO  9 → SD (데이터)      GPIO 13 → DIN  (데이터)
//   GPIO  8 → SCK (클럭)       GPIO 12 → BCLK (클럭)
//   GPIO 10 → WS  (채널선택)   GPIO 11 → LRCLK(채널선택)
//   3.3V    → VDD               GPIO 14 → SD   (앰프 ON/OFF)
//   GND     → GND + L/R        3.3V    → VIN
// ============================================================

#include "Arduino.h"
#include "Audio.h" // ESP32-audioI2S (schreibfaul1)
#include "NetworkClientSecure.h"
#include "WiFi.h"
#include "driver/i2s_std.h" // 새 I2S 드라이버 (마이크) - legacy 충돌 방지
#include "mbedtls/base64.h"

// ── WiFi ──────────────────────────────────────────────────────
#define WIFI_SSID "i2r"
#define WIFI_PASSWORD "00000000"

// ── Gemini API ────────────────────────────────────────────────
#define GEMINI_API_KEY "여기에_API_키_입력"
#define GEMINI_HOST "generativelanguage.googleapis.com"
#define GEMINI_MODEL_STT "gemini-2.5-flash" // STT용
#define GEMINI_MODEL_LLM "gemini-2.5-flash" // LLM 대화용

// ── API 오류 재시도 (429 사용량 초과, 503 서버 혼잡) ─────────
// 안내: docs/api-limit.md
#define API_RETRY_COUNT 3
#define API_RETRY_DELAY_MS 1500

// ── 마이크 핀 (INMP441) ──────────────────────────────────────
#define MIC_SD 9
#define MIC_SCK 8
#define MIC_WS 10

// ── 스피커 핀 (MAX98357A) ────────────────────────────────────
#define SPK_BCLK 12
#define SPK_LRC 11
#define SPK_DOUT 13
#define SPK_SD 14

// ── 녹음 및 VAD 설정 ─────────────────────────────────────────
#define SAMPLE_RATE 16000
#define MAX_REC_SECONDS 10 // 최대 10초 대기/녹음 가능
#define MAX_PCM_SIZE (SAMPLE_RATE * MAX_REC_SECONDS * 2)
#define MAX_WAV_SIZE (MAX_PCM_SIZE + 44)
#define MAX_B64_SIZE (MAX_WAV_SIZE * 4 / 3 + 8)

#define VAD_THRESHOLD 500        // 목소리 감지 기준 (너무 민감하면 수치 올림)
#define SILENCE_THRESHOLD 400    // 무음 판단 기준 (녹음이 안 끝나면 400~600으로 올림)
#define SILENCE_DURATION_MS 1500 // 1.5초 조용하면 녹음 종료

// ── 대화 기록 (다중 턴) ───────────────────────────────────────
#define MAX_HISTORY 10 // 최대 대화 기록 턴 수
struct Turn {
  String user;
  String assistant;
};
Turn history[MAX_HISTORY];
int historyCount = 0;

// ── 버퍼 ─────────────────────────────────────────────────────
uint8_t *wavBuf = nullptr;
char *b64Buf = nullptr;

// ── Audio 객체 ───────────────────────────────────────────────
Audio audio;

// ── I2S 마이크 핸들 ──────────────────────────────────────────
static i2s_chan_handle_t mic_rx_chan = NULL;

// ── 상태 머신 ────────────────────────────────────────────────
enum State { IDLE, RECORDING, STT_WAIT, LLM_WAIT, TTS_PLAYING };
State state = IDLE;
bool ttsActive = false;

// ============================================================
// WiFi 연결
// ============================================================
void connectWiFi() {
  Serial.printf("[WiFi] %s 연결 중...\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int retry = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (++retry > 30) {
      Serial.println("\n[오류] WiFi 연결 실패! 재시작...");
      ESP.restart();
    }
  }
  Serial.printf("\n[WiFi] 연결됨! IP: %s\n", WiFi.localIP().toString().c_str());
}

// ============================================================
// 마이크 초기화 (새 I2S 드라이버 - i2s_std.h)
// ============================================================
void setupMic() {
  i2s_chan_config_t chan_cfg =
      I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_1, I2S_ROLE_MASTER);
  chan_cfg.auto_clear = true;
  ESP_ERROR_CHECK(i2s_new_channel(&chan_cfg, NULL, &mic_rx_chan));

  i2s_std_config_t std_cfg = {
      .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(SAMPLE_RATE),
      .slot_cfg = I2S_STD_MSB_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT,
                                                  I2S_SLOT_MODE_MONO),
      .gpio_cfg =
          {
              .mclk = I2S_GPIO_UNUSED,
              .bclk = (gpio_num_t)MIC_SCK,
              .ws = (gpio_num_t)MIC_WS,
              .dout = I2S_GPIO_UNUSED,
              .din = (gpio_num_t)MIC_SD,
              .invert_flags =
                  {
                      .mclk_inv = false,
                      .bclk_inv = false,
                      .ws_inv = false,
                  },
          },
  };
  std_cfg.slot_cfg.slot_mask = I2S_STD_SLOT_LEFT; // INMP441: 왼쪽 채널

  ESP_ERROR_CHECK(i2s_channel_init_std_mode(mic_rx_chan, &std_cfg));
  ESP_ERROR_CHECK(i2s_channel_enable(mic_rx_chan));
  Serial.println("[OK] 마이크 초기화 완료 (새 I2S 드라이버)");
}

// ============================================================
// WAV 헤더 작성 (44바이트)
// ============================================================
void writeWavHeader(uint8_t *buf, uint32_t pcmSize) {
  uint32_t fileSize = pcmSize + 36;
  uint32_t byteRate = SAMPLE_RATE * 2;
  uint16_t blockAlign = 2, bitsPerSample = 16, numChannels = 1;
  uint16_t audioFormat = 1;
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
// ① 자동 녹음 (VAD 적용: 목소리가 들리면 시작, 조용해지면 종료)
// ============================================================
size_t recordAudio() {
  Serial.println("[녹음 대기] 아무 말이나 시작하면 자동으로 녹음됩니다...");

  int32_t raw[128];
  bool isRecording = false;
  uint32_t written = 0;
  uint8_t *pcmPtr = wavBuf + 44;
  unsigned long silenceStartTime = 0;
  int activeChunks = 0; // 유효 소리 유지 프레임 카운트

  while (written < MAX_PCM_SIZE) {
    size_t bytesRead = 0;
    i2s_channel_read(mic_rx_chan, raw, sizeof(raw), &bytesRead, portMAX_DELAY);

    // 소리 크기(RMS) 계산
    int64_t sumSq = 0;
    int samples = bytesRead / 4;
    for (int i = 0; i < samples; i++) {
      int16_t sample = (int16_t)(raw[i] >> 14);
      sumSq += sample * sample;
    }
    int rms = sqrt(sumSq / samples);

    // 1. 녹음 대기 중 -> 목소리 감지 시 시작
    if (!isRecording) {
      if (rms > VAD_THRESHOLD) {
        isRecording = true;
        Serial.println("[녹음 시작] 🔴 목소리를 듣고 있습니다...");
      }
    }

    // 2. 녹음 진행 중
    if (isRecording) {
      // 단순히 책상 치는 소리(충격음)인지 진짜 목소리인지 구별하기 위해
      // 의미 있는 소리의 지속 시간을 카운트합니다. (1 chunk = 약 8ms)
      if (rms > SILENCE_THRESHOLD) {
        activeChunks++;
      }

      for (int i = 0; i < samples && written < MAX_PCM_SIZE; i++) {
        int16_t sample = (int16_t)(raw[i] >> 14);
        memcpy(pcmPtr + written, &sample, 2);
        written += 2;
      }

      // 조용한지 확인
      if (rms < SILENCE_THRESHOLD) {
        if (silenceStartTime == 0) {
          silenceStartTime = millis();
        } else if (millis() - silenceStartTime > SILENCE_DURATION_MS) {
          Serial.println("[녹음 종료] ⬛ 말이 끝난 것을 감지했습니다.");
          break; // 무음이 1.5초 지속되면 녹음 루프 탈출
        }
      } else {
        silenceStartTime = 0; // 소리가 다시 나면 타이머 초기화
      }
    }
  }

  // 1 chunk가 약 8ms이므로, activeChunks가 15 미만(약 120ms 미만)이면
  // 책상 치는 소리, 문 닫는 소리, 기침 등 짧은 충격음 노이즈로 판단하고 무시합니다.
  if (activeChunks < 15) {
    Serial.println("[녹음 취소] ⚠️ 짧은 노이즈(충격음 등)로 판단되어 무시합니다.\n");
    return 0; // 0바이트 반환하여 녹음 처리 취소
  }

  // 실제 녹음된 길이만큼 WAV 헤더 작성
  writeWavHeader(wavBuf, written);
  return written + 44; // 헤더 포함 실제 파일 사이즈 반환
}

// ============================================================
// ② Base64 인코딩 (동적 사이즈 할당)
// ============================================================
size_t encodeBase64(size_t wavLen) {
  size_t outLen = 0;
  mbedtls_base64_encode((unsigned char *)b64Buf, MAX_B64_SIZE, &outLen, wavBuf,
                        wavLen);
  b64Buf[outLen] = '\0';
  Serial.printf("[Base64] 완료: %d KB (실제 녹음 길이 기준)\n", outLen / 1024);
  return outLen;
}

// ============================================================
// HTTPS POST 헬퍼 - 요청 전송 & 응답 본문 반환
// ============================================================
String httpsPost(const String &path, const String &bodyHead,
                 const char *bodyMid, size_t midLen, const String &bodyTail) {
  NetworkClientSecure *client = new NetworkClientSecure;
  client->setInsecure();
  if (!client->connect(GEMINI_HOST, 443)) {
    Serial.println("[오류] 서버 연결 실패");
    delete client;
    return "";
  }

  uint32_t totalLen = bodyHead.length() + midLen + bodyTail.length();

  client->printf("POST %s HTTP/1.0\r\n", path.c_str());
  client->printf("Host: %s\r\n", GEMINI_HOST);
  client->println("Content-Type: application/json");
  client->printf("Content-Length: %d\r\n\r\n", totalLen);

  client->print(bodyHead);
  if (bodyMid && midLen > 0) {
    for (size_t i = 0; i < midLen; i += 1024) {
      size_t chunk = min((size_t)1024, midLen - i);
      client->write((const uint8_t *)bodyMid + i, chunk);
      delay(2); // Wi-Fi 연속 전송으로 인한 전력 피크(보드 뻗음/재부팅) 방지
    }
  }
  client->print(bodyTail);

  // 응답 수신
  String response = "";
  unsigned long t = millis();
  while (millis() - t < 20000) {
    while (client->available())
      response += (char)client->read();
    if (!client->connected() && !client->available())
      break;
    delay(1);
  }
  client->stop();
  delete client; // 메모리 강제 반환

  // HTTP 헤더 제거 → JSON 본문만 반환
  int bodyStart = response.indexOf("\r\n\r\n");
  return (bodyStart >= 0) ? response.substring(bodyStart + 4) : response;
}

// ============================================================
// JSON 문자열에서 특정 키의 문자열 값 추출
// ============================================================
// JSON 문자열 안에 넣을 수 있게 특수문자를 바꿈 (따옴표, 역슬래시, 줄바꿈)
// AI 대답이나 사용자 말에 "..." 나 줄바꿈이 있으면 요청 JSON이 깨지는 것을 막는다
String jsonEscape(const String &s) {
  String r = s;
  r.replace("\\", "\\\\");
  r.replace("\"", "\\\"");
  r.replace("\n", " ");
  r.replace("\r", "");
  r.replace("\t", " ");
  return r;
}

String extractJsonString(const String &json, const String &key) {
  int idx = json.indexOf("\"" + key + "\":");
  if (idx < 0)
    return "";
  int qs = json.indexOf("\"", idx + key.length() + 3);
  if (qs < 0)
    return "";
  qs++;
  // 이스케이프 처리하며 값 추출
  String result = "";
  while (qs < (int)json.length()) {
    char c = json[qs];
    if (c == '\\' && qs + 1 < (int)json.length()) {
      char next = json[qs + 1];
      if (next == '"') {
        result += '"';
        qs += 2;
      } else if (next == '\\') {
        result += '\\';
        qs += 2;
      } else if (next == 'n') {
        result += '\n';
        qs += 2;
      } else if (next == 't') {
        result += '\t';
        qs += 2;
      } else {
        result += c;
        qs++;
      }
    } else if (c == '"') {
      break;
    } else {
      result += c;
      qs++;
    }
  }
  return result;
}

// ============================================================
// ③ Gemini STT - 오디오 → 텍스트
// ============================================================
String geminiSTT(size_t b64Len) {
  Serial.println("[STT] Gemini API 전송 중...");

  String path = String("/v1beta/models/") + GEMINI_MODEL_STT +
                ":generateContent?key=" + GEMINI_API_KEY;

  String head = "{\"contents\":[{\"parts\":["
                "{\"inline_data\":{\"mime_type\":\"audio/wav\",\"data\":\"";
  String tail = "\"}},"
                "{\"text\":\"이 오디오의 한국어 내용을 텍스트로만 출력해줘. "
                "설명 없이 말한 내용만.\"}]"
                "}]}";

  for (int attempt = 1; attempt <= API_RETRY_COUNT; attempt++) {
    String body = httpsPost(path, head, b64Buf, b64Len, tail);
    if (body.length() == 0) {
      if (attempt < API_RETRY_COUNT) {
        Serial.printf("[STT] 전송 실패. %dms 후 재시도 (%d/%d)...\n", API_RETRY_DELAY_MS, attempt, API_RETRY_COUNT);
        delay(API_RETRY_DELAY_MS);
        continue;
      }
      return "[인식 실패]";
    }

    if (body.indexOf("\"error\":") >= 0) {
      if (body.indexOf("RESOURCE_EXHAUSTED") >= 0 || body.indexOf("429") >= 0) {
        Serial.println("[STT] 할당량 초과 에러(429) 감지");
        if (attempt < API_RETRY_COUNT) {
          Serial.printf("[STT] 429 할당량 초과. 3초 후 재시도 (%d/%d)...\n", attempt, API_RETRY_COUNT);
          delay(3000);
          continue;
        }
        return "[할당량 초과]";
      } else if (body.indexOf("UNAVAILABLE") >= 0 || body.indexOf("503") >= 0) {
        Serial.println("[STT] 서버 일시적 과부하 에러(503) 감지");
        if (attempt < API_RETRY_COUNT) {
          Serial.printf("[STT] 503 서버 과부하. 3초 후 재시도 (%d/%d)...\n", attempt, API_RETRY_COUNT);
          delay(3000);
          continue;
        }
        return "[서버 과부하]";
      } else {
        Serial.println("[STT] API 에러 응답 수신");
        Serial.println("[STT] RAW: " + body.substring(0, 500));
        if (attempt < API_RETRY_COUNT) {
          delay(API_RETRY_DELAY_MS);
          continue;
        }
        return "[인식 실패]";
      }
    }

    String text = extractJsonString(body, "text");
    if (text.length() == 0) {
      Serial.println("[STT] 인식 실패 (응답에 text 없음)");
      Serial.println("[STT] RAW 응답: " + body.substring(0, 500));
      if (attempt < API_RETRY_COUNT) {
        delay(API_RETRY_DELAY_MS);
        continue;
      }
      return "[인식 실패]";
    }
    text.trim();
    return text;
  }
  return "[인식 실패]";
}

// ============================================================
// ④ Gemini LLM - 텍스트 → AI 응답 (다중 턴 대화)
// ============================================================
String geminiLLM(const String &userText) {
  Serial.println("[LLM] Gemini LLM 전송 중...");

  String path = String("/v1beta/models/") + GEMINI_MODEL_LLM +
                ":generateContent?key=" + GEMINI_API_KEY;

  // ── 대화 기록 포함 JSON 조립 ──────────────────────────────
  // system instruction + 이전 대화 기록 + 현재 질문
  String body = "{"
                "\"system_instruction\":{"
                "\"parts\":[{\"text\":\"당신은 오토(Otto) 로봇을 제어하는 AI 어시스턴트입니다. "
                "사용자가 '앞으로 가', '전진' 등을 요구하면 action 필드에 'FORWARD'를, "
                "'뒤로 가', '후진' 등을 요구하면 action 필드에 'BACKWARD'를 넣으세요. "
                "이동 명령이 아닌 단순 대화면 action 필드에 'NONE'을 넣으세요. "
                "응답은 반드시 아래 JSON 형식으로만 작성하세요: "
                "{\\\"action\\\": \\\"명령\\\", \\\"reply\\\": \\\"사용자에게 할 대답\\\"}\"}]"
                "},"
                "\"contents\":[";

  // 이전 대화 기록 추가
  for (int i = 0; i < historyCount; i++) {
    body += "{\"role\":\"user\",\"parts\":[{\"text\":\"";
    body += jsonEscape(history[i].user);
    body += "\"}]},";
    body += "{\"role\":\"model\",\"parts\":[{\"text\":\"";
    body += history[i].assistant;
    body += "\"}]},";
  }

  // 현재 질문 추가
  body += "{\"role\":\"user\",\"parts\":[{\"text\":\"";
  body += jsonEscape(userText);
  body += "\"}]}";
  body += "]}";

  String answer = "";
  for (int attempt = 1; attempt <= API_RETRY_COUNT; attempt++) {
    String response = httpsPost(path, body, nullptr, 0, "");
    if (response.length() == 0) {
      if (attempt < API_RETRY_COUNT) {
        Serial.printf("[LLM] 전송 실패. %dms 후 재시도 (%d/%d)...\n", API_RETRY_DELAY_MS, attempt, API_RETRY_COUNT);
        delay(API_RETRY_DELAY_MS);
        continue;
      }
      return "[응답 실패]";
    }

    if (response.indexOf("\"error\":") >= 0) {
      if (response.indexOf("RESOURCE_EXHAUSTED") >= 0 || response.indexOf("429") >= 0) {
        Serial.println("[LLM] 할당량 초과 에러(429) 감지");
        if (attempt < API_RETRY_COUNT) {
          Serial.printf("[LLM] 429 할당량 초과. 3초 후 재시도 (%d/%d)...\n", attempt, API_RETRY_COUNT);
          delay(3000);
          continue;
        }
        return "[할당량 초과]";
      } else if (response.indexOf("UNAVAILABLE") >= 0 || response.indexOf("503") >= 0) {
        Serial.println("[LLM] 서버 일시적 과부하 에러(503) 감지");
        if (attempt < API_RETRY_COUNT) {
          Serial.printf("[LLM] 503 서버 과부하. 3초 후 재시도 (%d/%d)...\n", attempt, API_RETRY_COUNT);
          delay(3000);
          continue;
        }
        return "[서버 과부하]";
      } else {
        Serial.println("[LLM] API 에러 응답 수신");
        Serial.println("[LLM] RAW: " + response.substring(0, 500));
        if (attempt < API_RETRY_COUNT) {
          delay(API_RETRY_DELAY_MS);
          continue;
        }
        return "[응답 실패]";
      }
    }

    answer = extractJsonString(response, "text");
    if (answer.length() == 0) {
      Serial.println("[LLM] 응답 파싱 실패");
      Serial.println("[LLM] RAW: " + response.substring(0, 500));
      if (attempt < API_RETRY_COUNT) {
        delay(API_RETRY_DELAY_MS);
        continue;
      }
      return "[응답 실패]";
    }
    break;
  }
  answer.trim();

  // ── 대화 기록에는 '대답(reply)'만 추출하여 안전하게 저장 ─────────────────
  String replyForHistory = extractJsonString(answer, "reply");
  if (replyForHistory == "") {
    replyForHistory = answer; // 파싱 실패 시 원본 저장
  }
  
  String safeAnswer = replyForHistory;
  safeAnswer.replace("\\", "\\\\"); // 역슬래시 이스케이프
  safeAnswer.replace("\"", "\\\""); // 큰따옴표 이스케이프
  safeAnswer.replace("\n", " ");    // 줄바꿈은 공백으로 처리
  safeAnswer.replace("\r", " ");

  if (historyCount < MAX_HISTORY) {
    history[historyCount].user = userText;
    history[historyCount].assistant = safeAnswer;
    historyCount++;
  } else {
    // 오래된 기록 밀어내기 (링 버퍼)
    for (int i = 0; i < MAX_HISTORY - 1; i++)
      history[i] = history[i + 1];
    history[MAX_HISTORY - 1].user = userText;
    history[MAX_HISTORY - 1].assistant = safeAnswer;
  }

  return answer;
}

// ============================================================
// URL 인코딩 (TTS용)
// ============================================================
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

// ============================================================
// ⑤ TTS 재생 시작 (논블로킹)
// ============================================================
void startTTS(const String &text) {
  String ttsText = text;

  // 오류는 소리로 알려 줍니다 (문구는 llm.ino와 같음, docs/api-limit.md 1장)
  if (text == "[인식 실패]") {
    ttsText = "잘 들리지 않았습니다. 다시 말씀해 주세요.";
  } else if (text == "[할당량 초과]") {
    ttsText = "API 사용량이 초과되었습니다. 잠시 후에 다시 대화해 주세요.";
  } else if (text == "[서버 과부하]") {
    ttsText = "서버가 혼잡합니다. 잠시 후에 다시 시도해 주세요.";
  } else if (text == "[응답 실패]" || text.startsWith("[오류]")) {
    ttsText = "죄송합니다. 오류가 발생하여 응답을 받을 수 없습니다.";
  }

  // Google TTS (메모리를 아끼기 위해 http 사용)
  // ※ 주의: 공식 Cloud TTS API 가 아니라 구글 번역기가 쓰는 "비공식" 주소이고, 암호화 없는 http 로 호출한다.
  //   구글이 사전 예고 없이 막거나 바꿀 수 있어서, 갑자기 소리가 안 나면 이 주소 문제일 수 있다.
  String url = "http://translate.google.com/translate_tts"
               "?ie=UTF-8&client=tw-ob&tl=ko&q=" +
               urlEncode(ttsText);
  Serial.printf("[TTS] 🔊 음성 출력 시작: \"%s\" (Google 서버 접속 중...)\n", ttsText.c_str());
  audio.connecttohost(url.c_str());
  Serial.println("[TTS] ✅ 서버 접속 완료, 스트리밍을 시작합니다!");
  ttsActive = true;
  state = TTS_PLAYING;
}

// ============================================================
// 대화 기록 초기화 (시리얼로 'r' 입력 시)
// ============================================================
void resetHistory() {
  historyCount = 0;
  Serial.println("[대화] 기록 초기화 완료. 새 대화를 시작합니다.");
  Serial.println("──────────────────────────────────────────────");
}

// ============================================================
// Setup
// ============================================================
void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("==============================================");
  Serial.println("  ESP32-S3 한국어 음성 대화 챗봇 (LLM)       ");
  Serial.println("==============================================");
  Serial.println("  Enter  → 녹음 시작                          ");
  Serial.println("  'r'    → 대화 기록 초기화                   ");
  Serial.println("==============================================");

  // ① PSRAM 확인 및 버퍼 할당
  if (!psramFound()) {
    Serial.println("[오류] PSRAM 없음! Tools → PSRAM → OPI PSRAM");
    while (1)
      delay(1000);
  }
  wavBuf = (uint8_t *)ps_malloc(MAX_WAV_SIZE);
  b64Buf = (char *)ps_malloc(MAX_B64_SIZE);
  if (!wavBuf || !b64Buf) {
    Serial.println("[오류] PSRAM 버퍼 할당 실패!");
    while (1)
      delay(1000);
  }
  Serial.printf("[PSRAM] WAV:%dKB  Base64:%dKB (최대)\n", MAX_WAV_SIZE / 1024,
                MAX_B64_SIZE / 1024);

  // ② 마이크 초기화 (Audio 라이브러리보다 먼저!)
  setupMic();
  delay(200);

  // ③ WiFi 연결
  connectWiFi();

  // ④ 앰프 활성화
  pinMode(SPK_SD, OUTPUT);
  digitalWrite(SPK_SD, HIGH);

  // ⑤ 스피커 초기화
  delay(200);
  audio.setPinout(SPK_BCLK, SPK_LRC, SPK_DOUT);
  audio.setVolume(18);
  Serial.println("[OK] 스피커 초기화 완료");

  Serial.println("\n──────────────────────────────────────────────");
  Serial.println("  전원 ON! 말씀을 시작하시면 자동으로 듣고 대답합니다. ");
  Serial.println("  (과거 기억을 지우려면 언제든 'r'을 입력하세요)  ");
  Serial.println("──────────────────────────────────────────────\n");
  state = RECORDING; // 부팅 직후 바로 마이크 대기
}

// ============================================================
// Loop - 상태 머신
// ============================================================
void loop() {
  audio.loop(); // TTS 스트리밍 항상 처리

  // ── 언제든 'r'을 입력하면 대화 기록 초기화 ─────────────────
  if (Serial.available()) {
    String input = "";
    while (Serial.available())
      input += (char)Serial.read();
    input.trim();
    if (input == "r" || input == "R") {
      resetHistory();
    }
  }

  switch (state) {

  case IDLE:
    // 이제 엔터키 대기가 필요 없으므로 바로 RECORDING으로 넘어갑니다.
    state = RECORDING;
    break;

  // ── 녹음 → STT → LLM → TTS 파이프라인 ───────────────────
  case RECORDING: {
    // ① 녹음
    size_t wavSize = recordAudio();

    // wavSize가 0이면 (짧은 노이즈 필터링됨) 진행하지 않고 다시 대기
    if (wavSize == 0) {
      break;
    }

    // ② Base64 인코딩
    size_t b64Len = encodeBase64(wavSize);

    // ③ STT
    state = STT_WAIT;
    String userText = geminiSTT(b64Len);
    Serial.println("──────────────────────────────────────────────");
    Serial.print("[사용자] ");
    Serial.println(userText);

    if (userText == "[인식 실패]") {
      Serial.println("[안내] 잘못 들었습니다. 다시 말씀을 기다립니다...");
      state = RECORDING; // 즉시 다시 마이크 대기 모드로
      break;
    }
    if (userText == "[할당량 초과]" || userText == "[서버 과부하]") {
      Serial.println("[안내] API 오류입니다. 오류 음성을 안내합니다. (docs/api-limit.md)");
      delay(500);
      startTTS(userText);
      break;
    }

    // ④ LLM 대화
    state = LLM_WAIT;
    String rawAnswer = geminiLLM(userText); // JSON 형태의 응답 수신
    
    // JSON 내부에서 action과 reply 추출
    String action = extractJsonString(rawAnswer, "action");
    String reply = extractJsonString(rawAnswer, "reply");
    
    // 파싱에 실패한 경우 원본을 그대로 사용
    if (reply == "") {
      reply = rawAnswer;
    }

    Serial.print("[AI 답변] ");
    Serial.println(reply);
    Serial.print("[로봇 동작] ");
    Serial.println(action);
    Serial.println("──────────────────────────────────────────────");

    // 🔴 모터 동작 실행 로직 🔴
    if (action == "FORWARD") {
      Serial.println(">>> 🤖 로봇이 앞으로 이동합니다!");
      // TODO: 전진 모터 동작 함수 호출 (예: moveForward();)
    } else if (action == "BACKWARD") {
      Serial.println(">>> 🤖 로봇이 뒤로 이동합니다!");
      // TODO: 후진 모터 동작 함수 호출 (예: moveBackward();)
    }

    // ⑤ TTS 재생 시작 (네트워크 소켓이 정리될 시간을 잠시 줍니다)
    delay(500);
    startTTS(reply); // 추출된 대답만 스피커로 출력
    break;
  }

  // ── TTS 재생 중 ───────────────────────────────────────────
  case TTS_PLAYING: {
    static unsigned long ttsStartTime = 0;
    static uint32_t lastAudioTime = 0;
    static unsigned long lastAudioTimeChange = 0;
    static unsigned long lastPrintTime = 0;

    if (ttsStartTime == 0) {
      ttsStartTime = millis();
      lastAudioTime = 0;
      lastAudioTimeChange = millis();
      lastPrintTime = millis();
    }

    // 재생(또는 대기) 중임을 알 수 있도록 0.5초마다 '.' 출력
    if (millis() - lastPrintTime > 500) {
      Serial.print(".");
      lastPrintTime = millis();
    }

    uint32_t currTime = audio.getAudioCurrentTime();
    if (currTime != lastAudioTime) {
      lastAudioTime = currTime;
      lastAudioTimeChange = millis(); // 오디오가 정상 재생중이면 타임아웃 리셋
    }

    // 오디오 재생 전(버퍼링/접속) 최대 5초 대기, 재생 후(스트림 끝) 2초 대기
    uint32_t timeoutLimit = (lastAudioTime == 0) ? 5000 : 2000;

    // 1. 오디오가 정상 종료되었는지 확인 (라이브러리 내장 상태)
    if (!audio.isRunning()) {
      Serial.println("\n[TTS] 음성 출력이 정상 종료되었습니다.");
      ttsActive = false;
      ttsStartTime = 0;
      state = RECORDING; // 즉시 다음 질문 대기
      Serial.println("\n──────────────────────────────────────────────");
      Serial.println("  👂 이어서 바로 다음 질문을 말씀해 주세요...    ");
      Serial.printf("  (현재 대화 기억: %d턴 / 최대 %d턴)\n", historyCount, MAX_HISTORY);
      Serial.println("──────────────────────────────────────────────");
    } 
    // 2. 만약 시간이 경과했는데도 오디오 시간이 흐르지 않는다면 (타임아웃)
    else if (millis() - lastAudioTimeChange > timeoutLimit) {
      Serial.println(); // 진행 표시 줄바꿈
      
      if (lastAudioTime > 0) {
        // 이미 재생이 진행되었다면, 스트림의 끝(정상 종료)으로 간주합니다.
        Serial.println("[TTS] 🔊 음성출력 종료 (스트림 끝 도달)");
      } else {
        // 단 한 번도 재생되지 않고 5초가 지났다면 연결 오류로 간주합니다.
        Serial.println("[TTS] ⚠️ 스트리밍 지연 (네트워크/소켓 오류 추정) - 강제 종료");
      }
      
      audio.stopSong();
      ttsActive = false;
      ttsStartTime = 0;
      state = RECORDING;
      Serial.println("\n──────────────────────────────────────────────");
      Serial.println("  👂 이어서 다음 질문을 말씀해 주세요...    ");
      Serial.println("──────────────────────────────────────────────");
    }
    break;
  }

  case STT_WAIT:
  case LLM_WAIT:
    // 동기 처리이므로 이 상태는 실제로 도달하지 않음
    break;

  default:
    state = IDLE;
    break;
  }
}

// ============================================================
// ESP32-audioI2S 콜백 - TTS 재생 완료
// ============================================================
void audio_eof_mp3(const char *info) {
  // 네트워크 환경에 따라 EOF 콜백이 누락될 수 있으므로,
  // 실제 상태 전환(다음 질문 대기)은 loop() 안의 !audio.isRunning()에서
  // 안전하게 처리합니다.
  Serial.println("[TTS] 스트림 재생 완료 ✅");
}

void audio_info(const char *info) {
  Serial.printf("[Audio] %s\n", info);  // 문제 파악을 위해 로그 활성화
}
