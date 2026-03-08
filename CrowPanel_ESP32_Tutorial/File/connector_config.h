/*******************************************************************************
 * CrowPanel ESP32 Display - Unified Connector Configuration
 *
 * This header consolidates all hardware connector pin definitions for every
 * CrowPanel ESP32 display variant. Uncomment exactly ONE board define below,
 * then include this file to get the correct pin assignments for:
 *
 *   - Display bus (RGB parallel or SPI)
 *   - Touch controller (GT911 I2C, XPT2046 SPI, or ILI9341/ILI9488 resistive)
 *   - SD Card (SPI)
 *   - I2C GPIO Expander (PCA9557, V3.0 boards only)
 *   - Backlight (PWM)
 *   - UART (Serial)
 *
 * Supported boards:
 *   CROWPANEL_70  - 7.0" 800x480  (RGB bus, GT911 capacitive touch)
 *   CROWPANEL_50  - 5.0" 800x480  (RGB bus, GT911 capacitive touch)
 *   CROWPANEL_43  - 4.3" 480x272  (RGB bus, XPT2046 resistive touch)
 *   CROWPANEL_35  - 3.5" 320x480  (SPI bus, ILI9488, resistive touch)
 *   CROWPANEL_28  - 2.8" 240x320  (SPI bus, ILI9341, resistive touch)
 *   CROWPANEL_24  - 2.4" 240x320  (SPI bus, ILI9341, resistive touch)
 ******************************************************************************/

#ifndef CONNECTOR_CONFIG_H
#define CONNECTOR_CONFIG_H

/*******************************************************************************
 * Step 1: Select your board by uncommenting exactly ONE line below.
 ******************************************************************************/
// #define CROWPANEL_70
// #define CROWPANEL_50
// #define CROWPANEL_43
// #define CROWPANEL_35
// #define CROWPANEL_28
// #define CROWPANEL_24

/*******************************************************************************
 * Validation
 ******************************************************************************/
#if !defined(CROWPANEL_70) && !defined(CROWPANEL_50) && !defined(CROWPANEL_43) && \
    !defined(CROWPANEL_35) && !defined(CROWPANEL_28) && !defined(CROWPANEL_24)
  #error "No CrowPanel board selected! Uncomment exactly one CROWPANEL_xx define."
#endif

/*******************************************************************************
 * Step 2: Enable optional connectors (uncomment to activate)
 ******************************************************************************/
// #define ENABLE_SD_CARD       // Enable SD card SPI connector
// #define ENABLE_PCA9557       // Enable I2C GPIO expander (V3.0 boards, 5.0"/7.0")
// #define ENABLE_WIFI          // Enable WiFi (built-in, no extra pins needed)
// #define ENABLE_BLUETOOTH     // Enable Bluetooth Classic + BLE (built-in)

/*******************************************************************************
 * Display Resolution
 ******************************************************************************/
#if defined(CROWPANEL_70) || defined(CROWPANEL_50)
  #define SCREEN_WIDTH   800
  #define SCREEN_HEIGHT  480
#elif defined(CROWPANEL_43)
  #define SCREEN_WIDTH   480
  #define SCREEN_HEIGHT  272
#elif defined(CROWPANEL_35)
  #define SCREEN_WIDTH   320
  #define SCREEN_HEIGHT  480
#elif defined(CROWPANEL_28)
  #define SCREEN_WIDTH   240
  #define SCREEN_HEIGHT  320
#elif defined(CROWPANEL_24)
  #define SCREEN_WIDTH   240
  #define SCREEN_HEIGHT  320
#endif

/*******************************************************************************
 * Display Bus Type
 ******************************************************************************/
#if defined(CROWPANEL_70) || defined(CROWPANEL_50) || defined(CROWPANEL_43)
  #define DISPLAY_BUS_RGB        // 16-bit RGB565 parallel bus (ESP32-S3)
#else
  #define DISPLAY_BUS_SPI        // SPI bus (ESP32)
#endif

/*******************************************************************************
 * Display Driver
 ******************************************************************************/
#if defined(CROWPANEL_35)
  #define DISPLAY_DRIVER_ILI9488
#elif defined(CROWPANEL_28) || defined(CROWPANEL_24)
  #define DISPLAY_DRIVER_ILI9341
#endif

/*******************************************************************************
 * Touch Controller Type
 ******************************************************************************/
#if defined(CROWPANEL_70) || defined(CROWPANEL_50)
  #define TOUCH_TYPE_GT911       // Capacitive, I2C
#elif defined(CROWPANEL_43)
  #define TOUCH_TYPE_XPT2046    // Resistive, SPI
#elif defined(CROWPANEL_35) || defined(CROWPANEL_28) || defined(CROWPANEL_24)
  #define TOUCH_TYPE_RESISTIVE  // Resistive, shared SPI
