#include "input_processing.h"
#include "global.h"
#include "display.h"
#include "input_reading.h"
#include "timer.h"

/* ==========================================================
   FSM xử lý 4 mode:
   MODE 1: AUTO (đèn giao thông tự động)
   MODE 2: MODIFY RED
   MODE 3: MODIFY YELLOW
   MODE 4: MODIFY GREEN
   ========================================================== */

/* ----------------------------------------------------------
   Helper: tắt toàn bộ LED
   ---------------------------------------------------------- */
static void all_led_off(void) {
    displayLED_RED(0, 0); displayLED_RED(0, 1);
    displayLED_YELLOW(0, 0); displayLED_YELLOW(0, 1);
    displayLED_GREEN(0, 0); displayLED_GREEN(0, 1);
}

/* ----------------------------------------------------------
   FSM chính: đọc nút và gọi FSM con
   ---------------------------------------------------------- */
void fsm_for_input_processing() {
    /* Nút MODE */
    if (is_button_pressed(0)) {
        mode++;
        if (mode > MODE_4) mode = MODE_1;
        clear_button_flag(0);

        /* Nếu vào chế độ chỉnh, bật timer2 để nháy 2Hz */
        if (mode == MODE_2 || mode == MODE_3 || mode == MODE_4) {
            setTimer2(250);
        }

        /* Khi quay về chế độ tự động, reset trạng thái */
        if (mode == MODE_1) {
            status = INIT;
        }
    }

    /* Gọi FSM theo mode */
    switch (mode) {
        case MODE_1: fsm_auto_mode(); break;
        case MODE_2: fsm_modify_mode(2); break;
        case MODE_3: fsm_modify_mode(3); break;
        case MODE_4: fsm_modify_mode(4); break;
        default: mode = MODE_1; break;
    }
}

/* ==========================================================
   MODE 1: TỰ ĐỘNG ĐÈN GIAO THÔNG
   ========================================================== */
void fsm_auto_mode() {
    switch (status) {
        /* --------- Bắt đầu --------- */
        case INIT:
            counter1 = green_time;  // Hướng A (trái) đèn xanh
            counter2 = red_time;    // Hướng B (phải) đèn đỏ
            setTimer1(1000);        // Timer 1s
            timer1_flag = 0;
            status = AUTO_GREEN1_RED2;
            break;

        /* --------- Giai đoạn 1: GREEN1 - RED2 --------- */
        case AUTO_GREEN1_RED2:
            displayLED_GREEN(1, 0);  // Hướng A: xanh
            displayLED_YELLOW(0, 0);
            displayLED_RED(0, 0);

            displayLED_RED(1, 1);    // Hướng B: đỏ
            displayLED_YELLOW(0, 1);
            displayLED_GREEN(0, 1);

            displayLED7SEG_LEFT(counter1);
            displayLED7SEG_TOP(counter2);
            displayLED7SEG_MODE(1);

            if (timer1_flag) {
                timer1_flag = 0;
                counter1--;
                counter2--;
                if (counter1 <= 0) {
                    counter1 = yellow_time;
                    setTimer1(1000);
                    status = AUTO_YELLOW1_RED2;
                } else setTimer1(1000);
            }
            break;

        /* --------- Giai đoạn 2: YELLOW1 - RED2 --------- */
        case AUTO_YELLOW1_RED2:
            displayLED_YELLOW(1, 0); // Hướng A: vàng
            displayLED_GREEN(0, 0);
            displayLED_RED(0, 0);

            displayLED_RED(1, 1);    // Hướng B: đỏ
            displayLED_YELLOW(0, 1);
            displayLED_GREEN(0, 1);

            displayLED7SEG_LEFT(counter1);
            displayLED7SEG_TOP(counter2);
            displayLED7SEG_MODE(1);

            if (timer1_flag) {
                timer1_flag = 0;
                counter1--;
                counter2--;
                if (counter1 <= 0) {
                    counter1 = red_time;
                    counter2 = green_time;
                    setTimer1(1000);
                    status = AUTO_RED1_GREEN2;
                } else setTimer1(1000);
            }
            break;

        /* --------- Giai đoạn 3: RED1 - GREEN2 --------- */
        case AUTO_RED1_GREEN2:
            displayLED_RED(1, 0);    // Hướng A: đỏ
            displayLED_YELLOW(0, 0);
            displayLED_GREEN(0, 0);

            displayLED_GREEN(1, 1);  // Hướng B: xanh
            displayLED_YELLOW(0, 1);
            displayLED_RED(0, 1);

            displayLED7SEG_LEFT(counter1);
            displayLED7SEG_TOP(counter2);
            displayLED7SEG_MODE(1);

            if (timer1_flag) {
                timer1_flag = 0;
                counter1--;
                counter2--;
                if (counter2 <= 0) {
                    counter2 = yellow_time;
                    setTimer1(1000);
                    status = AUTO_RED1_YELLOW2;
                } else setTimer1(1000);
            }
            break;

        /* --------- Giai đoạn 4: RED1 - YELLOW2 --------- */
        case AUTO_RED1_YELLOW2:
            displayLED_RED(1, 0);    // Hướng A: đỏ
            displayLED_YELLOW(0, 0);
            displayLED_GREEN(0, 0);

            displayLED_YELLOW(1, 1); // Hướng B: vàng
            displayLED_GREEN(0, 1);
            displayLED_RED(0, 1);

            displayLED7SEG_LEFT(counter1);
            displayLED7SEG_TOP(counter2);
            displayLED7SEG_MODE(1);

            if (timer1_flag) {
                timer1_flag = 0;
                counter1--;
                counter2--;
                if (counter2 <= 0) {
                    counter1 = green_time;
                    counter2 = red_time;
                    setTimer1(1000);
                    status = AUTO_GREEN1_RED2;
                } else setTimer1(1000);
            }
            break;

        default:
            status = INIT;
            break;
    }
}

/* ==========================================================
   MODE 2–4: CHỈNH THỜI GIAN
   ========================================================== */
void fsm_modify_mode(int color) {
    static int blink = 0;

    /* Nhấp nháy 2Hz (250ms) */
    if (timer2_flag) {
        timer2_flag = 0;
        blink = !blink;
        setTimer2(250);
    }

    /* Tắt hết LED trước */
    all_led_off();

    /* Nhấp nháy theo màu đang chỉnh */
    switch (color) {
        case 2: // RED
            displayLED_RED(blink, 0);
            displayLED_RED(blink, 1);
            break;
        case 3: // YELLOW
            displayLED_YELLOW(blink, 0);
            displayLED_YELLOW(blink, 1);
            break;
        case 4: // GREEN
            displayLED_GREEN(blink, 0);
            displayLED_GREEN(blink, 1);
            break;
    }

    /* Hiển thị mode */
    displayLED7SEG_MODE(color);

    /* Giá trị hiện tại */
    int value = (color == 2) ? red_time : (color == 3 ? yellow_time : green_time);
    if (value < 1) value = 1;
    if (value > 99) value = 99;

    /* Hiển thị giá trị chỉnh trên cả 2 cụm 7-seg */
    displayLED7SEG_LEFT(value);
    displayLED7SEG_TOP(value);

    /* Nút tăng */
    if (is_button_pressed(1)) {
        value++;
        if (value > 99) value = 1;
        if (color == 2) red_time = value;
        else if (color == 3) yellow_time = value;
        else green_time = value;
        clear_button_flag(1);
    }

    /* Nút xác nhận → quay lại AUTO */
    if (is_button_pressed(2)) {
        clear_button_flag(2);
        mode = MODE_1;
        status = INIT;
        setTimer1(1000);
    }
}
