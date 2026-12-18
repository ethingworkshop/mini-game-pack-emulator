// Mini Game Pack: dual-USB ESP32-S3, Swift LCD-20, four tactile switches.

// Target definition
#define RG_TARGET_NAME             "mini-game-pack"
#define RG_LAUNCHER_START_IN_GAME_LIST 1

// Storage: internal flash VFS (env.py reserves 2 MB in full images)
#define RG_STORAGE_ROOT             "/sd"
#define RG_STORAGE_FLASH_PARTITION  "vfs"

// Audio
#define RG_AUDIO_USE_INT_DAC        0   // 0 = Disable, 1 = GPIO25, 2 = GPIO26, 3 = Both
#define RG_AUDIO_USE_EXT_DAC        0   // Enable only after setting I2S pins below

// Video
#define RG_SCREEN_DRIVER            0   // 0 = ILI9341/ST7789
#define RG_SCREEN_HOST              SPI2_HOST
#define RG_SCREEN_SPEED             SPI_MASTER_FREQ_40M
#define RG_SCREEN_BACKLIGHT         0   // Swift LCD controls its own backlight
#define RG_SCREEN_WIDTH             320
#define RG_SCREEN_HEIGHT            240
#define RG_SCREEN_ROTATE            1
#define RG_SCREEN_VISIBLE_AREA      {0, 0, 0, 0}
#define RG_SCREEN_SAFE_AREA         {0, 0, 0, 0}
// Based on the ST7789 initialization used by the Swift LCD example.
// The display driver sets the address window for each draw.
#define RG_SCREEN_INIT_FULL()                      \
    ILI9341_CMD(0x01); /* Software reset */        \
    rg_usleep(150000);                             \
    ILI9341_CMD(0x11); /* Exit sleep */            \
    rg_usleep(10000);                              \
    ILI9341_CMD(0x3A, 0x55); /* RGB565 */          \
    rg_usleep(10000);                              \
    ILI9341_CMD(0x36, 0x60); /* MX | MV */         \
    ILI9341_CMD(0x21); /* Inversion on */          \
    rg_usleep(10000);                              \
    ILI9341_CMD(0x13); /* Normal display mode */   \
    rg_usleep(10000);                              \
    ILI9341_CMD(0x29); /* Display on */            \
    rg_usleep(10000);


// Input: each switch connects its GPIO to GND when pressed.
// The four identifiers represent physical buttons in the game map and
// Up, Down, Confirm and Back in the Retro-Go interface.
#define RG_WORKSHOP_BUTTON_1        RG_KEY_UP
#define RG_WORKSHOP_BUTTON_2        RG_KEY_DOWN
#define RG_WORKSHOP_BUTTON_3        RG_KEY_A
#define RG_WORKSHOP_BUTTON_4        RG_KEY_B
#define RG_WORKSHOP_MENU_CHORD      (RG_WORKSHOP_BUTTON_1 | RG_WORKSHOP_BUTTON_2 | RG_WORKSHOP_BUTTON_3)
#define RG_RECOVERY_BTN             RG_KEY_MENU
#define RG_GAMEPAD_GPIO_MAP {\
    {RG_WORKSHOP_BUTTON_1, .num = GPIO_NUM_38, .pullup = 1, .level = 0},\
    {RG_WORKSHOP_BUTTON_2, .num = GPIO_NUM_39, .pullup = 1, .level = 0},\
    {RG_WORKSHOP_BUTTON_3, .num = GPIO_NUM_40, .pullup = 1, .level = 0},\
    {RG_WORKSHOP_BUTTON_4, .num = GPIO_NUM_41, .pullup = 1, .level = 0},\
}

// Each row is {Game Boy output, exact physical buttons pressed}.
#define RG_GAMEPAD_GB_MAP {\
    {RG_KEY_LEFT,   RG_WORKSHOP_BUTTON_1},\
    {RG_KEY_RIGHT,  RG_WORKSHOP_BUTTON_2},\
    {RG_KEY_UP,     RG_WORKSHOP_BUTTON_3},\
    {RG_KEY_DOWN,   RG_WORKSHOP_BUTTON_4},\
    {RG_KEY_A,      RG_WORKSHOP_BUTTON_1 | RG_WORKSHOP_BUTTON_2},\
    {RG_KEY_NONE,   RG_WORKSHOP_BUTTON_1 | RG_WORKSHOP_BUTTON_3},\
    {RG_KEY_SELECT, RG_WORKSHOP_BUTTON_1 | RG_WORKSHOP_BUTTON_4},\
    {RG_KEY_START,  RG_WORKSHOP_BUTTON_2 | RG_WORKSHOP_BUTTON_3},\
    {RG_KEY_NONE,   RG_WORKSHOP_BUTTON_2 | RG_WORKSHOP_BUTTON_4},\
    {RG_KEY_B,      RG_WORKSHOP_BUTTON_3 | RG_WORKSHOP_BUTTON_4},\
}

// Battery
#define RG_BATTERY_DRIVER           0 // Set ADC and divider values if fitted


// Status LED
// #define RG_GPIO_LED              GPIO_NUM_NC // Set to a free GPIO if fitted

// Swift LCD SPI connector. Reset and backlight are handled by the module.
#define RG_GPIO_LCD_MISO            GPIO_NUM_NC
#define RG_GPIO_LCD_MOSI            GPIO_NUM_16
#define RG_GPIO_LCD_CLK             GPIO_NUM_17
#define RG_GPIO_LCD_CS              GPIO_NUM_14
#define RG_GPIO_LCD_DC              GPIO_NUM_15

// External I2S DAC
// #define RG_GPIO_SND_I2S_BCK      GPIO_NUM_NC
// #define RG_GPIO_SND_I2S_WS       GPIO_NUM_NC
// #define RG_GPIO_SND_I2S_DATA     GPIO_NUM_NC
// #define RG_GPIO_SND_AMP_ENABLE      18