#endif

/*******************************************************************************
 * Connector: Display - RGB Parallel Bus (4.3" / 5.0" / 7.0")
 ******************************************************************************/
#ifdef DISPLAY_BUS_RGB

  /* Blue channel (B0-B4) */
  #if defined(CROWPANEL_70)
    #define PIN_DISP_B0    15
    #define PIN_DISP_B1     7
    #define PIN_DISP_B2     6
    #define PIN_DISP_B3     5
    #define PIN_DISP_B4     4
  #else  /* CROWPANEL_50 / CROWPANEL_43 */
    #define PIN_DISP_B0     8
    #define PIN_DISP_B1     3
    #define PIN_DISP_B2    46
    #define PIN_DISP_B3     9
    #define PIN_DISP_B4     1
  #endif

  /* Green channel (G0-G5) */
  #if defined(CROWPANEL_70)
    #define PIN_DISP_G0     9
    #define PIN_DISP_G1    46
    #define PIN_DISP_G2     3
    #define PIN_DISP_G3     8
    #define PIN_DISP_G4    16
    #define PIN_DISP_G5     1
  #else  /* CROWPANEL_50 / CROWPANEL_43 */
    #define PIN_DISP_G0     5
    #define PIN_DISP_G1     6
    #define PIN_DISP_G2     7
    #define PIN_DISP_G3    15
    #define PIN_DISP_G4    16
    #define PIN_DISP_G5     4
  #endif

  /* Red channel (R0-R4) */
  #if defined(CROWPANEL_70)
    #define PIN_DISP_R0    14
    #define PIN_DISP_R1    21
    #define PIN_DISP_R2    47
    #define PIN_DISP_R3    48
    #define PIN_DISP_R4    45
  #else  /* CROWPANEL_50 / CROWPANEL_43 */
    #define PIN_DISP_R0    45
    #define PIN_DISP_R1    48
    #define PIN_DISP_R2    47
    #define PIN_DISP_R3    21
    #define PIN_DISP_R4    14
  #endif

  /* Control signals */
  #define PIN_DISP_HENABLE  40
  #define PIN_DISP_HSYNC    39

  #if defined(CROWPANEL_70) || defined(CROWPANEL_50)
    #define PIN_DISP_VSYNC  41
    #define PIN_DISP_PCLK    0
  #elif defined(CROWPANEL_43)
    #define PIN_DISP_VSYNC  41
    #define PIN_DISP_PCLK   42
  #endif

  /* Pixel clock frequency */
  #if defined(CROWPANEL_43)
    #define DISP_FREQ_WRITE  8000000   // 8 MHz
  #else
    #define DISP_FREQ_WRITE 12000000   // 12 MHz
  #endif

  /* HSYNC timing */
  #if defined(CROWPANEL_70)
    #define DISP_HSYNC_POLARITY     0
    #define DISP_HSYNC_FRONT_PORCH 40
    #define DISP_HSYNC_PULSE_WIDTH 48
    #define DISP_HSYNC_BACK_PORCH  40
  #else  /* CROWPANEL_50 / CROWPANEL_43 */
    #define DISP_HSYNC_POLARITY     0
    #define DISP_HSYNC_FRONT_PORCH  8
    #define DISP_HSYNC_PULSE_WIDTH  4
    #define DISP_HSYNC_BACK_PORCH  43
  #endif

  /* VSYNC timing */
  #if defined(CROWPANEL_70)
    #define DISP_VSYNC_POLARITY     0
    #define DISP_VSYNC_FRONT_PORCH  1
    #define DISP_VSYNC_PULSE_WIDTH 31
    #define DISP_VSYNC_BACK_PORCH  13
  #else  /* CROWPANEL_50 / CROWPANEL_43 */
    #define DISP_VSYNC_POLARITY     0
    #define DISP_VSYNC_FRONT_PORCH  8
    #define DISP_VSYNC_PULSE_WIDTH  4
    #define DISP_VSYNC_BACK_PORCH  12
  #endif

  #define DISP_PCLK_ACTIVE_NEG  1
  #define DISP_DE_IDLE_HIGH     0
  #define DISP_PCLK_IDLE_HIGH   0

#endif /* DISPLAY_BUS_RGB */

/*******************************************************************************
 * Connector: Display - SPI Bus (2.4" / 2.8" / 3.5")
 ******************************************************************************/
#ifdef DISPLAY_BUS_SPI

  #define PIN_DISP_MISO   12
  #define PIN_DISP_MOSI   13
  #define PIN_DISP_SCLK   14
  #define PIN_DISP_CS     15
  #define PIN_DISP_DC      2
  #define PIN_DISP_RST    -1    // Connected to processor reset

  #define DISP_SPI_FREQ   15999999   // ~16 MHz

