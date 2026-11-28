// ============================================================
// radio.ino - ESP32-S3 인터넷 라디오 수신기
// 보드    : i2r-05 (ESP32-S3-WROOM-1-N16R8)
// 라이브러리: ESP32-audioI2S
//            (Arduino IDE -> 라이브러리 관리자에서 "ESP32-audioI2S" 설치)
//
// 핀 연결 (step3.ino 및 연결 규격 기준)
//   GPIO 13 -> MAX98357A DIN   (오디오 데이터)
//   GPIO 12 -> MAX98357A BCLK  (비트 클럭)
//   GPIO 11 -> MAX98357A LRCLK (채널 클럭)
//   GPIO 14 -> MAX98357A SD    (HIGH = ON, 앰프 활성화)
// ============================================================

#include "Arduino.h"
#include "Audio.h" // ESP32-audioI2S 라이브러리
#include "WiFi.h"

// ── WiFi 설정 ──────────────────────────────────────────────
#define WIFI_SSID "i2r"
#define WIFI_PASSWORD "00000000"

// ── MAX98357A I2S 핀 설정 ──────────────────────────────────
#define PIN_I2S_BCLK 12
#define PIN_I2S_LRC 11
#define PIN_I2S_DOUT 13
#define PIN_I2S_SD 14

// ── 라디오 방송국 정보 구조체 ──────────────────────────────────
struct Station {
  const char* name;
  const char* url;
};

#define NUM_STATIONS 6
const Station stations[NUM_STATIONS] = {
  {"Classic Praha (체코 프라하 클래식 라디오)", "http://icecast8.play.cz/classic128.mp3"},
  {"TBN 부산교통방송 (한국 트로트/7080 가요)", "http://radio2.tbn.or.kr:1935/busan/myStream/playlist.m3u8"},
  {"Power 181 (미국 Top 40 팝송)", "http://listen.181fm.com/181-power_128k.mp3"},
  {"ENERGY K-Pop (한국 가요/케이팝)", "http://frontend.streamonkey.net/energy-kpop/stream/mp3"},
  {"YourClassical Lullabies (미국 태교/자장가 클래식)", "http://lullabies.stream.publicradio.org/lullabies.mp3"},
  {"TBN 경인교통방송 (한국 트로트/7080 가요)", "http://radio2.tbn.or.kr:1935/gyeongin/myStream/playlist.m3u8"}
};

// ── 상태 제어 변수 ──────────────────────────────────────────
int currentStationIdx = 0; // 기본 재생: Classic Praha (체코 프라하 클래식 라디오)
int currentVolume = 12;     // 볼륨 범위: 0 ~ 21 (기본 12)
bool isPaused = false;

// ── Audio 객체 생성 ──────────────────────────────────────────
Audio audio;

// ── 함수 선언 ──────────────────────────────────────────────
bool connectWiFi();
void checkPsram();
void playStation(int idx);
void handleSerialInput();
void printHelp();

// ============================================================
// Setup() - 초기 설정
// ============================================================
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=========================================");
  Serial.println("     ESP32-S3 인터넷 라디오 수신기       ");
  Serial.println("=========================================");

  // ① PSRAM 여부 확인 (OOM 방지 및 고품질 HLS 스트리밍 버퍼 확보용)
  checkPsram();

  // ② 앰프 활성화 핀 (SD) 설정 및 켜기
  pinMode(PIN_I2S_SD, OUTPUT);
  digitalWrite(PIN_I2S_SD, HIGH);
  Serial.println("[OK] MAX98357A 오디오 앰프 활성화 (SD=HIGH)");

  // ③ WiFi 연결
  if (!connectWiFi()) {
    Serial.println("[FAIL] WiFi 연결 없이는 라디오 재생을 시작할 수 없습니다.");
    Serial.println("SSID와 비밀번호를 확인하고 보드를 재부팅하십시오.");
    while (1) { delay(1000); }
  }

  // ④ I2S 오디오 설정
  audio.setPinout(PIN_I2S_BCLK, PIN_I2S_LRC, PIN_I2S_DOUT);
  audio.setVolume(currentVolume);
  Serial.println("[OK] I2S 오디오 출력 핀 설정 완료");

  // ⑤ 첫 번째 방송국 자동 재생 시작
  playStation(currentStationIdx);

  // ⑥ 시리얼 도움말 메뉴 출력
  printHelp();
}

