// cst9217.h
#include "esphome/core/component.h"
#include "esphome/components/i2c/i2c.h"
#include "esphome/components/touchscreen/touchscreen.h"

/* CST9217 registers */
#define ESP_LCD_TOUCH_CST9217_DATA_REG 0xD000
#define ESP_LCD_TOUCH_CST9217_PROJECT_ID_REG 0xD204
#define ESP_LCD_TOUCH_CST9217_CMD_MODE_REG   0xD101
#define ESP_LCD_TOUCH_CST9217_CHECKCODE_REG  0xD1FC
#define ESP_LCD_TOUCH_CST9217_RESOLUTION_REG 0xD1F8

/* CST9217 parameters */
#define CST9217_CHIP_ID 0x9217
#define CST9217_ACK_VALUE 0xAB
#define CST9217_MAX_TOUCH_POINTS 1
#define CST9217_DATA_LENGTH (CST9217_MAX_TOUCH_POINTS * 5 + 5)
// Consecutive unresponsive polls before a hardware reset is attempted.
// At the 50ms poll interval this is ~2s, long enough to ignore transient glitches.
#define CST9217_RECOVER_AFTER 40

namespace esphome {
namespace cst9217 {

static const char *const TAG = "cst9217.touchscreen";


class CST9217Touchscreen : public touchscreen::Touchscreen, public i2c::I2CDevice {
 public:
  void setup() override;
  void dump_config() override;

  void update_touches() override;

  void set_interrupt_pin(InternalGPIOPin *pin) { this->interrupt_pin_ = pin; }
  void set_reset_pin(GPIOPin *pin) { this->reset_pin_ = pin; }

  // UI rotation (0/90/180/270) applied to touch coordinates so they track the
  // runtime LVGL display rotation. This is the SINGLE rotation point for touch —
  // ESPHome's own LVGL touch rotation (rotate_coordinates) is disabled locally so
  // it doesn't double-rotate. Feeds both LVGL widget hit-testing and the swipe
  // handler, keeping them consistent.
  void set_app_rotation(int deg) { this->app_rotation_ = ((deg % 360) + 360) % 360; }

 protected:
  void reset_device_();
  bool init_device_();   // reset + re-init sequence; returns true if chip ID matches
  // Internal buffer to read touch data
  uint8_t touch_data_[CST9217_DATA_LENGTH]; // Sufficient for 2 touch points (8 bytes each) + header
  InternalGPIOPin *interrupt_pin_{};
  GPIOPin *reset_pin_{};
  // Self-heal: count consecutive unresponsive polls; reset the controller once
  // it has been unresponsive for CST9217_RECOVER_AFTER ticks (~2s @ 50ms).
  uint16_t fail_count_{0};
  int app_rotation_{0};   // UI rotation applied to touch coords (0/90/180/270)
  uint16_t chip_id_;
  uint16_t touch_res_x_;
  uint16_t touch_res_y_;
  uint16_t touch_project_id_;
};

} // namespace cst9217
} // namespace esphome

