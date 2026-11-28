# AI 챗봇 키트 (i2r-05 + i2r-shield-03, Google Gemini)

i2r-05 보드에 i2r-shield-03(마이크, 스피커)을 끼워 한국어로 말하고 듣는 챗봇을 만드는 예제 모음입니다.
설명과 사진: https://github.com/kdi6033/i2r-05#-4-i2r-shield-03--google-llm-연동-physical-ai-챗봇-

폴더 구조 (i2r-plc, otto와 같음):

| 폴더 | 내용 |
|---|---|
| `examples/` | 예제 원본 (고치지 않음) |
| `my_sketches/` | 내가 만든 프로그램 (git에 올라가지 않음, API 키 넣어도 안전) |
| `docs/` | 설명 문서 (이 파일, [api-limit.md](api-limit.md) 사용량 초과 안내 등) |

사용자는 학생과 초보자입니다. 한국어로 짧고 쉽게 말합니다.
사용자가 챗봇을 자기 마음대로 바꾸고 싶어 하면 **이 파일의 5장 "내 프로그램 만들기"** 를 따릅니다.

## 1. 예제 (`examples/`)

| 폴더 | 하는 일 | 이럴 때 바탕으로 씀 |
|---|---|---|
| step1/ | 음성 인식(STT): 3초 녹음 → Gemini가 글자로 바꿈 | 말한 내용을 글자로만 받고 싶을 때 |
| step2/ | Gemini와 글로 대화 (시리얼 모니터) | 마이크, 스피커 없이 AI 대화만 |
| step3/ | 한국어 음성 출력(TTS): 스피커로 말하기 | 정해진 문장을 소리로 말하기 |
| llm/ | 음성 대화 챗봇 (step1 + step2 + step3) | **성격, 말투, 역할을 바꾼 챗봇** |
| llm_action/ | 음성 대화 + 말로 동작 명령 (FORWARD, BACKWARD) | **말로 LED, 서보, 릴레이 등을 움직이기** |
| radio/ | 인터넷 라디오 | 스트리밍 소리 재생 |
| lvgl/, hmi-i2r/, hmi-i2r-01/ | 3.5" LCD 화면 예제 | 화면 표시, 터치 |

처음이면 step1 → step2 → step3 → llm 순서로 해 봅니다.

## 2. 핀 (i2r-05 + i2r-shield-03)

코드의 `#define` 값이 기준입니다. 예제 맨 위 주석의 핀 설명은 틀린 것이 있으니 믿지 않습니다.

