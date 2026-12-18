#include "wokwi-api.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum {
  WIDTH = 320,
  HEIGHT = 240,
  SWRESET = 0x01,
  SLPIN = 0x10,
  SLPOUT = 0x11,
  DISPOFF = 0x28,
  DISPON = 0x29,
  CASET = 0x2a,
  RASET = 0x2b,
  RAMWR = 0x2c,
  MADCTL = 0x36,
  COLMOD = 0x3a,
  RAMWRC = 0x3c,
  MADCTL_BGR = 0x08,
  MADCTL_MV = 0x20,
  MADCTL_MX = 0x40,
  MADCTL_MY = 0x80,
};

typedef struct {
  pin_t cs, dc;
  spi_dev_t spi;
  buffer_t framebuffer;
  uint8_t rx[4096];
  uint8_t command, args[4], args_used;
  uint8_t madctl, colmod, pixel_high;
  bool have_pixel_high, asleep, display_on;
  uint16_t col_start, col_end, row_start, row_end, col, row;
  uint16_t min_x, min_y, max_x, max_y;
  uint8_t pixels[HEIGHT][WIDTH][4];
} lcd_t;

static bool is_visible(const lcd_t *lcd) {
  return lcd->display_on && !lcd->asleep;
}

static void reset_dirty(lcd_t *lcd) {
  lcd->min_x = WIDTH;
  lcd->min_y = HEIGHT;
  lcd->max_x = lcd->max_y = 0;
}

static void refresh(lcd_t *lcd) {
  if (is_visible(lcd)) {
    buffer_write(lcd->framebuffer, 0, &lcd->pixels[0][0][0], sizeof(lcd->pixels));
  } else {
    uint8_t black[WIDTH][4] = {0};
    for (uint16_t x = 0; x < WIDTH; ++x) {
      black[x][3] = 255;
    }
    for (uint16_t y = 0; y < HEIGHT; ++y) {
      buffer_write(lcd->framebuffer, y * sizeof(black), &black[0][0], sizeof(black));
    }
  }
}

static void reset(lcd_t *lcd) {
  lcd->command = lcd->args_used = lcd->madctl = lcd->colmod = 0;
  lcd->have_pixel_high = false;
  lcd->asleep = true;
  lcd->display_on = false;
  lcd->col = lcd->row = lcd->col_start = lcd->row_start = 0;
  lcd->col_end = HEIGHT - 1;
  lcd->row_end = WIDTH - 1;
  memset(lcd->pixels, 0, sizeof(lcd->pixels));
  for (uint16_t y = 0; y < HEIGHT; ++y) {
    for (uint16_t x = 0; x < WIDTH; ++x) {
      lcd->pixels[y][x][3] = 255;
    }
  }
  reset_dirty(lcd);
  refresh(lcd);
}

static void receive_command(lcd_t *lcd, uint8_t command) {
  bool visible = is_visible(lcd);
  lcd->command = command;
  lcd->args_used = 0;
  lcd->have_pixel_high = false;

  switch (command) {
    case SWRESET:
      reset(lcd);
      return;
    case SLPIN:
      lcd->asleep = true;
      break;
    case SLPOUT:
      lcd->asleep = false;
      break;
    case DISPOFF:
      lcd->display_on = false;
      break;
    case DISPON:
      lcd->display_on = true;
      break;
    case RAMWR:
      lcd->col = lcd->col_start;
      lcd->row = lcd->row_start;
      break;
  }
  if (visible != is_visible(lcd)) {
    refresh(lcd);
  }
}

