#include <lvgl.h>
#include <TFT_eSPI.h>
#include "NotoSansKR_20.h"  // 생성한 한글 포함 폰트

static const uint16_t screenWidth  = 480;
static const uint16_t screenHeight = 320;

/* LVGL v9 디스플레이 버퍼 설정 (1/10 크기, 16비트 색상 기준 바이트 수) */
#define DRAW_BUF_SIZE (screenWidth * screenHeight / 10 * 2)
uint32_t draw_buf[DRAW_BUF_SIZE / 4];

TFT_eSPI tft = TFT_eSPI();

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

/* LVGL 틱 소스 함수 */
static uint32_t my_tick(void) {
  return millis();
}

void setup() {
  Serial.begin(115200);

  // TFT 초기화
  tft.begin();
  tft.setRotation(3);  // 가로 방향 (480x320)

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

  // 안녕 라벨 생성 (LVGL v9은 lv_scr_act() 대신 lv_screen_active() 사용)
  lv_obj_t* label = lv_label_create(lv_screen_active());
  lv_obj_set_style_text_font(label, &NotoSansKR_20, LV_PART_MAIN);  // 폰트 지정
  lv_label_set_text(label, "Hello 안녕");  // 테스트
  lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
}

void loop() {
  lv_timer_handler();  // LVGL 내부 작업 처리
  delay(5);
}
