#include <lvgl.h>
#include <TFT_eSPI.h>
#include "lv_qrcode.hpp"
#include "qrcodegen.hpp"

TFT_eSPI tft = TFT_eSPI();
static const uint16_t screenWidth  = 128;
static const uint16_t screenHeight = 128;
const int qr_size = 128;  // ← 반드시 const로!

static lv_disp_draw_buf_t draw_buf;
// 줄인 버퍼 크기 (128x128 기준)
static lv_color_t buf[LV_CANVAS_BUF_SIZE_TRUE_COLOR(qr_size, qr_size)];

void my_disp_flush(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p) {
  uint32_t w = area->x2 - area->x1 + 1;
  uint32_t h = area->y2 - area->y1 + 1;

  tft.startWrite();
  tft.setAddrWindow(area->x1, area->y1, w, h);
  tft.pushColors((uint16_t *)&color_p->full, w * h, true);
  tft.endWrite();
  lv_disp_flush_ready(disp);
}

void setup() {
  Serial.begin(115200);
  delay(100);
  tft.begin();
  tft.setRotation(1);

  lv_init();
  lv_disp_draw_buf_init(&draw_buf, buf, nullptr, sizeof(buf) / sizeof(lv_color_t));

  static lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = screenWidth;
  disp_drv.ver_res = screenHeight;
  disp_drv.flush_cb = my_disp_flush;
  disp_drv.draw_buf = &draw_buf;
  lv_disp_drv_register(&disp_drv);

  // 최적화를 위해 QR 코드 사이즈 축소
  const char *qr_text = "https://play.google.com/store/apps/details?id=io.ionic.i2rReactIoT";
  

  lv_obj_t *qr = lv_qrcode_create(lv_scr_act(), qr_size, lv_color_black(), lv_color_white());
  if (lv_qrcode_update(qr, qr_text, strlen(qr_text)) != LV_RES_OK) {
    Serial.println("❌ QR 코드 생성 실패");
  } else {
    lv_obj_center(qr);
    Serial.println("✅ QR 코드 생성 성공");
  }
}

void loop() {
  lv_timer_handler();
  delay(5);
}