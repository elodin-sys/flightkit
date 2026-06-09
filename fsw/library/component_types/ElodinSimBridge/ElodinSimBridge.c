/**
 * @file ElodinSimBridge.c
 * @brief The main implementation file for the ElodinSimBridge component type
 *
 * This file contains the implementation of all functions provided by the ElodinSimBridge
 * component type.
 *
 * This file will not be overwritten during code generation. Each time the
 * component is generated, a template file is written to
 * ElodinSimBridge.template.c. Any changes required to this file
 * as a result of changes to the componentType.xml must be manually taken from
 * ElodinSimBridge.template.c.
 */
/*
 * Copyright (c) Bright Ascension Ltd, 2026
 * Licensed Material - Property of Bright Ascension Ltd
 */
#include "types.h"
#include "status.h"
#include "ElodinSimBridge.h"
#include "container/ElodinSimBridge_Container_package.h"
#include "Task_ProtectionLock.h"
#include "Util_Log.h"

#include "../../../../bridge/sitl_packets.h"

#include <arpa/inet.h>
#include <errno.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

/* Doxygen commands to add this component to the generated documentation */
/**
 * @addtogroup ElodinSimBridge
 * @{
 */

/*---------------------------------------------------------------------------*
 * Public functions
 *---------------------------------------------------------------------------*/

static int g_i_SensorSocket = -1;
static int g_i_ActuatorSocket = -1;
static struct sockaddr_in g_t_ActuatorAddress;
static SitlSensorPacket_t g_t_LastSensorPacket;
static bool g_b_HaveSensorPacket = false;

static status_t copyPacketVector
(
    uint8_t *pu8_Destination,
    uint32_t *pu32_DestinationLength,
    size_t t_SourceOffset
)
{
    const uint32_t u32_VectorBytes = 3U * (uint32_t) sizeof(float);
    const uint8_t *pu8_Source =
        ((const uint8_t *) &g_t_LastSensorPacket) + t_SourceOffset;

    if ((pu8_Destination == NULL) || (pu32_DestinationLength == NULL))
    {
        return STATUS_INVALID_PARAM;
    }

    if (*pu32_DestinationLength < u32_VectorBytes)
    {
        return STATUS_INSUFFICIENT_RESOURCES;
    }

    memcpy(pu8_Destination, pu8_Source, u32_VectorBytes);
    *pu32_DestinationLength = u32_VectorBytes;
    return STATUS_SUCCESS;
}

static status_t receiveSensorPacket(void)
{
    const ssize_t i_Received =
        recvfrom(
            g_i_SensorSocket,
            &g_t_LastSensorPacket,
            sizeof(g_t_LastSensorPacket),
            0,
            NULL,
            NULL);

    if (i_Received != (ssize_t) sizeof(g_t_LastSensorPacket))
    {
        return STATUS_FAILURE;
    }

    g_b_HaveSensorPacket = true;
    return STATUS_SUCCESS;
}

/*---------------------------------------------------------------------------*
 * Carry out local component initialisation for the ElodinSimBridge component
 *---------------------------------------------------------------------------*/

