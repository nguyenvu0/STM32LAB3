/* Core/Src/input_reading.c */
#include "input_reading.h"
#include "main.h"               // chứa định nghĩa BUTTON_PIN_x
#include "stm32f1xx_hal.h"      // chứa GPIO_TypeDef, HAL_GPIO_ReadPin

#define N0_OF_BUTTONS 3
#define BUTTON_IS_PRESSED  GPIO_PIN_SET
#define BUTTON_IS_RELEASED GPIO_PIN_RESET

static uint8_t debounce1[N0_OF_BUTTONS], debounce2[N0_OF_BUTTONS];
static uint8_t stable[N0_OF_BUTTONS]; // trạng thái ổn định
static uint8_t pressed_flag[N0_OF_BUTTONS]; // event flag: nhấn mới

uint16_t pins[N0_OF_BUTTONS] = {BUTTON_PIN_0_Pin, BUTTON_PIN_1_Pin, BUTTON_PIN_2_Pin};
GPIO_TypeDef* ports[N0_OF_BUTTONS] = {BUTTON_PIN_0_GPIO_Port, BUTTON_PIN_1_GPIO_Port, BUTTON_PIN_2_GPIO_Port};

void button_reading(void) {
    for (int i = 0; i < N0_OF_BUTTONS; ++i) {
        debounce2[i] = debounce1[i];
        debounce1[i] = HAL_GPIO_ReadPin(ports[i], pins[i]);
        if (debounce1[i] == debounce2[i]) {
            // nếu ổn định 2 chu kỳ liên tiếp
            if (stable[i] != debounce1[i]) {
                stable[i] = debounce1[i];
                if (stable[i] == BUTTON_IS_PRESSED) {
                    pressed_flag[i] = 1; // tạo cờ nhấn mới (edge)
                }
            }
        }
    }
}

unsigned char is_button_pressed(unsigned char index) {
    if (index >= N0_OF_BUTTONS) return 0;
    return pressed_flag[index];
}

void clear_button_flag(unsigned char index) {
    if (index < N0_OF_BUTTONS) pressed_flag[index] = 0;
}
