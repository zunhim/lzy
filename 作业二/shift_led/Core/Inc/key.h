#include "main.h"
#define DURATION 1000U
#define DEBOUNCE_MS 20U
void key_scan_10ms(void);
uint8_t key_getch(void);
typedef enum{
	NONE, EVENT1, EVENT2
}ev;