// ============================================================
// Loop() - 반복 실행
// ============================================================
void loop() {
  audio.loop();         // I2S 스트리밍 데이터를 계속 디코딩 및 전송 (필수)
  handleSerialInput();  // 시리얼 조작 명령어 감지

  // 와이파이 연결 차단 시 자동 재연결 시도
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\n[경고] WiFi 연결이 끊겼습니다! 재연결을 시도합니다...");
    if (connectWiFi()) {
      Serial.println("[OK] WiFi 재연결 성공! 기존 스트림 재생을 복구합니다.");
      playStation(currentStationIdx);
    }
  }
}

// ============================================================
// WiFi 연결 함수
// ============================================================
bool connectWiFi() {
  Serial.printf("[WiFi] 연결 중: SSID \"%s\"\n", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (++retry > 40) { // 약 20초간 시도
      Serial.println("\n[오류] WiFi 연결 타임아웃!");
      return false;
    }
  }
  Serial.printf("\n[WiFi] 연결 완료! IP: %s (신호 세기: %d dBm)\n", 
                WiFi.localIP().toString().c_str(), WiFi.RSSI());
  return true;
}

// ============================================================
// PSRAM 체크 함수
// ============================================================
void checkPsram() {
  if (psramFound()) {
    Serial.printf("[PSRAM] 감지됨! 크기: %d KB (%.1f MB)\n", 
                  ESP.getPsramSize() / 1024, ESP.getPsramSize() / 1048576.0f);
    Serial.printf("[PSRAM] 사용 가능한 여유 공간: %d KB\n", ESP.getFreePsram() / 1024);
  } else {
    Serial.println("┌─────────────────────────────────────────────┐");
    Serial.println("│ [경고] PSRAM을 감지할 수 없습니다!          │");
    Serial.println("│ HLS(.m3u8)나 높은 비트레이트 스트림 재생 시 │");
    Serial.println("│ 메모리 부족(OOM)으로 재부팅될 수 있습니다.  │");
    Serial.println("│ Arduino IDE -> Tools -> PSRAM -> OPI PSRAM  │");
    Serial.println("│ 설정을 반드시 활성화해 주세요.              │");
    Serial.println("└─────────────────────────────────────────────┘");
  }
  Serial.printf("[RAM] 기본 여유 힙 메모리: %d KB\n", ESP.getFreeHeap() / 1024);
}

// ============================================================
// 방송국 재생 함수
// ============================================================
void playStation(int idx) {
  if (idx < 0 || idx >= NUM_STATIONS) return;
  currentStationIdx = idx;
  isPaused = false;

  Serial.println("\n─────────────────────────────────────────");
  Serial.printf(" 📻 채널 %d 선택: %s\n", idx + 1, stations[idx].name);
  Serial.printf(" 🔗 주소: %s\n", stations[idx].url);
  Serial.println("─────────────────────────────────────────");

  audio.connecttohost(stations[idx].url);
}

// ============================================================
// 도움말 출력 함수
// ============================================================
void printHelp() {
  Serial.println("\n=========================================");
  Serial.println("          [ 인터넷 라디오 명령어 ]");
  Serial.println("  1 ~ 5 : 입력한 번호의 방송국 즉시 재생");
  for (int i = 0; i < NUM_STATIONS; i++) {
    Serial.printf("    %d : %s\n", i + 1, stations[i].name);
  }
  Serial.println("  +     : 볼륨 크게 (최대 21)");
  Serial.println("  -     : 볼륨 작게 (최소 0)");
  Serial.println("  p     : 일시 정지 (Pause)");
  Serial.println("  r     : 재생 재개 (Resume)");
  Serial.println("  s     : 현재 라디오 수신기 상태 확인");
  Serial.println("  h / ? : 이 도움말 메뉴 출력");
  Serial.println("=========================================\n");
}

