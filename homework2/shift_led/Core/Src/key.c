//每10ms扫描一次，需要设置一个state_flag来检测按键占用状态，当扫描到按下的时候，经过消抖，进入状态STATE=PRESS，flag变为1，当时间大于1秒的时候
//，状态归为LONG，且flag归0；当1秒内扫描到闲置的时候，经消抖检测，并进入状态SHORT，flag归0.如果我不enumNONE这些，该怎么办呢？两种消抖：刷新edge和设立标志空跑循环


#include "key.h"
uint32_t edge_ms = 0;
uint8_t state_flag = 0;
uint8_t key_state_flag = 0;
uint8_t botton = 0;
uint8_t a_event;
uint8_t lock = 1;
typedef enum{
	IDLE, PRESS, SHORT, LONG
}key_state;

ev event = NONE;

static key_state state =  IDLE;

void key_scan_10ms(void){
	switch(state){
		case IDLE :
			if (HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_RESET && key_state_flag == 0){
				if(state_flag == 0){
				edge_ms = HAL_GetTick();
				state_flag = 1;
				}
			
				if (state_flag == 1 && HAL_GetTick() - edge_ms >= DEBOUNCE_MS){
				state = PRESS;
				key_state_flag = 1;
				state_flag = 0;
				}
			}
			break;
		
		case PRESS :
			if (HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_SET && key_state_flag == 1){
				if(botton == 0){
					if (HAL_GetTick() - edge_ms >= DEBOUNCE_MS){
						state = SHORT;
						key_state_flag = 0;
					}
				}
				if(botton == 1){
				state = IDLE;
				key_state_flag = 0;
				}
			}
				
			if (HAL_GetTick() - edge_ms >= DURATION && key_state_flag == 1){
				botton = botton ^ 1;
				state = LONG;
			}
			break;
		
		case SHORT:
			event = EVENT1;
			state = IDLE;
		break;
			
		case LONG:
		if(lock){
			event = EVENT2;
			lock = 0;
		}
		if(HAL_GPIO_ReadPin(KEY_GPIO_Port, KEY_Pin) == GPIO_PIN_SET){
			state = IDLE;
			key_state_flag = 0;
			lock = 1;
		}
		break;
	}
}
		uint8_t key_getch(void){
			a_event = event;
			event = NONE;
			return a_event;
		}