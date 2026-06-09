/**
 * @file AdcsController_MAS_package.h
 * @brief MAS package function declarations
 * for the AdcsController component
 *
 * Provides declarations for the MAS operation functions.
 */
/*
 * Generated using Bright Ascension GenerationOne tooling.
 * Licensed Material - Property of Bright Ascension Ltd.
 */

#ifndef ADCSCONTROLLER_MAS_PACKAGE_H_
#define ADCSCONTROLLER_MAS_PACKAGE_H_

#include "types.h"
#include "status.h"
#include "AdcsController.h"
#include "container/AdcsController_Container.h"
#include "MAS.h"

/*---------------------------------------------------------------------------*
 * Functions - service access functions to be called by the component
 *---------------------------------------------------------------------------*/

/**
 * Read from a memory access target.
 * @param pt_AdcsController The AdcsController component.
 * @param pt_Timeout How long to wait for the operation to complete before
 * giving up. NULL indicates an infinite wait.
 * @param t_MemoryID The memory identifier.
 * @param t_MemoryAddress The memory address.
 * @param pt_Sequence Sequence information for the operation.
 * @param pu8_ReadData The data read from the target.
 * @param pu32_ReadDataLength On entry, the size of the buffer, in bytes;
 * on exit, the length of data in the buffer, in bytes;
 * @return The status of the read operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
status_t AdcsController_MAS_readSensorBus
(
    AdcsController_t *pt_AdcsController,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    uint8_t *pu8_ReadData,
    uint32_t *pu32_ReadDataLength
);

/**
 * Write to a memory access target.
 * @param pt_AdcsController The AdcsController component.
 * @param pt_Timeout How long to wait for the operation to complete before
 * giving up. NULL indicates an infinite wait.
 * @param t_MemoryID The memory identifier.
 * @param t_MemoryAddress The memory address.
 * @param pt_Sequence Sequence information for the operation.
 * @param pu8_WriteData The data to write to the target.
 * @param u32_WriteDataLength The length of the data in the buffer, in bytes
 * @return The status of the write operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
status_t AdcsController_MAS_writeSensorBus
(
    AdcsController_t *pt_AdcsController,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    const uint8_t *pu8_WriteData,
    uint32_t u32_WriteDataLength
);

/**
 * Atomically write to then read from a memory access target.
 * @param pt_AdcsController The AdcsController component.
 * @param pt_Timeout How long to wait for the operation to complete before
 * giving up. NULL indicates an infinite wait.
 * @param t_MemoryID The memory identifier.
 * @param t_MemoryAddress The memory address.
 * @param pt_Sequence Sequence information for the operation.
 * @param pu8_WriteData The data to write to the target.
 * @param u32_WriteDataLength The length of the data in the buffer, in bytes
 * @param pu8_ReadData The data read from the target.
 * @param pu32_ReadDataLength On entry, the size of the buffer, in bytes;
 * on exit, the length of data in the buffer, in bytes;
 * @return The status of the writeRead operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
status_t AdcsController_MAS_writeReadSensorBus
(
    AdcsController_t *pt_AdcsController,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    const uint8_t *pu8_WriteData,
    uint32_t u32_WriteDataLength,
    uint8_t *pu8_ReadData,
    uint32_t *pu32_ReadDataLength
);

/**
 * Atomically read-modify-write on a memory access target.
 * @param pt_AdcsController The AdcsController component.
 * @param pt_Timeout How long to wait for the operation to complete before
 * giving up. NULL indicates an infinite wait.
 * @param t_MemoryID The memory identifier.
 * @param t_MemoryAddress The memory address.
 * @param pt_Sequence Sequence information for the operation.
 * @param pu8_ReadData The data read from the target.
 * @param pu32_ReadDataLength On entry, the size of the buffer, in bytes;
 * on exit, the length of data in the buffer, in bytes;
 * @param pu8_WriteData The data to write to the target.
 * @param u32_WriteDataLength The length of the data in the buffer, in bytes
 * @param pu8_MaskData The mask data to associate with the modify operation.
 * @param u32_MaskDataLength The length of the data in the buffer, in bytes
 * @return The status of the readModifyWrite operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
status_t AdcsController_MAS_readModifyWriteSensorBus
(
    AdcsController_t *pt_AdcsController,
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
);

/**
 * Erase on a memory access target.
 * @param pt_AdcsController The AdcsController component.
 * @param pt_Timeout How long to wait for the operation to complete before
 * giving up. NULL indicates an infinite wait.
 * @param t_MemoryID The memory identifier.
 * @param t_MemoryAddress The memory address.
 * @param pt_Sequence Sequence information for the operation.
 * @param u32_EraseLength The length of memory to erase, in bytes.
 * @return The status of the erase operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
status_t AdcsController_MAS_eraseSensorBus
(
    AdcsController_t *pt_AdcsController,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    uint32_t u32_EraseLength
);

/*---------------------------------------------------------------------------*
 * Functions - to be called by the container only
 *---------------------------------------------------------------------------*/

/**
 * Initialise all MAS Access interfaces of the AdcsController component.
 * @param pt_AdcsControllerContainer The AdcsController component container.
 * @return Status of the initialisation operation.
 * @retval STATUS_SUCCESS on success.
 */
status_t AdcsController_MAS_init
(
    AdcsController_Container_t *pt_AdcsControllerContainer
);

/**
 * Finalise all MAS Access interfaces of the AdcsController component.
 * Clean up the MAS Access interfaces to permit a clean shutdown.
 * @param pt_AdcsControllerContainer The AdcsController component container.
 * @return Status of the finalisation operation.
 * @retval STATUS_SUCCESS on success.
 */
status_t AdcsController_MAS_fini
(
    AdcsController_Container_t *pt_AdcsControllerContainer
);

#endif /* ADCSCONTROLLER_MAS_PACKAGE_H_ */
