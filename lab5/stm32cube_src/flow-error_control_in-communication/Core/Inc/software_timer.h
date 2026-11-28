/*
 * software_timer.h
 *
 *  Dung lai tu Lab 3: software timer don vi ms, dem bang ngat TIM2.
 */

#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define TIMER_CYCLE 10	// chu ky ngat TIM2 (ms): PSC 7999, ARR 9, f_TIM 8 MHz

// Ten cac software timer, phan tu cuoi tu dong la so luong timer
typedef enum{
	TIMER_COMM = 0,		// timeout 3 s cho !OK#
	TIMER_BLINK,		// LED nhap nhay 1 Hz: bao vong while van chay
	NUM_OF_TIMERS
} Timer_ID;

void setTimer(int index, int duration);	// duration tinh bang ms, 0 = tat timer
int isTimerExpired(int index);				// tra ve 1 neu het thoi gian
void timerRun(void);						// goi trong ISR moi TIMER_CYCLE ms

#endif /* INC_SOFTWARE_TIMER_H_ */
