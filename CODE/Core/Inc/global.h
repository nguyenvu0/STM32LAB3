#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#define INIT   0
#define AUTO_RED1_GREEN2 1
#define AUTO_RED1_YELLOW2 2
#define AUTO_GREEN1_RED2 3
#define AUTO_YELLOW1_RED2 4

#define MODE_1 1
#define MODE_2 2
#define MODE_3 3
#define MODE_4 4

extern int status;          // trạng thái FSM mode 1
extern int mode;            // mode hiện tại

extern int red_time;
extern int yellow_time;
extern int green_time;

extern int counter1, counter2;

#endif /* INC_GLOBAL_H_ */