| 부품 | 핀 | 비고 |
|---|---|---|
| 마이크 INMP441 (I2S 입력) | SCK=GPIO 8, SD=GPIO 9, WS=GPIO 10 | `MIC_SCK`, `MIC_SD`, `MIC_WS` |
| 스피커 앰프 MAX98357A (I2S 출력) | BCLK=GPIO 12, LRC=GPIO 11, DOUT=GPIO 13, SD=GPIO 14 | GPIO 14 HIGH = 앰프 켜짐 |
| LED 링 WS2812B 16개 | GPIO 1 | FastLED, GRB |
| 서보 YL, YR, RL, RR | GPIO 4, 5, 6, 7 | Otto 로봇 다리. 동작은 OttoI2R 라이브러리 함수로 (https://raw.githubusercontent.com/kdi6033/otto/main/AGENTS.md) |
| I2C (OLED SH1106, 거리 VL53L0X, 조도 BH1750) | SDA=GPIO 18, SCL=GPIO 17 | |
| 스위치 SW3 | GPIO 16 | 누르면 LOW |
| 확장 J9 / J14 | GPIO 2 / GPIO 47, 38 | 서보, LED, 센서 추가용 |

**GPIO 8~14는 마이크와 스피커가 씁니다.** 새 부품에 이 핀을 쓰지 않습니다.

## 3. 처음 한 번 환경 만들기 (Claude Code)

1. esp32 보드 패키지(3.x)를 설치합니다.
2. 라이브러리: `ESP32-audioI2S-master` (step3, llm, llm_action에 필요). 3.4.5에서 확인했습니다.
   ```
   arduino-cli lib install "ESP32-audioI2S-master@3.4.5"
   ```
3. 컴파일 확인 (각 예제 폴더의 partitions.csv를 씁니다):
   ```
   arduino-cli compile -b "esp32:esp32:esp32s3:FlashSize=16M,PSRAM=opi,CDCOnBoot=cdc,PartitionScheme=custom" examples/step1
   ```
   llm, llm_action은 컴파일에 몇 분 걸립니다. 백그라운드로 실행합니다.
   결과의 "최대 16777216 바이트"는 무시합니다. 실제 프로그램 자리(partitions.csv의 app0)는 6MB이니 그 안이면 됩니다.
4. 업로드는 사용자가 부탁할 때만 합니다. 포트(COM 번호)를 확인하고 `compile` 명령에 `--upload -p COM5`처럼 붙입니다. USB만 꽂으면 자동으로 업로드 모드가 됩니다.
5. 결과는 시리얼 모니터 115200으로 봅니다 (`arduino-cli monitor -p COM5 -c baudrate=115200`).

Arduino IDE라면: ESP32S3 Dev Module, Flash Size 16MB, Partition Scheme Custom, PSRAM OPI PSRAM, USB CDC On Boot Enabled.

## 4. 올리기 전에 꼭 할 것

Wi-Fi와 API 키는 **프로그램을 만들 때(컴파일 전에)** 한 번 묻습니다. 환경 만들기(3장)에서는 묻지 않습니다.

- **Wi-Fi**: 예제는 `"i2r"` / `"00000000"` 입니다. 사용자에게 Wi-Fi 이름과 비밀번호를 물어 바꿉니다. 2.4GHz만 됩니다.
- **Gemini API 키**: `"여기에_API_키_입력"`을 사용자의 키로 바꿉니다. 키가 없으면 https://aistudio.google.com 에서 무료로 받는 방법을 알려 줍니다.
  - **키가 들어간 파일은 절대 git commit, push 하지 않습니다.** 키가 공개되면 남이 쓸 수 있습니다.
  - 키를 채팅에 적어 달라고 하지 말고, 사용자가 직접 파일에 붙여 넣게 해도 됩니다.
- 429 오류(사용량 초과)와 주변 소음 때문에 저절로 녹음되는 문제는 [docs/api-limit.md](api-limit.md)를 봅니다. Gemini를 쓰는 예제(step1, step2, llm, llm_action)는 429, 503 오류를 모두 같은 방식(3번 재시도, 같은 안내 문구)으로 처리합니다.

## 5. 내 프로그램 만들기 (사용자가 원하는 대로 바꾸기)

### 5.1 순서

1. 1장 표에서 바탕 예제를 고릅니다. 애매하면 대화만 바꾸는 것은 `llm`, 무엇을 움직이는 것은 `llm_action`.
2. **`i2r-05/my_sketches/<새 이름>/`** 폴더를 만들고, 바탕 예제의 **`.ino`와 `partitions.csv` 두 파일만** 복사합니다. `.ino` 이름은 폴더 이름과 같게 바꿉니다 (예: `my_sketches/english_teacher/english_teacher.ino`).
   - 예제 폴더(`examples/` 의 step1, llm 등)는 고치지 않습니다. 고치면 "최신으로 업데이트"가 막힙니다.
   - `my_sketches/`는 `.gitignore`에 있어서 git에 올라가지 않습니다. API 키를 넣어도 안전합니다.
   - 파일을 고칠 때 줄바꿈 형식(CRLF/LF)을 원래대로 둡니다.
3. 바탕 예제를 **처음부터 끝까지 읽고**, 녹음 → STT → LLM → TTS 흐름과 함수 구조는 그대로 둔 채 필요한 곳만 바꿉니다 (5.2).
4. Wi-Fi, API 키를 넣고(4장) 컴파일합니다. llm 계열은 몇 분 걸리니 **백그라운드로** 실행합니다. 성공하면 사용자에게 업로드할지 묻습니다.
5. 끝나면 무엇을 바꿨는지 짧게 알려 주고, 다음에 말해 볼 문장 하나를 보여 줍니다.
   예: "대답을 조금 더 길게, 예문도 하나 알려 주게 해 줘", "SW3 누르면 대화 기록을 지우게 해 줘"

### 5.2 어디를 고치나 (llm.ino, llm_action.ino)

| 하고 싶은 것 | 고칠 곳 |
|---|---|
| 챗봇 성격, 말투, 역할 (선생님, 친구, 영어 회화 상대, 사투리 등) | `geminiLLM()` 안의 `system_instruction` 문장 |
| 대답 길이 | 같은 `system_instruction`의 "2~3문장 이내" |
| 말로 동작시키기 (LED 켜, 춤 춰, 불 꺼 등) | `llm_action`의 `system_instruction`에 action 이름을 더하고, `loop()`의 `if (action == "FORWARD")` 처럼 분기를 더한 뒤 동작 함수를 만듦 |
| 대화 기억 길이 | `MAX_HISTORY` (기본 10턴) |
| 너무 예민하게 녹음됨 / 말해도 반응 없음 | `VAD_THRESHOLD`(올리면 둔감), `SILENCE_THRESHOLD`, `SILENCE_DURATION_MS` |
| 최대 녹음 시간 | `MAX_REC_SECONDS` |
| 음성 출력 언어 (영어 등) | `startTTS()` 안의 주소 `tl=ko` 를 `tl=en` 처럼 |
| 알아듣는 언어 (영어로 말해도 받아 적기) | `geminiSTT()` 안의 "이 오디오의 한국어 내용을 텍스트로만 출력해줘" 문장 |
| 오류 때 나오는 안내 음성 | `startTTS()` 안의 `ttsText = "잘 들리지 않았습니다..."` 등 4문장 |
| Gemini 모델 | `GEMINI_MODEL_STT`, `GEMINI_MODEL_LLM` |

**언어를 바꿀 때 (영어 회화 등)**: TTS는 `tl=` 한 언어 목소리로 대답 전체를 읽습니다. 한국어와 영어를 섞어 대답하면 한쪽이 어색하게 들립니다.
대답 언어를 하나로 정해 `system_instruction`에 적고, `tl=`, STT 문장, 오류 안내 음성 4문장을 모두 그 언어에 맞춥니다.

- `system_instruction` 문장은 C 문자열 안의 JSON입니다. 큰따옴표는 `\\\"` 로 써야 합니다. llm_action에 있는 모양을 그대로 따라 씁니다.
- 대화 기록과 사용자 말은 `jsonEscape()`를 거쳐 JSON에 들어갑니다. 요청 JSON에 새 글자를 넣는 코드를 만들면 같은 함수를 씁니다.
- 동작을 더할 때는 2장 핀 표에서 비어 있는 핀(GPIO 1, 2, 16, 47, 38, I2C)을 쓰고, 무엇이 연결되어 있는지 사용자에게 먼저 묻습니다.
- Gemini 무료 키는 분당 요청 수가 적습니다. 반복해서 API를 부르는 코드를 만들지 않습니다.
