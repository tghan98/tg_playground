#ifndef BUTTON_APP_TASK_H
#define BUTTON_APP_TASK_H

#include <stdint.h>
#include "button_drv.h"

#define BUTTON_APP_POLL_MS 10u

void ButtonAppTask_Init(void);
void ButtonAppTask_Step(void);
ButtonEvent_t ButtonAppTask_PopEvent(void);

#endif