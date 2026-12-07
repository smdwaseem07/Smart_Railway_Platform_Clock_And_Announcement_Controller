/*****************************************************************************
 * @file     trainDB.c
 * @brief    Train Database Source File for LPC2148 Smart Railway Platform
 * @details  Stores schedule details for trains.
 *****************************************************************************/

#include "trainDB.h"

TrainInfo_t TrainDB[TOTAL_TRAINS] = {
    {
        12627,                              /* trainNumber */
        "Karnataka Exp",                    /* trainName */
        "Bangalore",                        /* destination */
        6, 0,                              /* arrivalHour, arrivalMinute */
        6, 10,                             /* departureHour, departureMinute */
        6, 0,                              /* updatedArrivalHour, updatedArrivalMinute */
        6, 10,                             /* updatedDepartureHour, updatedDepartureMinute */
        1,                                  /* platform */
        0,                                  /* delayMinutes */
        0                                   /* trainStatus (STATUS_ON_TIME) */
    },
    {
        12028,                              /* trainNumber */
        "Shatabdi Exp",                     /* trainName */
        "Chennai",                          /* destination */
        10, 30,                             /* arrivalHour, arrivalMinute */
        10, 40,                             /* departureHour, departureMinute */
        10, 30,                             /* updatedArrivalHour, updatedArrivalMinute */
        10, 40,                             /* updatedDepartureHour, updatedDepartureMinute */
         2,                                  /* platform */
        0,                                  /* delayMinutes */
        0                                   /* trainStatus (STATUS_ON_TIME) */
    },
    {
        17652,                              /* trainNumber */
        "Kacheguda Exp",                    /* trainName */
        "Hyderabad",                        /* destination */
        14, 15,                             /* arrivalHour, arrivalMinute */
        14, 25,                             /* departureHour, departureMinute */
        14, 15,                             /* updatedArrivalHour, updatedArrivalMinute */
        14, 25,                             /* updatedDepartureHour, updatedDepartureMinute */
        3,                                  /* platform */
        0,                                  /* delayMinutes */
        0                                   /* trainStatus (STATUS_ON_TIME) */
    },
    {
        12791,                              /* trainNumber */
        "PNBE Express",                     /* trainName */
        "Patna",                            /* destination */
        18, 45,                              /* arrivalHour, arrivalMinute */
        19, 00,                              /* departureHour, departureMinute */
        18, 45,                              /* updatedArrivalHour, updatedArrivalMinute */
        19, 00,                              /* updatedDepartureHour, updatedDepartureMinute */
        4,                                  /* platform */
        0,                                  /* delayMinutes */
        0                                   /* trainStatus (STATUS_ON_TIME) */
    },
    {
        12393,                              /* trainNumber */
        "Sampoorna Exp",                    /* trainName */
        "New Delhi",                        /* destination */
        21, 10,                             /* arrivalHour, arrivalMinute */
        21, 25,                             /* departureHour, departureMinute */
        21, 10,                             /* updatedArrivalHour, updatedArrivalMinute */
        21, 25,                             /* updatedDepartureHour, updatedDepartureMinute */
        5,                                  /* platform */
        0,                                  /* delayMinutes */
        0                                   /* trainStatus (STATUS_ON_TIME) */
    },
};
