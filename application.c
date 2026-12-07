/*****************************************************************************
 * @file     application.c
 * @brief    Main Application Source File for LPC2148 Smart Railway Platform
 * @details  Implements core execution workflow combining initialization,
 *           dual-mode LCD display management (Static RTC vs. Train DB), 
 *           real-time RTC and TrainDB comparisons, LED/buzzer indicator actuation, 
 *           and external interrupt-driven admin configuration mode.
 *****************************************************************************/

#include <LPC21xx.h>
#include <string.h>
#include "types.h"
#include "all_peripheral_defines.h"
#include "lcd.h"
#include "delay.h"
#include "rtc.h"
#include "kpm.h"
#include "led_buzz.h"
#include "eint1_sw.h"
#include "scheduler.h"
#include "menu.h"
#include "trainDB.h"

/* Global definition of admin password PIN */
u8 save_pass = 1234;

/* External volatile flag from interrupt handler */
extern volatile u8 admin_flag;
extern void BeginTrainDisplayWindow(void);
extern u8 TrainCycleHasNext(void);

int main(void)
{
    u32 displayTimer = 0;
    u8 lcdMode = 0; /* 0: Default Static RTC View, 1: Train Announcement View */
    u8 lastMode = 0xFF; /* Track mode changes to handle screen refreshes cleanly */
    u8 i;
    u8 hasDelay;
    u8 hasApproach;
    u8 alert;
    u8 scheduleChanged = 0;
    u8 wasApproaching[TOTAL_TRAINS] = {0};
    TrainInfo_t oldSchedule[TOTAL_TRAINS];
    u32 nowMins, arrMins;
    u8 approaching;
    
    s32 curHour, curMin, curSec;
    s32 curDate, curMonth, curYear;
    s32 curDay;

    /* [ POWER ON / RESET ] & [ Initialize Hardware Peripherals ] */
    RTC_Init();
	  InitLCD();
	  LED_Buzz_Init();
	  Init_KPM();
	  Init_Scheduler();
    Init_EINT1();

    /* Startup Splash Screen */
    CmdLCD(0x01);
    StrLCD((s8 *)"--WeLCome To--");
    CmdLCD(0xc0);
    StrLCD((s8 *)"Indian Railways");
    delay_ms(2000);

    /* MAIN LOOP */
    while(1)
    {
        /* [ Check Admin Interrupt Occurred (Admin Switch Pressed) ] */
        if(admin_flag)
        {
					 VICIntEnClr = (1UL << 15);
            admin_flag = 0;             /* Clear interrupt flag */
            Buzzer_Ctrl(0);
            for(i = 0; i < TOTAL_TRAINS; i++)
                oldSchedule[i] = TrainDB[i];
            RunAdminDashboard();
						EXTINT = (1UL << 1);
						admin_flag = 0;
						VICIntEnable = (1UL << 15);
            Init_Scheduler();
            for(i = 0; i < TOTAL_TRAINS; i++)
            {
                if(oldSchedule[i].updatedArrivalHour != TrainDB[i].updatedArrivalHour ||
                   oldSchedule[i].updatedArrivalMinute != TrainDB[i].updatedArrivalMinute ||
                   oldSchedule[i].updatedDepartureHour != TrainDB[i].updatedDepartureHour ||
                   oldSchedule[i].updatedDepartureMinute != TrainDB[i].updatedDepartureMinute ||
                   oldSchedule[i].platform != TrainDB[i].platform ||
                   oldSchedule[i].delayMinutes != TrainDB[i].delayMinutes ||
                   strncmp(oldSchedule[i].destination, TrainDB[i].destination,
                           sizeof(TrainDB[i].destination)) != 0)
                {
                    scheduleChanged = 1;
                    wasApproaching[i] = 0;
                }
            }
                    /* Enters Admin Dashboard */
            displayTimer = 0;           /* Restart display cycle */
            lcdMode = 0;
            BeginTrainDisplayWindow();
            lastMode = 0xFF;            /* Force screen refresh after admin menu */
        }

        /* Fetch current time, date, and day using rtc.h getters */
        GetRTCTimeInfo(&curHour, &curMin, &curSec);
        GetRTCDateInfo(&curDate, &curMonth, &curYear);
        GetRTCDay(&curDay);

        /* [ Check Train Schedules ] */
        CheckTrainSchedules();

        /* Evaluate upcoming train status and new alert events. */
        hasDelay = 0;
        hasApproach = 0;
        alert = scheduleChanged;
        scheduleChanged = 0;
        nowMins = curHour * 60 + curMin;

        for(i = 0; i < TOTAL_TRAINS; i++)
        {
            arrMins = TrainDB[i].updatedArrivalHour * 60 +
                      TrainDB[i].updatedArrivalMinute;
            approaching = (arrMins > nowMins && arrMins - nowMins <= 5);

            if(TrainDB[i].delayMinutes > 0 &&
               TrainDB[i].trainStatus != STATUS_DEPARTED)
                hasDelay = 1;

            if(approaching)
            {
                hasApproach = 1;
                if(!wasApproaching[i])
                    alert = 1;
            }
            wasApproaching[i] = approaching;
        }

        LED_Delayed_Ctrl(hasDelay);
        LED_Approach_Ctrl(hasApproach);
        LED_OnTime_Ctrl(!hasDelay);

        /* One three-second pulse per new alert, not every loop. */
        if(alert)
        {
            Buzzer_Ctrl(1);
            delay_ms(3000);
        }
        Buzzer_Ctrl(0);

        /* RTC once per complete train cycle. */
        if(displayTimer >= 60)
        {
            displayTimer = 0;
            if(lcdMode == 0)
            {
                lcdMode = 1;
                BeginTrainDisplayWindow();
            }
            else if(TrainCycleHasNext())
            {
                BeginTrainDisplayWindow();
            }
            else
            {
                lcdMode = 0;
                Init_Scheduler();
            }
            CmdLCD(0x01);
            lastMode = lcdMode;
        }

        if(lcdMode != lastMode)
        {
            CmdLCD(0x01);
            lastMode = lcdMode;
        }
        displayTimer++;

        if(lcdMode == 0)
        {
            /* Mode 0: Default Static Real-Time Clock View (Overwriting without clearing) */
            CmdLCD(GOTO_LINE1_POSO);
            
            /* Line 1: HH:MM:SS DAY */
            CharLCD((curHour / 10) + '0');
            CharLCD((curHour % 10) + '0');
            CharLCD(':');
            CharLCD((curMin / 10) + '0');
            CharLCD((curMin % 10) + '0');
            CharLCD(':');
            CharLCD((curSec / 10) + '0');
            CharLCD((curSec % 10) + '0');
            CharLCD(' ');
            
            /* Print Day string using week array from rtc.h */
            if(curDay >= 0 && curDay < 7)
            {
                StrLCD(week[curDay]);
            }
            else
            {
                StrLCD((s8 *)"---");
            }

            /* Line 2: DD/MM/YYYY */
            CmdLCD(GOTO_LINE2_POSO);
            CharLCD((curDate / 10) + '0');
            CharLCD((curDate % 10) + '0');
            CharLCD('/');
            CharLCD((curMonth / 10) + '0');
            CharLCD((curMonth % 10) + '0');
            CharLCD('/');
            U32LCD(curYear);
        }
        else
        {
            /* Mode 1: Train Announcement View */
            DisplayActiveTrainStatus();
        }

        /* Balanced execution tick delay */
        delay_ms(200);
    }
}
