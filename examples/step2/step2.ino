// ============================================================
// step2.ino - 구글 AI(Gemini) 텍스트 대화 기초 예제
//
// 목적: 구글 AI에게 "문자"로 질문을 보내고 "문자"로 답변을 받습니다.
// 학생들이 원리를 쉽게 이해할 수 있도록 가장 단순하게 작성되었습니다.
// 예상질문
// 넌 지금부터 똑똑한 강아지야. 멍멍체로 아두이노가 뭔지 한 문장으로 설명해 줄래
// 바구니에 사과가 3개 있었어. 내가 1개를 먹고, 친구가 2개를 더 줬어. 지금
// 사과는 몇 개일까? 우주에 대해 아무것도 모르는 10살 꼬마에게 '블랙홀'이 뭔지
// 딱 한 문장으로 아주 쉽게 설명해 줘.
// ============================================================

#include <NetworkClientSecure.h>
#include <WiFi.h>

// ── 1. 와이파이 및 API 설정 (학생들이 수정할 부분) ─────────
const char *ssid = "i2r";
const char *password = "00000000";
const char *gemini_api_key =
  "여기에_API_키_입력"; // 무료 발급받은 키

// ── 2. 초기 설정 (보드를 켜면 한 번만 실행됨) ────────────────
void setup() {
  Serial.begin(115200);
  delay(1000); // 시리얼 모니터 켜질 시간 기다림

  // 와이파이 연결 시작
  Serial.println("\n[1단계] 와이파이 연결 중...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ 와이파이 연결 성공!");

  Serial.println("\n=======================================================");
  Serial.println("  채팅 준비 완료! 질문을 입력하고 [엔터]를 치세요.");
  Serial.println("=======================================================\n");
}

void loop() {
  // 시리얼 모니터에서 문자가 들어왔는지 확인합니다.
  if (Serial.available()) {
    // 엔터(줄바꿈)가 들어올 때까지 글자를 모두 읽습니다.
    String input = Serial.readStringUntil('\n');
    input.trim(); // 앞뒤 공백이나 불필요한 엔터 기호 제거

    // 내용이 1글자 이상이면 구글 AI에게 전송합니다.
    if (input.length() > 0) {
      askGoogleAI(input); // 질문 전송!

      Serial.println(
          "\n=======================================================");
      Serial.println(
          "  질문이 더 있나요? 언제든 다시 입력하고 [엔터]를 치세요!");
      Serial.println(
          "=======================================================\n");
    }
  }
}

// ── 3. 구글 AI에게 질문하기 (오류면 최대 3번 다시 시도) ────────
// 429(사용량 초과), 503(서버 혼잡)은 llm, llm_action과 같은 방식으로 처리합니다.
// 안내: docs/api-limit.md
#define API_RETRY_COUNT 3

void askGoogleAI(String question) {
  String result;
  for (int attempt = 1; attempt <= API_RETRY_COUNT; attempt++) {
    result = askGoogleAIOnce(question);
    if (result == "OK")
      return;
    bool busy = (result == "[할당량 초과]" || result == "[서버 과부하]");
    if (!busy && !result.startsWith("[오류]"))
      break; // 다시 해도 안 되는 오류
    if (attempt < API_RETRY_COUNT) {
      int waitMs = busy ? 3000 : 1500;
      Serial.printf("⏳ %s %dms 후 다시 시도 (%d/%d)...\n", result.c_str(), waitMs,
                    attempt, API_RETRY_COUNT);
      delay(waitMs);
    }
  }

  // 오류 안내 (llm, llm_action이 소리로 말하는 문구와 같음)
  Serial.println();
  if (result == "[할당량 초과]")
    Serial.println("❌ API 사용량이 초과되었습니다. 잠시 후에 다시 대화해 주세요.");
  else if (result == "[서버 과부하]")
    Serial.println("❌ 서버가 혼잡합니다. 잠시 후에 다시 시도해 주세요.");
  else
    Serial.println("❌ 죄송합니다. 오류가 발생하여 응답을 받을 수 없습니다.");
}

