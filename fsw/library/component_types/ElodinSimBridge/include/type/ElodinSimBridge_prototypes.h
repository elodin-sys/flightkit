/**
 * @file ElodinSimBridge_prototypes.h
 * @brief Function prototypes for the ElodinSimBridge component type
 *
 */
/*
 * Generated using Bright Ascension GenerationOne tooling.
 * Licensed Material - Property of Bright Ascension Ltd.
 */

#ifndef ELODINSIMBRIDGE_PROTOTYPES_H_
#define ELODINSIMBRIDGE_PROTOTYPES_H_

#include "types.h"
#include "status.h"
#include "MAS.h"

/* Doxygen commands to add this component to the generated documentation */
/**
 * @defgroup ElodinSimBridge ElodinSimBridge
 * 
 * @{
 */

/*---------------------------------------------------------------------------*
 * Functions
 *---------------------------------------------------------------------------*/

/*
 * Initialisation/finalisation
 */

/**
 * Carry out local component initialisation for the ElodinSimBridge component
 * @param pt_ElodinSimBridge The ElodinSimBridge component to initialise.
 * @param pt_InitData Initialisation data for the ElodinSimBridge component
 * @return The status of the initialisation operation.
 * @retval STATUS_SUCCESS on success
 */
status_t ElodinSimBridge_localInit
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ElodinSimBridge_Init_t *pt_InitData
);

/**
 * Carry out local component finalisation for the ElodinSimBridge component.
 * @param pt_ElodinSimBridge The ElodinSimBridge component to finalise.
 * @return The status of the finalisation operation.
 * @retval STATUS_SUCCESS on success
 */
status_t ElodinSimBridge_localFini
(
    ElodinSimBridge_t *pt_ElodinSimBridge
);

/*
 * Service provision operation handlers
 */

/**
 * Read from a memory access target.
 * Memory access service backed by the Elodin lockstep UDP bridge.
 * @param pt_ElodinSimBridge The ElodinSimBridge component.
 * @param pt_Timeout How long to wait for the operation to complete before
 * giving up. NULL indicates an infinite wait.
 * @param t_MemoryID The memory identifier.
 * @param t_MemoryAddress The memory address.
 * @param pt_Sequence Sequence information for the operation.
 * @param pu8_ReadData The data read from the target.
 * @param pu32_ReadDataLength On entry, the size of the buffer, in bytes;
 * on exit, the length of data in the buffer, in bytes;
 * @return The status of the operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
status_t ElodinSimBridge_MAS_readData
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    uint8_t *pu8_ReadData,
    uint32_t *pu32_ReadDataLength
);

/**
 * Write to a memory access target.
 * Memory access service backed by the Elodin lockstep UDP bridge.
 * @param pt_ElodinSimBridge The ElodinSimBridge component.
 * @param pt_Timeout How long to wait for the operation to complete before
 * giving up. NULL indicates an infinite wait.
 * @param t_MemoryID The memory identifier.
 * @param t_MemoryAddress The memory address.
 * @param pt_Sequence Sequence information for the operation.
 * @param pu8_WriteData The data to write to the target.
 * @param u32_WriteDataLength The length of the data in the buffer, in bytes
 * @return The status of the operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
status_t ElodinSimBridge_MAS_writeData
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    const uint8_t *pu8_WriteData,
    uint32_t u32_WriteDataLength
);

/**
 * Atomically write to then read from a memory access target.
 * Memory access service backed by the Elodin lockstep UDP bridge.
 * @param pt_ElodinSimBridge The ElodinSimBridge component.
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
 * @return The status of the operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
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
);

/**
 * Atomically read-modify-write on a memory access target.
 * Memory access service backed by the Elodin lockstep UDP bridge.
 * @param pt_ElodinSimBridge The ElodinSimBridge component.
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
 * @return The status of the operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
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
);

/**
 * Erase on a memory access target.
 * Memory access service backed by the Elodin lockstep UDP bridge.
 * @param pt_ElodinSimBridge The ElodinSimBridge component.
 * @param pt_Timeout How long to wait for the operation to complete before
 * giving up. NULL indicates an infinite wait.
 * @param t_MemoryID The memory identifier.
 * @param t_MemoryAddress The memory address.
 * @param pt_Sequence Sequence information for the operation.
 * @param u32_EraseLength The length of memory to erase, in bytes.
 * @return The status of the operation.
 * @retval STATUS_SUCCESS if the operation completed successfully
 */
status_t ElodinSimBridge_MAS_eraseData
(
    ElodinSimBridge_t *pt_ElodinSimBridge,
    const ShortTime_t *pt_Timeout,
    MAS_MemoryID_t t_MemoryID,
    MAS_MemoryAddress_t t_MemoryAddress,
    const MAS_Sequence_t *pt_Sequence,
    uint32_t u32_EraseLength
);

/*
 * Task functions
 */

/**
 * Maintain the bridge and publish an actuator packet when no controller
          has explicitly completed the current cycle.
 * This is the task function for a periodic task.
 * @param pt_ElodinSimBridge The ElodinSimBridge component.
 */
void ElodinSimBridge_taskExchange
(
    ElodinSimBridge_t *pt_ElodinSimBridge
);

/** @} */

#endif /* ELODINSIMBRIDGE_PROTOTYPES_H_ */
