// TFT_eSPI User_Setup - CrowPanel 3.5" IPS ILI9488 (ESP32-S3 i2r-06)
// 핀 연결 가이드: lcd_github.md 참조

#define USER_SETUP_INFO "CrowPanel 3.5 ILI9488 ESP32-S3"

// ----- Section 1: Driver -----
#define ILI9488_DRIVER

// 3.5" 320x480 (portrait)
#define TFT_WIDTH  320
#define TFT_HEIGHT 480

// IPS 패널 색 반전
//#define TFT_INVERSION_OFF
#define TFT_INVERSION_ON

// ----- Section 2: Pins (Commercial PCB Layout) -----
#define TFT_CS    8    // LCD CS (LCD 3번)
#define TFT_RST   9    // LCD Reset (LCD 4번)
#define TFT_DC    10   // LCD Data/Command (LCD 5번)
#define TFT_MOSI  11   // LCD SDI + 터치 TDI 공유 (LCD 6, 12번)
#define TFT_SCLK  12   // LCD SCK + 터치 TCK 공유 (LCD 7, 10번)
#define TFT_BL    13   // 백라이트 (LCD 8번)
#define TFT_MISO  15   // 터치 TDO (LCD 13번)
#define TFT_BACKLIGHT_ON HIGH

// 터치 (XPT2046)
#define TOUCH_CS  14   // 터치 CS (LCD 11번)
#define TOUCH_IRQ  16   // 터치 IRQ (LCD 14번)

// ----- Section 3: ESP32-S3 SPI -----
// ESP32-S3에서는 SPI1(1번)을 내부 플래시용으로 사용하여 직접 접근 시 크래시가 발생하므로, 
// TFT_SPI_PORT를 정의하지 않거나 SPI2(FSPI, 기본값)로 설정해야 합니다.
// #define TFT_SPI_PORT 2

// ----- Section 4: SPI speed -----
#define SPI_FREQUENCY       20000000
#define SPI_READ_FREQUENCY  16000000
#define SPI_TOUCH_FREQUENCY  2500000

// ----- Section 5: Fonts -----
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
#define LOAD_GFXFF
#define SMOOTH_FONT
