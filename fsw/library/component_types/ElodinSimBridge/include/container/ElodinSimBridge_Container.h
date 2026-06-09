/**
 * @file ElodinSimBridge_Container.h
 * @brief Declarations for ElodinSimBridge container functions
 *
 * Declarations for the functions that provide the container interface.
 */
/*
 * Generated using Bright Ascension GenerationOne tooling.
 * Licensed Material - Property of Bright Ascension Ltd.
 */

#ifndef ELODINSIMBRIDGE_CONTAINER_H_
#define ELODINSIMBRIDGE_CONTAINER_H_

#include "types.h"
#include "status.h"
#include "ElodinSimBridge.h"
#include "Task_Types.h"
#include "Component.h"
#include "MAS.h"

/*---------------------------------------------------------------------------*
 * Defines
 *---------------------------------------------------------------------------*/

/*
 * Accessor macros for static access to interfaces.
 */

/**
 * Component accessor macro.
 * Obtain the ElodinSimBridge component contained by the container.
 * Effective signature:
 *   ElodinSimBridge_t *ELODINSIMBRIDGE_COMPONENT_FROM_CONTAINER(
 *       ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer) */
#define ELODINSIMBRIDGE_COMPONENT_FROM_CONTAINER(pt_ElodinSimBridgeContainer) \
    (&((pt_ElodinSimBridgeContainer)->t_ElodinSimBridge))

/**
 * Component accessor macro (constant form).
 * Obtain the ElodinSimBridge component contained by the container.
 * Effective signature:
 *   const ElodinSimBridge_t *ELODINSIMBRIDGE_COMPONENT_FROM_CONTAINER_CONST(
 *       const ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer) */
#define ELODINSIMBRIDGE_COMPONENT_FROM_CONTAINER_CONST(pt_ElodinSimBridgeContainer) \
    (&((pt_ElodinSimBridgeContainer)->t_ElodinSimBridge))

/** Container accessor macro.
 * Retrieve a ElodinSimBridge container from a ElodinSimBridge component.
 * This assumes that the component is actually contained in a container,
 * otherwise the returned pointer will be invalid.
 * Effective signature:
 *   ElodinSimBridge_Container_t *ELODINSIMBRIDGE_CONTAINER_FROM_COMPONENT(
 *       ElodinSimBridge_t *pt_ElodinSimBridge) */
#define ELODINSIMBRIDGE_CONTAINER_FROM_COMPONENT(pt_ElodinSimBridge) \
    CONTAINING_STRUCT_OF(pt_ElodinSimBridge, ElodinSimBridge_Container_t, t_ElodinSimBridge)

/** Container accessor macro (constant form).
 * Retrieve a ElodinSimBridge container from a ElodinSimBridge component.
 * This assumes that the component is actually contained in a container,
 * otherwise the returned pointer will be invalid.
 * Effective signature:
 *   const ElodinSimBridge_Container_t *ELODINSIMBRIDGE_CONTAINER_FROM_COMPONENT_CONST(
 *       const ElodinSimBridge_t *pt_ElodinSimBridge) */
#define ELODINSIMBRIDGE_CONTAINER_FROM_COMPONENT_CONST(pt_ElodinSimBridge) \
    CONST_CONTAINING_STRUCT_OF(pt_ElodinSimBridge, ElodinSimBridge_Container_t, t_ElodinSimBridge)

/**
 * Data MAS service provision point accessor macro.
 * Effective signature:
 *   MAS_SPP_t *ELODINSIMBRIDGE_MAS_SPP_DATA(
 *       ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer) */
#define ELODINSIMBRIDGE_MAS_SPP_DATA(pt_ElodinSimBridgeContainer) \
    (&((pt_ElodinSimBridgeContainer)->t_MASProvisionData))

/*---------------------------------------------------------------------------*
 * Type definitions
 *---------------------------------------------------------------------------*/

/** The ElodinSimBridge container initialisation data */
typedef struct
{
    /** Initialisation data for the ElodinSimBridge component */
    const ElodinSimBridge_Init_t *pt_ElodinSimBridgeInit;
    /** The tasking type for the ElodinSimBridge container and component */
    Task_TaskingType_t t_TaskingType;
    /** The component ID, used for configuration */
    Component_ID_t t_ID;
    /** The instance name for the ElodinSimBridge component */
    cstring_t z_InstanceName;
}
ElodinSimBridge_Container_Init_t;

