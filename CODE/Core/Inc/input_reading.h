/* Core/Inc/input_reading.h */
#ifndef __INPUT_READING_H__
#define __INPUT_READING_H__

#include "stm32f1xx_hal.h"

void button_reading(void);
unsigned char is_button_pressed(unsigned char index);
void clear_button_flag(unsigned char index);

#endif /* __INPUT_READING_H__ */