#endif /* DISPLAY_BUS_SPI */

/*******************************************************************************
 * Connector: Backlight (PWM)
 ******************************************************************************/
#if defined(DISPLAY_BUS_RGB)
  #define PIN_BACKLIGHT     2    // PWM-capable
#elif defined(DISPLAY_BUS_SPI)
  #define PIN_BACKLIGHT    27    // PWM-capable
#endif

#define BACKLIGHT_ON_LEVEL  HIGH

/*******************************************************************************
 * Connector: Touch - GT911 Capacitive (5.0" / 7.0")
 ******************************************************************************/
#ifdef TOUCH_TYPE_GT911

  #define PIN_TOUCH_SDA    19
  #define PIN_TOUCH_SCL    20
  #define TOUCH_I2C_PORT    1    // I2C_NUM_1
  #define TOUCH_I2C_ADDR   0x14
  #define TOUCH_I2C_FREQ   400000   // 400 kHz
  #define TOUCH_X_MIN       0
  #define TOUCH_X_MAX     799
  #define TOUCH_Y_MIN       0
  #define TOUCH_Y_MAX     479

#endif /* TOUCH_TYPE_GT911 */

/*******************************************************************************
 * Connector: Touch - XPT2046 Resistive SPI (4.3")
 ******************************************************************************/
#ifdef TOUCH_TYPE_XPT2046

  #define PIN_TOUCH_SCLK   12
  #define PIN_TOUCH_MOSI   11
  #define PIN_TOUCH_MISO   13
  #define PIN_TOUCH_CS      0
  #define PIN_TOUCH_INT    36
  #define TOUCH_SPI_HOST    2    // SPI2_HOST
  #define TOUCH_SPI_FREQ   1000000   // 1 MHz
  #define TOUCH_X_MIN     100
  #define TOUCH_X_MAX    4000
  #define TOUCH_Y_MIN     100
  #define TOUCH_Y_MAX    4000

#endif /* TOUCH_TYPE_XPT2046 */

/*******************************************************************************
 * Connector: Touch - Resistive via TFT_eSPI (2.4" / 2.8" / 3.5")
 ******************************************************************************/
#ifdef TOUCH_TYPE_RESISTIVE

  #define PIN_TOUCH_CS     33
  #define TOUCH_SPI_FREQ   600000   // 600 kHz

#endif /* TOUCH_TYPE_RESISTIVE */

/*******************************************************************************
 * Connector: SD Card (SPI)
 ******************************************************************************/
#ifdef ENABLE_SD_CARD

  #if defined(DISPLAY_BUS_RGB)
    /* Large displays: dedicated SD SPI pins */
    #define PIN_SD_MOSI    11
    #define PIN_SD_MISO    13
    #define PIN_SD_SCK     12
    #define PIN_SD_CS      10
    #define SD_SPI_FREQ    80000000   // 80 MHz
  #elif defined(DISPLAY_BUS_SPI)
    /* Small displays: shared SPI bus with display */
    #define PIN_SD_MOSI    PIN_DISP_MOSI
    #define PIN_SD_MISO    PIN_DISP_MISO
    #define PIN_SD_SCK     PIN_DISP_SCLK
    #define PIN_SD_CS      10    // Separate CS for SD
    #define SD_SPI_FREQ    40000000   // 40 MHz (lower due to shared bus)
  #endif

#endif /* ENABLE_SD_CARD */

/*******************************************************************************
 * Connector: I2C GPIO Expander - PCA9557 (V3.0 boards, 5.0" / 7.0")
 ******************************************************************************/
#ifdef ENABLE_PCA9557

  #if defined(CROWPANEL_50) || defined(CROWPANEL_70)
    #define PIN_PCA9557_SDA   19    // Shared with touch I2C bus
    #define PIN_PCA9557_SCL   20    // Shared with touch I2C bus
    #define PCA9557_I2C_ADDR  0x18
    #define PCA9557_NUM_CHANNELS  8 // IO0-IO7
  #else
    #warning "PCA9557 is only available on 5.0 and 7.0 inch V3.0 boards"
  #endif

#endif /* ENABLE_PCA9557 */

/*******************************************************************************
 * Connector: UART (Serial)
 ******************************************************************************/
#define SERIAL_BAUD_RATE  9600   // Default baud rate for USB/debug UART

/*******************************************************************************
 * Connector: WiFi (built-in ESP32)
 ******************************************************************************/
#ifdef ENABLE_WIFI

  #define WIFI_AP_DEFAULT_IP     "192.168.4.1"
  #define WIFI_AP_DEFAULT_SUBNET "255.255.255.0"
  #define WIFI_SERVER_PORT       22333

#endif /* ENABLE_WIFI */

#endif /* CONNECTOR_CONFIG_H */