static void receive_pixel(lcd_t *lcd, uint16_t color) {
  // Resolve MADCTL in the native portrait panel, then mount it in landscape.
  uint16_t panel_x = lcd->col;
  uint16_t panel_y = lcd->row;
  if (lcd->madctl & MADCTL_MV) {
    panel_x = lcd->row;
    panel_y = lcd->col;
  }
  if (panel_x < HEIGHT && panel_y < WIDTH) {
    uint16_t x = (lcd->madctl & MADCTL_MY) ? WIDTH - 1 - panel_y : panel_y;
    uint16_t y = (lcd->madctl & MADCTL_MX) ? panel_x : HEIGHT - 1 - panel_x;
    uint8_t red = (color >> 11) & 31;
    uint8_t green = (color >> 5) & 63;
    uint8_t blue = color & 31;
    uint8_t *pixel = lcd->pixels[y][x];
    if (lcd->madctl & MADCTL_BGR) {
      uint8_t original_red = red;
      red = blue;
      blue = original_red;
    }
    pixel[0] = (red << 3) | (red >> 2);
    pixel[1] = (green << 2) | (green >> 4);
    pixel[2] = (blue << 3) | (blue >> 2);
    if (x < lcd->min_x) lcd->min_x = x;
    if (y < lcd->min_y) lcd->min_y = y;
    if (x > lcd->max_x) lcd->max_x = x;
    if (y > lcd->max_y) lcd->max_y = y;
  }

  if (lcd->col >= lcd->col_end) {
    lcd->col = lcd->col_start;
    lcd->row = lcd->row >= lcd->row_end ? lcd->row_start : lcd->row + 1;
  } else {
    ++lcd->col;
  }
}

static void receive_data(lcd_t *lcd, uint8_t byte) {
  switch (lcd->command) {
    case CASET:
    case RASET:
      if (lcd->args_used < sizeof(lcd->args)) {
        lcd->args[lcd->args_used++] = byte;
        if (lcd->args_used == sizeof(lcd->args)) {
          uint16_t start = (lcd->args[0] << 8) | lcd->args[1];
          uint16_t end = (lcd->args[2] << 8) | lcd->args[3];
          if (lcd->command == CASET) {
            lcd->col_start = start;
            lcd->col_end = end;
          } else {
            lcd->row_start = start;
            lcd->row_end = end;
          }
        }
      }
      break;
    case MADCTL:
      lcd->madctl = byte;
      break;
    case COLMOD:
      lcd->colmod = byte;
      break;
    case RAMWR:
    case RAMWRC:
      if ((lcd->colmod & 7) == 5) {
        if (lcd->have_pixel_high) {
          receive_pixel(lcd, (lcd->pixel_high << 8) | byte);
        } else {
          lcd->pixel_high = byte;
        }
        lcd->have_pixel_high = !lcd->have_pixel_high;
      }
      break;
  }
}

static void spi_done(void *user_data, uint8_t *buffer, uint32_t count) {
  lcd_t *lcd = user_data;
  if (pin_read(lcd->dc) == HIGH) {
    reset_dirty(lcd);
    for (uint32_t i = 0; i < count; ++i) {
      receive_data(lcd, buffer[i]);
    }
    if (is_visible(lcd) && lcd->min_x <= lcd->max_x) {
      uint32_t size = (lcd->max_x - lcd->min_x + 1) * 4;
      for (uint16_t y = lcd->min_y; y <= lcd->max_y; ++y) {
        uint32_t offset = (y * WIDTH + lcd->min_x) * 4;
        buffer_write(lcd->framebuffer, offset, lcd->pixels[y][lcd->min_x], size);
      }
    }
  } else {
    for (uint32_t i = 0; i < count; ++i) {
      receive_command(lcd, buffer[i]);
    }
  }
  if (pin_read(lcd->cs) == LOW) {
    spi_start(lcd->spi, lcd->rx, sizeof(lcd->rx));
  }
}

static void cs_changed(void *user_data, pin_t pin, uint32_t value) {
  (void)pin;
  lcd_t *lcd = user_data;
  if (value == LOW) {
    spi_start(lcd->spi, lcd->rx, sizeof(lcd->rx));
  } else {
    spi_stop(lcd->spi);
  }
}

void chip_init(void) {
  lcd_t *lcd = calloc(1, sizeof(*lcd));
  if (!lcd) {
    return;
  }
  uint32_t width, height;
  lcd->framebuffer = framebuffer_init(&width, &height);
  if (width != WIDTH || height != HEIGHT) {
    free(lcd);
    return;
  }
  lcd->cs = pin_init("CS", INPUT_PULLUP);
  lcd->dc = pin_init("DC", INPUT);
  const spi_config_t spi = {
    .sck = pin_init("SCL", INPUT),
    .mosi = pin_init("SDA", INPUT),
    .miso = NO_PIN,
    .mode = 0,
    .done = spi_done,
    .user_data = lcd,
  };
  lcd->spi = spi_init(&spi);
  reset(lcd);
  const pin_watch_config_t cs_watch = {
    .edge = BOTH,
    .pin_change = cs_changed,
    .user_data = lcd,
  };
  pin_watch(lcd->cs, &cs_watch);
}