status_t ElodinSimBridge_localInit
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ElodinSimBridge_Init_t *pt_InitData
)
{
    status_t t_Status;          /* Current status */
    int i_Reuse = 1;
    struct sockaddr_in t_SensorAddress;

    /*
     * Initialise the component structure
     */

    /* Set the initialisation data */
    pt_ElodinSimBridge->pt_Init = pt_InitData;

    g_i_SensorSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (g_i_SensorSocket < 0)
    {
        return STATUS_FAILURE;
    }

    (void) setsockopt(
        g_i_SensorSocket, SOL_SOCKET, SO_REUSEADDR, &i_Reuse, sizeof(i_Reuse));

    memset(&t_SensorAddress, 0, sizeof(t_SensorAddress));
    t_SensorAddress.sin_family = AF_INET;
    t_SensorAddress.sin_port = htons((uint16_t) SITL_PORT_SENSORS);
    t_SensorAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(
            g_i_SensorSocket,
            (const struct sockaddr *) &t_SensorAddress,
            sizeof(t_SensorAddress)) < 0)
    {
        (void) close(g_i_SensorSocket);
        g_i_SensorSocket = -1;
        return STATUS_FAILURE;
    }

    g_i_ActuatorSocket = socket(AF_INET, SOCK_DGRAM, 0);
    if (g_i_ActuatorSocket < 0)
    {
        (void) close(g_i_SensorSocket);
        g_i_SensorSocket = -1;
        return STATUS_FAILURE;
    }

    memset(&g_t_ActuatorAddress, 0, sizeof(g_t_ActuatorAddress));
    g_t_ActuatorAddress.sin_family = AF_INET;
    g_t_ActuatorAddress.sin_port = htons((uint16_t) SITL_PORT_ACTUATORS);
    if (inet_pton(AF_INET, SITL_DEFAULT_HOST, &g_t_ActuatorAddress.sin_addr) <= 0)
    {
        (void) close(g_i_SensorSocket);
        (void) close(g_i_ActuatorSocket);
        g_i_SensorSocket = -1;
        g_i_ActuatorSocket = -1;
        return STATUS_FAILURE;
    }

    memset(&g_t_LastSensorPacket, 0, sizeof(g_t_LastSensorPacket));
    g_b_HaveSensorPacket = false;

    /* Basic component initialisation was successful */
    t_Status = STATUS_SUCCESS;

    return t_Status;
}

/*---------------------------------------------------------------------------*
 * Carry out local component finalisation for the ElodinSimBridge component.
 *---------------------------------------------------------------------------*/

status_t ElodinSimBridge_localFini
(
    ElodinSimBridge_t *pt_ElodinSimBridge
)
{
    status_t t_FiniStatus;          /* Complete status of finalisation */

    /* Default to success. This will get set if anything fails. */
    t_FiniStatus = STATUS_SUCCESS;

    if (g_i_SensorSocket >= 0)
    {
        (void) close(g_i_SensorSocket);
        g_i_SensorSocket = -1;
    }

    if (g_i_ActuatorSocket >= 0)
    {
        (void) close(g_i_ActuatorSocket);
        g_i_ActuatorSocket = -1;
    }

    return t_FiniStatus;
}

/*
 * Service provision operation handlers
 */

/*---------------------------------------------------------------------------*
 * Read from a memory access target.
 *---------------------------------------------------------------------------*/

status_t ElodinSimBridge_MAS_readData
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    uint8_t *pu8_ReadData,
    uint32_t *pu32_ReadDataLength
)
{
    status_t t_Status = STATUS_SUCCESS;

    if (t_MemoryID == SITL_REG_GYRO)
    {
        t_Status = receiveSensorPacket();
    }
    else if (!g_b_HaveSensorPacket)
    {
        t_Status = STATUS_FAILURE;
    }

    if (t_Status == STATUS_SUCCESS)
    {
        switch (t_MemoryID)
        {
            case SITL_REG_GYRO:
                t_Status = copyPacketVector(
                    pu8_ReadData,
                    pu32_ReadDataLength,
                    offsetof(SitlSensorPacket_t, af32_Gyro));
                break;

            case SITL_REG_MAG_BODY:
                t_Status = copyPacketVector(
                    pu8_ReadData,
                    pu32_ReadDataLength,
                    offsetof(SitlSensorPacket_t, af32_MagBody));
                break;

            case SITL_REG_SUN_BODY:
                t_Status = copyPacketVector(
                    pu8_ReadData,
                    pu32_ReadDataLength,
                    offsetof(SitlSensorPacket_t, af32_SunBody));
                break;

            default:
                t_Status = STATUS_INVALID_PARAM;
                break;
        }
    }

    return t_Status;
}

