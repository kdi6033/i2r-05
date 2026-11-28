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
#define TFT_CS    21   // LCD CS (LCD 3번)
#define TFT_RST   16   // LCD Reset (LCD 4번)
#define TFT_DC    15   // LCD Data/Command (LCD 5번)
#define TFT_MOSI  14   // LCD SDI + 터치 TDI 공유 (LCD 6, 12번)
#define TFT_SCLK  13   // LCD SCK + 터치 TCK 공유 (LCD 7, 10번)
#define TFT_BL    12   // 백라이트 (LCD 8번)
#define TFT_MISO  10   // 터치 TDO (LCD 13번) - 15번에서 02번 핀(GPIO 2)으로 이동
#define TFT_BACKLIGHT_ON HIGH

// 터치 (XPT2046)
#define TOUCH_CS  11   // 터치 CS (LCD 11번) - 14번에서 01번 핀(GPIO 1)으로 이동
#define TOUCH_IRQ  9   // 터치 IRQ (LCD 14번) - 5번에서 04번 핀(GPIO 4)으로 이동

// ----- Section 3: ESP32-S3 SPI -----
// ESP32-S3 아두이노 코어에서의 크래시(재부팅 루프)를 방지하기 위해 
// USE_FSPI_PORT를 선언하여 SPI_PORT가 FSPI 매크로 대신 정수 2로 컴파일되도록 강제합니다.
#define USE_FSPI_PORT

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
