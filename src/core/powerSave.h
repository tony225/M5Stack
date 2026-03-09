#pragma once
#include "display.h"
#include <globals.h>

void checkPowerSaveTime();
void sleepModeOn();
void sleepModeOff();
void fadeOutScreen(int startValue);
void fadeInScreen(int targetValue);
void enterScreensaver();

// Board hooks — override in interface.cpp to handle per-board peripherals
// (encoder ISR detach/reattach, LED reset, etc.) around light sleep.
void _screensaver_board_enter();
void _screensaver_board_exit();

/*********************************************************************
**  Helper: SCREENSAVER_BTN_TRIGGER(btn, act_level)
**
**  Drop-in macro for checkReboot() implementations.
**  Detects a 600 ms hold of a single GPIO button and activates
**  the screensaver.  The pin is read with digitalRead().
**
**  Usage inside checkReboot() — call BEFORE the power-off check:
**    SCREENSAVER_BTN_TRIGGER(MY_BTN, LOW);
**
**  The macro returns from checkReboot() after the screensaver exits
**  so the caller does not process the same button event twice.
**********************************************************************/
#define SCREENSAVER_BTN_TRIGGER(btn, act_level)                         \
    do {                                                                \
        if (digitalRead(btn) == (act_level)) {                         \
            uint32_t _ss_start = millis();                              \
            while (digitalRead(btn) == (act_level)) {                  \
                if (millis() - _ss_start > 200) {                      \
                    tft.setTextSize(1);                                 \
                    tft.setTextColor(bruceConfig.priColor,              \
                                     bruceConfig.bgColor);             \
                    int _prog = min((int)(millis()-_ss_start-200),400); \
                    tft.drawArc(tftWidth/2, tftHeight/2, 25, 15,       \
                        0, 360*_prog/400,                               \
                        getColorVariation(bruceConfig.priColor),        \
                        bruceConfig.bgColor);                           \
                }                                                       \
                if (millis() - _ss_start >= 600) break;                \
                vTaskDelay(10 / portTICK_RATE_MS);                     \
            }                                                           \
            tft.drawArc(tftWidth/2, tftHeight/2, 25, 15,               \
                0, 360, bruceConfig.bgColor, bruceConfig.bgColor);      \
            if (millis() - _ss_start >= 600                            \
                && digitalRead(btn) == (act_level)) {                  \
                while (digitalRead(btn) == (act_level))                \
                    vTaskDelay(10 / portTICK_RATE_MS);                  \
                enterScreensaver();                                     \
                return;                                                 \
            }                                                           \
        }                                                               \
    } while (0)