// ============================================================
// 시리얼 입력 처리 함수
// ============================================================
void handleSerialInput() {
  if (Serial.available()) {
    String input = Serial.readStringUntil('\n');
    input.trim(); // 앞뒤 공백 및 개행 제거
    if (input.length() == 0) return;

    char cmd = input.charAt(0);

    // 1. 채널 선택 (1 ~ 6)
    if (cmd >= '1' && cmd <= '6') {
      int idx = cmd - '1';
      playStation(idx);
    }
    // 2. 볼륨 증가 (+)
    else if (cmd == '+') {
      if (currentVolume < 21) {
        currentVolume++;
        audio.setVolume(currentVolume);
        Serial.printf("[볼륨] 🔊 증가: %d / 21\n", currentVolume);
      } else {
        Serial.println("[볼륨] 🔊 이미 최대 볼륨(21)입니다.");
      }
    }
    // 3. 볼륨 감소 (-)
    else if (cmd == '-') {
      if (currentVolume > 0) {
        currentVolume--;
        audio.setVolume(currentVolume);
        Serial.printf("[볼륨] 🔉 감소: %d / 21\n", currentVolume);
      } else {
        Serial.println("[볼륨] 🔇 이미 최소 볼륨(0, 무음)입니다.");
      }
    }
    // 4. 일시 정지 (p)
    else if (cmd == 'p' || cmd == 'P') {
      if (!isPaused) {
        audio.pauseResume(); // 일시 정지 상태로 전환
        isPaused = true;
        Serial.println("[제어] ⏸️ 일시 정지되었습니다.");
      } else {
        Serial.println("[제어] 이미 일시 정지 중입니다. 'r'을 입력하면 다시 시작됩니다.");
      }
    }
    // 5. 재생 재개 (r)
    else if (cmd == 'r' || cmd == 'R') {
      if (isPaused) {
        audio.pauseResume(); // 재생 재개 상태로 전환
        isPaused = false;
        Serial.println("[제어] ▶️ 재생을 다시 시작합니다.");
      } else {
        Serial.println("[제어] 이미 재생 중입니다.");
      }
    }
    // 6. 상태 출력 (s)
    else if (cmd == 's' || cmd == 'S') {
      Serial.println("\n┌────────── [ 수신기 상태 보고 ] ──────────┐");
      Serial.printf("  현재 채널 : %d번 - %s\n", currentStationIdx + 1, stations[currentStationIdx].name);
      Serial.printf("  스트림 URL : %s\n", stations[currentStationIdx].url);
      Serial.printf("  현재 볼륨 : %d / 21\n", currentVolume);
      Serial.printf("  재생 상태 : %s\n", isPaused ? "일시정지 중 (Pause)" : "재생 중 (Playing)");
      Serial.printf("  WiFi 상태 : %s (IP: %s, RSSI: %d dBm)\n", 
                    WiFi.status() == WL_CONNECTED ? "연결 완료" : "연결 유실", 
                    WiFi.localIP().toString().c_str(), WiFi.RSSI());
      Serial.printf("  PSRAM 잔여: %d KB / 전체: %d KB\n", ESP.getFreePsram() / 1024, ESP.getPsramSize() / 1024);
      Serial.println("└──────────────────────────────────────────┘\n");
    }
    // 7. 도움말 출력 (h 또는 ?)
    else if (cmd == 'h' || cmd == 'H' || cmd == '?') {
      printHelp();
    }
    // 8. 기타 잘못된 입력
    else {
      Serial.printf("[오류] 지원하지 않는 입력입니다: '%s'\n", input.c_str());
      Serial.println("명령어 안내를 보려면 'h' 또는 '?'를 입력하세요.");
    }
  }
}

// ============================================================
// ESP32-audioI2S 라이브러리 이벤트 콜백 함수 정의
// ============================================================

// 디코더 상태 및 상세 라이브러리 정보 출력
void audio_info(const char *info) {
  Serial.printf("[Audio] %s\n", info); 
}

// 방송국 이름 메타데이터 수신 시 호출
void audio_showstation(const char *info) {
  Serial.printf("[방송 정보] 📡 방송국 명칭: %s\n", info);
}

// 스트림 타이틀(노래 정보, 가수 정보 등 ICY 메타데이터) 수신 시 호출
void audio_showstreamtitle(const char *info) {
  Serial.printf("[실시간 노래] 🎵 %s\n", info);
}

// 재생이 끝났을 때 (스트림 연결 해제 등) 호출
void audio_eof_mp3(const char *info) {
  Serial.println("[안내] 스트림 재생이 중단되거나 완료되었습니다. 다시 재생하려면 채널 번호를 입력하세요.");
}
