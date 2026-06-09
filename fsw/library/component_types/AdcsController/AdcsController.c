/**
 * @file AdcsController.c
 * @brief The main implementation file for the AdcsController component type
 *
 * This file contains the implementation of all functions provided by the AdcsController
 * component type.
 *
 * This file will not be overwritten during code generation. Each time the
 * component is generated, a template file is written to
 * AdcsController.template.c. Any changes required to this file
 * as a result of changes to the componentType.xml must be manually taken from
 * AdcsController.template.c.
 */
/*
 * Copyright (c) Bright Ascension Ltd, 2026
 * Licensed Material - Property of Bright Ascension Ltd
 */
#include "types.h"
#include "status.h"
#include "AdcsController.h"
#include "container/AdcsController_Container_package.h"
#include "container/AdcsController_MAS_package.h"
#include "Task_ProtectionLock.h"
#include "Util_Log.h"

#include "../../../../bridge/sitl_packets.h"

#include <stdbool.h>
#include <stdint.h>

/* Doxygen commands to add this component to the generated documentation */
/**
 * @addtogroup AdcsController
 * @{
 */

/*---------------------------------------------------------------------------*
 * Public functions
 *---------------------------------------------------------------------------*/

static const float gf32_TorqueLimit = 0.002F;
static const float gf32_DetumbleGain = 0.01F;
static const float gf32_PointKp = 0.004F;
static const float gf32_PointKd = 0.02F;
static uint32_t gu32_Mode = 0U;

static float clampf32(float f32_Value, float f32_Min, float f32_Max)
{
    if (f32_Value < f32_Min)
    {
        return f32_Min;
    }

    if (f32_Value > f32_Max)
    {
        return f32_Max;
    }

    return f32_Value;
}

static bool ratesAreLow(const float *pf32_Gyro)
{
    const float f32_OneDegPerSec = 0.01745329252F;
    return
        (pf32_Gyro[0] < f32_OneDegPerSec)
        && (pf32_Gyro[0] > -f32_OneDegPerSec)
        && (pf32_Gyro[1] < f32_OneDegPerSec)
        && (pf32_Gyro[1] > -f32_OneDegPerSec)
        && (pf32_Gyro[2] < f32_OneDegPerSec)
        && (pf32_Gyro[2] > -f32_OneDegPerSec);
}

static status_t readVector
(
    AdcsController_t *pt_AdcsController,
    MAS_MemoryID_t t_MemoryID,
    float *pf32_Vector
)
{
    uint32_t u32_Length = 3U * (uint32_t) sizeof(float);
    return AdcsController_MAS_readSensorBus(
        pt_AdcsController,
        NULL,
        t_MemoryID,
        0U,
        NULL,
        (uint8_t *) pf32_Vector,
        &u32_Length);
}

static status_t writeTorque
(
    AdcsController_t *pt_AdcsController,
    const float *pf32_Torque
)
{
    return AdcsController_MAS_writeSensorBus(
        pt_AdcsController,
        NULL,
        SITL_REG_RW_TORQUE,
        0U,
        NULL,
        (const uint8_t *) pf32_Torque,
        3U * (uint32_t) sizeof(float));
}

/*---------------------------------------------------------------------------*
 * Carry out local component initialisation for the AdcsController component
 *---------------------------------------------------------------------------*/

status_t AdcsController_localInit
(
    AdcsController_t *pt_AdcsController,
    const AdcsController_Init_t *pt_InitData
)
{
    status_t t_Status;          /* Current status */

    /*
     * Initialise the component structure
     */

    /* Set the initialisation data */
    pt_AdcsController->pt_Init = pt_InitData;

    /* TODO: Carry out basic component initialisation */

    /* Basic component initialisation was successful */
    t_Status = STATUS_SUCCESS;

    return t_Status;
}

/*---------------------------------------------------------------------------*
 * Carry out local component finalisation for the AdcsController component.
 *---------------------------------------------------------------------------*/

status_t AdcsController_localFini
(
    AdcsController_t *pt_AdcsController
)
{
    status_t t_FiniStatus;          /* Complete status of finalisation */

    /* Default to success. This will get set if anything fails. */
    t_FiniStatus = STATUS_SUCCESS;

    return t_FiniStatus;
}

/*---------------------------------------------------------------------------*
 * Run one ADCS control iteration.
 *---------------------------------------------------------------------------*/

void AdcsController_taskControl
(
    AdcsController_t *pt_AdcsController
)
{
    float af32_Gyro[3] = {0.0F, 0.0F, 0.0F};
    float af32_Sun[3] = {0.0F, 0.0F, 1.0F};
    float af32_Torque[3] = {0.0F, 0.0F, 0.0F};
    float af32_Error[3] = {0.0F, 0.0F, 0.0F};
    uint32_t u32_Index;

    if (readVector(pt_AdcsController, SITL_REG_GYRO, af32_Gyro) != STATUS_SUCCESS)
    {
        return;
    }

    if ((gu32_Mode == 0U) && ratesAreLow(af32_Gyro))
    {
        gu32_Mode = 1U;
    }

    if (gu32_Mode == 0U)
    {
        /* Detumble mode: rate damping on all three body axes. */
        for (u32_Index = 0U; u32_Index < 3U; ++u32_Index)
        {
            af32_Torque[u32_Index] =
                clampf32(
                    -gf32_DetumbleGain * af32_Gyro[u32_Index],
                    -gf32_TorqueLimit,
                    gf32_TorqueLimit);
        }
    }
    else
    {
        /*
         * Sun-pointing mode: align body +Z with the measured sun vector,
         * while retaining rate damping.
         */
        (void) readVector(pt_AdcsController, SITL_REG_SUN_BODY, af32_Sun);

        af32_Error[0] = -af32_Sun[1];
        af32_Error[1] = af32_Sun[0];
        af32_Error[2] = 0.0F;

        for (u32_Index = 0U; u32_Index < 3U; ++u32_Index)
        {
            af32_Torque[u32_Index] =
                clampf32(
                    (gf32_PointKp * af32_Error[u32_Index])
                        - (gf32_PointKd * af32_Gyro[u32_Index]),
                    -gf32_TorqueLimit,
                    gf32_TorqueLimit);
        }
    }

    (void) writeTorque(pt_AdcsController, af32_Torque);
}

/** @} */