// ── 4. 구글 AI에게 한 번 질문하고 답변 받는 함수 ──────────────
// 성공하면 "OK", 실패하면 [할당량 초과], [서버 과부하], [응답 실패], [오류] 를 돌려줍니다.
String askGoogleAIOnce(String question) {
  Serial.println("\n[2단계] 구글 AI에게 질문 전송 중...");
  Serial.println("나의 질문: " + question);

  // 보안 통신(HTTPS)을 위한 클라이언트 생성
  NetworkClientSecure client;
  client.setInsecure(); // 인증서 검사 생략 (가장 간단하고 빠른 방법)

  // 구글 서버에 접속 (포트 443은 HTTPS 기본 포트입니다)
  if (!client.connect("generativelanguage.googleapis.com", 443)) {
    Serial.println("❌ 구글 서버 접속 실패!");
    return "[오류]";
  }

  // JSON 오류 방지를 위해 입력된 질문 안의 따옴표(")를 작은따옴표(')로
  // 바꿔줍니다.
  question.replace("\"", "'");

  // 구글 서버에 보낼 데이터(JSON) 만들기 (규칙에 맞게 포장하는 과정)
  String payload =
      "{\"contents\": [{\"parts\": [{\"text\": \"" + question + "\"}]}]}";

  // HTTP POST 요청 보내기 (편지봉투에 주소 적어서 보내기)
  String url = String("/v1beta/models/gemini-2.5-flash:generateContent?key=") +
               gemini_api_key;

  client.println("POST " + url + " HTTP/1.1");
  client.println("Host: generativelanguage.googleapis.com");
  client.println("Content-Type: application/json");
  client.print("Content-Length: ");
  client.println(payload.length());
  client.println();      // 빈 줄 하나 넣기 (통신 규칙입니다)
  client.print(payload); // 진짜 데이터(우리가 만든 질문) 보내기

  // 구글 서버의 답변 기다리기
  Serial.println("\n[3단계] 구글 AI가 생각하는 중...");

  // 서버가 보내주는 헤더(우편물 겉표지)는 그냥 읽어서 버립니다.
  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r")
      break; // 빈 줄이 나오면 헤더 끝, 본문 시작!
  }

  // 진짜 답변(본문) 읽기
  String response = "";
  while (client.available()) {
    response += (char)client.read();
  }

  // 통신 끝! 전화 끊기
  client.stop();

  // 구글이 오류를 보냈는지 먼저 확인합니다.
  if (response.indexOf("\"error\"") >= 0) {
    if (response.indexOf("RESOURCE_EXHAUSTED") >= 0 || response.indexOf("429") >= 0)
      return "[할당량 초과]";
    if (response.indexOf("UNAVAILABLE") >= 0 || response.indexOf("503") >= 0)
      return "[서버 과부하]";
  }

  // ── 5. 받은 답변에서 필요한 '글자'만 쏙 뽑아내기 (파싱) ──────
  // 구글은 복잡한 괄호 형태(JSON)로 답변을 줍니다. 우리는 거기서 "text": 옆에
  // 있는 글자만 찾습니다.
  int textStartIndex = response.indexOf("\"text\": \"");

  if (textStartIndex > 0) {
    textStartIndex += 9; // "\"text\": \"" 글자 수만큼 뒤로 점프
    int textEndIndex = response.indexOf("\"", textStartIndex);

    // 시작점부터 끝점까지 글자만 잘라내기
    String finalAnswer = response.substring(textStartIndex, textEndIndex);

    // 줄바꿈 기호(\n)를 보기 좋게 진짜 줄바꿈으로 바꾸기
    finalAnswer.replace("\\n", "\n");

    Serial.println("\n🎉 [AI의 답변] 🎉");
    Serial.println("--------------------------------------------------");
    Serial.println(finalAnswer);
    Serial.println("--------------------------------------------------");
    return "OK";
  }

  // 만약 에러가 났다면 구글이 보낸 원본 메시지를 보여줍니다.
  Serial.println("\n❌ 답변을 찾을 수 없습니다. 구글 서버 메시지:");
  Serial.println(response);
  return "[응답 실패]";
}
