# AI 챗봇 키트 (i2r-05 + i2r-shield-03, Google Gemini)

i2r-05 보드에 i2r-shield-03(마이크, 스피커)을 끼워 한국어로 말하고 듣는 챗봇을 만드는 예제 모음입니다.
설명과 사진: https://github.com/kdi6033/i2r-05#-4-i2r-shield-03--google-llm-연동-physical-ai-챗봇-

사용자는 학생과 초보자입니다. 한국어로 짧고 쉽게 말합니다.

## 1. 예제 순서

| 폴더 | 하는 일 |
|---|---|
| step1/ | 음성 인식(STT): 3초 녹음 → Gemini가 글자로 바꿈 |
| step2/ | Gemini와 글로 대화 (시리얼 모니터) |
| step3/ | 한국어 음성 출력(TTS): 스피커로 말하기 |
| llm/ | 음성 대화 챗봇 (step1 + step2 + step3) |
| llm_action/ | 챗봇 + 말로 동작 제어 |
| radio/, lvgl/, hmi-i2r/, hmi-i2r-01/ | 인터넷 라디오, LCD 화면 예제 |

처음이면 step1 → step2 → step3 → llm 순서로 해 봅니다.

## 2. 핀 (i2r-shield-03)

| 부품 | 핀 |
|---|---|
| 마이크 INMP441 | SD=GPIO 8, SCK=GPIO 9, WS=GPIO 10 |
| 스피커 앰프 MAX98357A | BCLK=GPIO 12, LRC=GPIO 11, DOUT=GPIO 13, SD(켜기)=GPIO 14 |

## 3. 처음 한 번 환경 만들기 (Claude Code)

1. esp32 보드 패키지(3.x)를 설치합니다.
2. 라이브러리: `ESP32-audioI2S-master` (step3, llm에 필요). 3.4.5에서 확인했습니다.
   ```
   arduino-cli lib install "ESP32-audioI2S-master@3.4.5"
   ```
3. 컴파일 보드 설정 (각 예제 폴더의 partitions.csv를 씁니다):
   ```
   arduino-cli compile -b "esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,CDCOnBoot=cdc,PartitionScheme=custom" step1
   ```
   Arduino IDE라면: ESP32S3 Dev Module, Flash Size 16MB, Partition Scheme Custom, PSRAM OPI PSRAM, USB CDC On Boot Enabled.

## 4. 올리기 전에 꼭 할 것

- **Wi-Fi**: 예제는 `"i2r"` / `"00000000"` 입니다. 사용자에게 Wi-Fi 이름과 비밀번호를 물어 바꿉니다.
- **Gemini API 키**: `"여기에_API_키_입력"`을 사용자의 키로 바꿉니다. 키가 없으면 https://aistudio.google.com 에서 무료로 받는 방법을 알려 줍니다.
  - 키를 넣은 파일은 **이 폴더에서 고치지 말고** 작업 폴더의 `my_sketches/` 에 복사해서 고칩니다.
  - **키가 들어간 파일은 절대 git commit, push 하지 않습니다.** 키가 공개되면 남이 쓸 수 있습니다.
- 429 오류(사용량 초과)와 주변 소음 때문에 저절로 녹음되는 문제는 [llm/README_STUDENT.md](llm/README_STUDENT.md)를 봅니다.