/*---------------------------------------------------------------------------*
 * Write to a memory access target.
 *---------------------------------------------------------------------------*/

status_t ElodinSimBridge_MAS_writeData
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    const uint8_t *pu8_WriteData,
    uint32_t u32_WriteDataLength
)
{
    SitlActuatorPacket_t t_Output;
    ssize_t i_Sent;

    if ((t_MemoryID != SITL_REG_RW_TORQUE)
        || (pu8_WriteData == NULL)
        || (u32_WriteDataLength < (3U * (uint32_t) sizeof(float))))
    {
        return STATUS_INVALID_PARAM;
    }

    memset(&t_Output, 0, sizeof(t_Output));
    t_Output.u64_Tick = g_t_LastSensorPacket.u64_Tick;
    t_Output.f64_SimTime = g_t_LastSensorPacket.f64_SimTime;
    memcpy(t_Output.af32_RwTorque, pu8_WriteData, 3U * sizeof(float));

    i_Sent =
        sendto(
            g_i_ActuatorSocket,
            &t_Output,
            sizeof(t_Output),
            0,
            (const struct sockaddr *) &g_t_ActuatorAddress,
            sizeof(g_t_ActuatorAddress));

    return (i_Sent == (ssize_t) sizeof(t_Output)) ? STATUS_SUCCESS : STATUS_FAILURE;
}

/*---------------------------------------------------------------------------*
 * Atomically write to then read from a memory access target.
 *---------------------------------------------------------------------------*/

status_t ElodinSimBridge_MAS_writeReadData
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    const uint8_t *pu8_WriteData,
    uint32_t u32_WriteDataLength,
    uint8_t *pu8_ReadData,
    uint32_t *pu32_ReadDataLength
)
{
    status_t t_Status =
        ElodinSimBridge_MAS_writeData(
            pt_ElodinSimBridge,
            pt_Timeout,
            t_MemoryID,
            t_MemoryAddress,
            pt_Sequence,
            pu8_WriteData,
            u32_WriteDataLength);

    if (t_Status == STATUS_SUCCESS)
    {
        t_Status =
            ElodinSimBridge_MAS_readData(
                pt_ElodinSimBridge,
                pt_Timeout,
                t_MemoryID,
                t_MemoryAddress,
                pt_Sequence,
                pu8_ReadData,
                pu32_ReadDataLength);
    }

    return t_Status;
}

/*---------------------------------------------------------------------------*
 * Atomically read-modify-write on a memory access target.
 *---------------------------------------------------------------------------*/

status_t ElodinSimBridge_MAS_readModifyWriteData
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    uint8_t *pu8_ReadData,
    uint32_t *pu32_ReadDataLength,
    const uint8_t *pu8_WriteData,
    uint32_t u32_WriteDataLength,
    const uint8_t *pu8_MaskData,
    uint32_t u32_MaskDataLength
)
{
    /* TODO: Implement Data MAS service handler */
    return STATUS_NOT_IMPLEMENTED;
}

/*---------------------------------------------------------------------------*
 * Erase on a memory access target.
 *---------------------------------------------------------------------------*/

status_t ElodinSimBridge_MAS_eraseData
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    uint32_t u32_EraseLength
)
{
    /* TODO: Implement Data MAS service handler */
    return STATUS_NOT_IMPLEMENTED;
}

/*---------------------------------------------------------------------------*
 * Maintain the bridge and publish an actuator packet when no controller
          has explicitly completed the current cycle.
 *---------------------------------------------------------------------------*/

void ElodinSimBridge_taskExchange
(
    ElodinSimBridge_t *pt_ElodinSimBridge
)
{
    /*
     * The lockstep exchange is driven by MAS operations:
     * - AdcsController's first gyro read blocks for a fresh sensor packet.
     * - AdcsController's torque write sends the actuator response.
     *
     * This task remains intentionally idle so the deployment has a bridge task
     * without competing with the control task for UDP packets.
     */
}

/** @} */