/** The ElodinSimBridge container */
typedef struct
{
    /** Container initialisation data */
    const ElodinSimBridge_Container_Init_t *pt_Init;
    /** The ElodinSimBridge component */
    ElodinSimBridge_t t_ElodinSimBridge;
    /** Data MAS Provider interface */
    MAS_SPP_t t_MASProvisionData;
}
ElodinSimBridge_Container_t;

/*---------------------------------------------------------------------------*
 * Global variables
 *---------------------------------------------------------------------------*/

/** The container function table for all ElodinSimBridge components */
extern const Component_FuncTable_t gt_ElodinSimBridge_Container_FuncTable;

/*---------------------------------------------------------------------------*
 * Functions
 *---------------------------------------------------------------------------*/

/**
 * Carry out local component initialisation for the ElodinSimBridge component
 * @param pt_ElodinSimBridgeContainer The container of the ElodinSimBridge
 * component to initialise
 * @param pt_InitData Initialisation data for the ElodinSimBridge component
 * @return status of the initialisation
 * @retval STATUS_SUCCESS on success
 */
status_t ElodinSimBridge_Container_localInit
(
    ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer,
    const ElodinSimBridge_Container_Init_t *pt_InitData
);

/**
 * Carry out inter-component initialisation for the ElodinSimBridge component.
 * @param pt_ElodinSimBridgeContainer The container of the ElodinSimBridge
 * component to initialise
 * @return Status of the initialisation operation.
 * @retval STATUS_SUCCESS on success.
 */
status_t ElodinSimBridge_Container_connectionInit
(
    ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer
);

/**
 * Carry out local component finalisation for the ElodinSimBridge component.
 * @param pt_ElodinSimBridgeContainer The container of the ElodinSimBridge
 * component to finalise
 * @return status of the finalisation
 * @retval STATUS_SUCCESS on success
 */
status_t ElodinSimBridge_Container_localFini
(
    ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer
);

/**
 * Carry out inter-component finalisation for the ElodinSimBridge component.
 * @param pt_ElodinSimBridgeContainer The container of the ElodinSimBridge
 * component to finalise
 * @return Status of the finalisation operation.
 * @retval STATUS_SUCCESS on success.
 */
status_t ElodinSimBridge_Container_connectionFini
(
    ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer
);


/**
 * Carry out configuration initialisation function for the ElodinSimBridge component.
 * @param pt_ElodinSimBridgeContainer The container of the ElodinSimBridge component.
 * @param pu32_ConfigLength Should be set to the length of the component
 * configuration data, in bytes.
 * @return The status of the initialisation.
 * @retval STATUS_SUCCESS on success.
 */
status_t ElodinSimBridge_Container_configInit
(
    ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer,
    uint32_t *pu32_ConfigLength
);

/**
 * Obtain component configuration for the ElodinSimBridge component.
 * @param pt_ElodinSimBridgeContainer The container of the ElodinSimBridge component.
 * @param pv_ConfigContext The buffer for receiving the configuration data for
 * the component.
 * @param pu32_ConfigLength On entry, the size of the buffer for receiving
 * configuration data; on exit, the length of the configuration data, in bytes.
 * @return The status of the get.
 * @retval STATUS_SUCCESS on success.
 */
status_t ElodinSimBridge_Container_configGet
(
    ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer,
    void *pv_ConfigContext,
    uint32_t *pu32_ConfigLength
);

/**
 * Apply component configuration for the ElodinSimBridge component.
 * @param pt_ElodinSimBridgeContainer The container of the ElodinSimBridge component.
 * @param pv_ConfigContext The configuration data for the component. This may
 * be NULL if there is no configuration to apply.
 * @param u32_ConfigLength The length of the configuration data, in bytes.
 * @return The status of the set.
 * @retval STATUS_SUCCESS on success.
 */
status_t ElodinSimBridge_Container_configSet
(
    ElodinSimBridge_Container_t *pt_ElodinSimBridgeContainer,
    const void *pv_ConfigContext,
    uint32_t u32_ConfigLength
);

/*
 * Task functions
 */

/**
 * Maintain the bridge and publish an actuator packet when no controller
          has explicitly completed the current cycle.
 * This is the task function for a periodic task.
 * @param pv_Context The ElodinSimBridge component container.
 * @param pv_QueueContext Not used.
 */
void ElodinSimBridge_Container_taskExchange
(
    void *pv_Context,
    void *pv_QueueContext
);

#endif /* ELODINSIMBRIDGE_CONTAINER_H_ */
