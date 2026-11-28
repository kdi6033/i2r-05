#include <lvgl.h>
#include <TFT_eSPI.h>
#include "NotoSansKR_20.h"  // 한글 폰트 포함

/* 디스플레이 해상도 */
static const uint16_t screenWidth  = 480;
static const uint16_t screenHeight = 320;

/* CrowPanel 3.5인치 터치 보정 데이터 */
uint16_t calData[5] = { 192, 3590, 335, 3362, 1 };

/* LVGL v9 디스플레이 버퍼 설정 (1/10 크기, 16비트 색상 기준 바이트 수) */
#define DRAW_BUF_SIZE (screenWidth * screenHeight / 10 * 2)
uint32_t draw_buf[DRAW_BUF_SIZE / 4];

TFT_eSPI tft = TFT_eSPI();  // TFT 객체

/* 전역 UI 객체 변수 및 릴레이 상태 변수 */
lv_obj_t *btn;
lv_obj_t *btn_label;
bool relayState = false;  // false = 꺼짐(OFF), true = 켜짐(ON)

/* 화면 갱신 함수 (LVGL v9 규격) */
void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
  uint32_t w = area->x2 - area->x1 + 1;
  uint32_t h = area->y2 - area->y1 + 1;

  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.pushColors((uint16_t *)px_map, w * h, true);
  tft.endWrite();

  lv_display_flush_ready(disp);
}

/* 터치 입력 판독 함수 (LVGL v9 규격) */
uint16_t touchX, touchY;
void my_touchpad_read(lv_indev_t *indev, lv_indev_data_t *data) {
  bool touched = tft.getTouch(&touchX, &touchY, 600);
  if (!touched) {
    data->state = LV_INDEV_STATE_RELEASED;
  } else {
    data->state = LV_INDEV_STATE_PRESSED;
    data->point.x = touchX;
    data->point.y = touchY;

    // 디버깅을 위해 터치 위치 출력
    Serial.print("Touch X: ");
    Serial.print(touchX);
    Serial.print(" Y: ");
    Serial.println(touchY);
  }
}

/* 버튼 토글 이벤트 핸들러 */
void btn_event_handler(lv_event_t *e) {
  relayState = !relayState; // 상태 토글

  if (relayState) {
    // 켜짐(ON) 상태로 설정
    lv_label_set_text(btn_label, "1번꺼");
    // 버튼 색상을 연두색(Light Green)으로 변경
    lv_obj_set_style_bg_color(btn, lv_color_hex(0x8DE550), LV_PART_MAIN);
    // 릴레이 켜기 시리얼 명령 출력
    Serial.println("{\"c\":\"so\",\"m\":\"D4:8C:49:50:46:F4\",\"n\":1,\"v\":1}");
  } else {
    // 꺼짐(OFF) 상태로 설정
    lv_label_set_text(btn_label, "1번켜");
    // 버튼 색상을 펌프킨 주황색(Pumpkin Orange)으로 변경
    lv_obj_set_style_bg_color(btn, lv_color_hex(0xFF7518), LV_PART_MAIN);
    // 릴레이 끄기 시리얼 명령 출력
    Serial.println("{\"c\":\"so\",\"m\":\"D4:8C:49:50:46:F4\",\"n\":1,\"v\":0}");
  }
}

/* LVGL 틱 소스 함수 */
static uint32_t my_tick(void) {
  return millis();
}

void setup() {
  Serial.begin(115200);

  // TFT 및 터치 초기화
  tft.begin();
  tft.setRotation(1);   // 가로 방향 설정
  tft.setTouch(calData); // 터치 보정 데이터 설정

  // 백라이트 켜기 (User_Setup.h의 TFT_BL 핀 사용)
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, TFT_BACKLIGHT_ON);

  // LVGL 초기화 및 틱 소스 등록
  lv_init();
  lv_tick_set_cb(my_tick);

  // 디스플레이 생성 및 설정 (LVGL v9 규격)
  lv_display_t * disp = lv_display_create(screenWidth, screenHeight);
  lv_display_set_flush_cb(disp, my_disp_flush);
  lv_display_set_buffers(disp, draw_buf, NULL, sizeof(draw_buf), LV_DISPLAY_RENDER_MODE_PARTIAL);

  // 터치 입력 장치 생성 및 등록 (LVGL v9 규격)
  lv_indev_t * indev = lv_indev_create();
  lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
  lv_indev_set_read_cb(indev, my_touchpad_read);

  // 토글 버튼 생성 (기존 크기의 2배인 가로 240, 세로 90으로 설정)
  btn = lv_button_create(lv_screen_active());
  lv_obj_set_size(btn, 240, 90);
  lv_obj_align(btn, LV_ALIGN_CENTER, 0, 0); // 중앙에 위치
  lv_obj_add_event_cb(btn, btn_event_handler, LV_EVENT_CLICKED, NULL);

  // 초기 상태(OFF 상태)의 버튼 색상을 펌프킨 주황색(Pumpkin Orange)으로 설정
  lv_obj_set_style_bg_color(btn, lv_color_hex(0xFF7518), LV_PART_MAIN);

  // 버튼 내부 텍스트 라벨 생성
  btn_label = lv_label_create(btn);
  lv_obj_set_style_text_font(btn_label, &NotoSansKR_20, LV_PART_MAIN);
  lv_label_set_text(btn_label, "1번켜"); // 초기 상태 텍스트
  lv_obj_center(btn_label);
}

void loop() {
  lv_timer_handler();  // LVGL 내부 작업 처리
  delay(5);
}
