#include "display.h"
#include "main.h"
#include "stm32f1xx_hal.h"

/*
  Giả định phần cứng: LED active-high (GPIO=SET -> LED sáng).
  7-seg hiển thị theo BCD (4 bit) trên các chân đã định nghĩa trong main.h
*/

#define LED_ON  GPIO_PIN_SET
#define LED_OFF GPIO_PIN_RESET

/* helper ghi 1 chân LED theo polarity (ở đây active-high) */
static inline void gpio_led_write(GPIO_TypeDef *port, uint16_t pin, int on) {
    HAL_GPIO_WritePin(port, pin, on ? LED_ON : LED_OFF);
}

/* ---------- LED control ---------- */
void displayLED_RED(int isOn, int index) {
    GPIO_TypeDef *port = (index == 0) ? PIN_RED_1_GPIO_Port : PIN_RED_2_GPIO_Port;
    uint16_t pin = (index == 0) ? PIN_RED_1_Pin : PIN_RED_2_Pin;
    gpio_led_write(port, pin, isOn);
}

void displayLED_YELLOW(int isOn, int index) {
    GPIO_TypeDef *port = (index == 0) ? PIN_YELLOW_1_GPIO_Port : PIN_YELLOW_2_GPIO_Port;
    uint16_t pin = (index == 0) ? PIN_YELLOW_1_Pin : PIN_YELLOW_2_Pin;
    gpio_led_write(port, pin, isOn);
}

void displayLED_GREEN(int isOn, int index) {
    GPIO_TypeDef *port = (index == 0) ? PIN_GREEN_1_GPIO_Port : PIN_GREEN_2_GPIO_Port;
    uint16_t pin = (index == 0) ? PIN_GREEN_1_Pin : PIN_GREEN_2_Pin;
    gpio_led_write(port, pin, isOn);
}

/* ---------- BCD write helper ---------- */
/* pins[0] .. pins[3] tương ứng bit0..bit3 (LSB..MSB) */
static void writeBCD(GPIO_TypeDef *port, uint16_t pins[4], uint8_t value) {
    for (int i = 0; i < 4; ++i) {
        GPIO_PinState st = ((value >> i) & 0x1) ? LED_ON : LED_OFF;
        HAL_GPIO_WritePin(port, pins[i], st);
    }
}

/* group = 0 -> left 2-digit (PA12..PA15 + PB0..PB3)
   group = 1 -> top 2-digit  (PB4..PB7 + PB8..PB11)
   ones = lower-digit (0..9), tens = upper-digit (0..9)
*/
void display_BCD_2digits(int group, uint8_t ones, uint8_t tens)
{
    if (group == 0) {
        uint16_t segA[4] = { PIN_INP_SEG0_0_Pin, PIN_INP_SEG0_1_Pin, PIN_INP_SEG0_2_Pin, PIN_INP_SEG0_3_Pin }; // PA12..15
        uint16_t segB[4] = { PIN_INP_SEG1_0_Pin, PIN_INP_SEG1_1_Pin, PIN_INP_SEG1_2_Pin, PIN_INP_SEG1_3_Pin }; // PB0..3
        writeBCD(GPIOA, segA, ones);
        writeBCD(GPIOB, segB, tens);
    } else {
        uint16_t segC[4] = { PIN_INP_SEG2_0_Pin, PIN_INP_SEG2_1_Pin, PIN_INP_SEG2_2_Pin, PIN_INP_SEG2_3_Pin }; // PB4..7
        uint16_t segD[4] = { PIN_INP_SEG3_0_Pin, PIN_INP_SEG3_1_Pin, PIN_INP_SEG3_2_Pin, PIN_INP_SEG3_3_Pin }; // PB8..11
        writeBCD(GPIOB, segC, ones);
        writeBCD(GPIOB, segD, tens);
    }
}

/* MODE hiển thị (4-bit) trên PB12..PB15 */
void displayLED7SEG_MODE(int number)
{
    uint16_t mode_pins[4] = { PIN_INP_SEG_MODE_0_Pin, PIN_INP_SEG_MODE_1_Pin, PIN_INP_SEG_MODE_2_Pin, PIN_INP_SEG_MODE_3_Pin };
    writeBCD(GPIOB, mode_pins, (uint8_t)number);
}

/* wrapper cho 7seg hai vị trí */
void displayLED7SEG_LEFT(int number)
{
    if (number < 0) number = 0;
    if (number > 99) number = 99;
    display_BCD_2digits(0, (uint8_t)(number % 10), (uint8_t)(number / 10));
}

void displayLED7SEG_TOP(int number)
{
    if (number < 0) number = 0;
    if (number > 99) number = 99;
    display_BCD_2digits(1, (uint8_t)(number % 10), (uint8_t)(number / 10));
}

/* Một số hàm tiện ích chế độ (giúp debug) */
void displayNormalMode(void)
{
    /* tắt tất cả */
    displayLED_RED(0,0); displayLED_RED(0,1);
    displayLED_YELLOW(0,0); displayLED_YELLOW(0,1);
    displayLED_GREEN(0,0); displayLED_GREEN(0,1);

    /* mặc định: hướng A (index0) green ON, hướng B (index1) red ON */
    displayLED_GREEN(1,0);
    displayLED_RED(1,1);

    displayLED7SEG_MODE(1);
}

void displayMode2_Red(void)
{
    displayLED_RED(1,0); displayLED_RED(1,1);
    displayLED_YELLOW(0,0); displayLED_YELLOW(0,1);
    displayLED_GREEN(0,0); displayLED_GREEN(0,1);
    displayLED7SEG_MODE(2);
}

void displayMode3_Yellow(void)
{
    displayLED_RED(0,0); displayLED_RED(0,1);
    displayLED_YELLOW(1,0); displayLED_YELLOW(1,1);
    displayLED_GREEN(0,0); displayLED_GREEN(0,1);
    displayLED7SEG_MODE(3);
}

void displayMode4_Green(void)
{
    displayLED_RED(0,0); displayLED_RED(0,1);
    displayLED_YELLOW(0,0); displayLED_YELLOW(0,1);
    displayLED_GREEN(1,0); displayLED_GREEN(1,1);
    displayLED7SEG_MODE(4);
}

/* Khởi tạo hiển thị: tắt hết rồi bật mặc định */
void display_init(void)
{
    /* tắt LED traffic */
    displayLED_RED(0,0); displayLED_RED(0,1);
    displayLED_YELLOW(0,0); displayLED_YELLOW(0,1);
    displayLED_GREEN(0,0); displayLED_GREEN(0,1);

    /* tắt 7seg (gọi 0 cho an toàn) */
    displayLED7SEG_LEFT(0);
    displayLED7SEG_TOP(0);
    displayLED7SEG_MODE(0);

    /* bật chế độ mặc định */
    displayNormalMode();
}
