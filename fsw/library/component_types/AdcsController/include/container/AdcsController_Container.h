/**
 * @file AdcsController_Container.h
 * @brief Declarations for AdcsController container functions
 *
 * Declarations for the functions that provide the container interface.
 */
/*
 * Generated using Bright Ascension GenerationOne tooling.
 * Licensed Material - Property of Bright Ascension Ltd.
 */

#ifndef ADCSCONTROLLER_CONTAINER_H_
#define ADCSCONTROLLER_CONTAINER_H_

#include "types.h"
#include "status.h"
#include "AdcsController.h"
#include "Task_Types.h"
#include "Component.h"
#include "container/AdcsController_MAS.h"
#include "MAS.h"

/*---------------------------------------------------------------------------*
 * Defines
 *---------------------------------------------------------------------------*/

/*
 * Accessor macros for static access to interfaces.
 */

/**
 * Component accessor macro.
 * Obtain the AdcsController component contained by the container.
 * Effective signature:
 *   AdcsController_t *ADCSCONTROLLER_COMPONENT_FROM_CONTAINER(
 *       AdcsController_Container_t *pt_AdcsControllerContainer) */
#define ADCSCONTROLLER_COMPONENT_FROM_CONTAINER(pt_AdcsControllerContainer) \
    (&((pt_AdcsControllerContainer)->t_AdcsController))

/**
 * Component accessor macro (constant form).
 * Obtain the AdcsController component contained by the container.
 * Effective signature:
 *   const AdcsController_t *ADCSCONTROLLER_COMPONENT_FROM_CONTAINER_CONST(
 *       const AdcsController_Container_t *pt_AdcsControllerContainer) */
#define ADCSCONTROLLER_COMPONENT_FROM_CONTAINER_CONST(pt_AdcsControllerContainer) \
    (&((pt_AdcsControllerContainer)->t_AdcsController))

/** Container accessor macro.
 * Retrieve a AdcsController container from a AdcsController component.
 * This assumes that the component is actually contained in a container,
 * otherwise the returned pointer will be invalid.
 * Effective signature:
 *   AdcsController_Container_t *ADCSCONTROLLER_CONTAINER_FROM_COMPONENT(
 *       AdcsController_t *pt_AdcsController) */
#define ADCSCONTROLLER_CONTAINER_FROM_COMPONENT(pt_AdcsController) \
    CONTAINING_STRUCT_OF(pt_AdcsController, AdcsController_Container_t, t_AdcsController)

/** Container accessor macro (constant form).
 * Retrieve a AdcsController container from a AdcsController component.
 * This assumes that the component is actually contained in a container,
 * otherwise the returned pointer will be invalid.
 * Effective signature:
 *   const AdcsController_Container_t *ADCSCONTROLLER_CONTAINER_FROM_COMPONENT_CONST(
 *       const AdcsController_t *pt_AdcsController) */
#define ADCSCONTROLLER_CONTAINER_FROM_COMPONENT_CONST(pt_AdcsController) \
    CONST_CONTAINING_STRUCT_OF(pt_AdcsController, AdcsController_Container_t, t_AdcsController)

/*---------------------------------------------------------------------------*
 * Type definitions
 *---------------------------------------------------------------------------*/

/** The AdcsController container initialisation data */
typedef struct
{
    /** Initialisation data for the AdcsController component */
    const AdcsController_Init_t *pt_AdcsControllerInit;
    /** The tasking type for the AdcsController container and component */
    Task_TaskingType_t t_TaskingType;
    /** The component ID, used for configuration */
    Component_ID_t t_ID;
    /** The instance name for the AdcsController component */
    cstring_t z_InstanceName;
    /** The provider ID for the sensorBus MAS requirement */
    Service_ProviderID_t t_ProviderIDSensorBus;
    /** The channel ID for the sensorBus MAS requirement */
    Service_ChannelID_t t_ChannelIDSensorBus;
}
AdcsController_Container_Init_t;

/** The AdcsController container */
typedef struct
{
    /** Container initialisation data */
    const AdcsController_Container_Init_t *pt_Init;
    /** The AdcsController component */
    AdcsController_t t_AdcsController;
    /** SensorBus MAS access point */
    MAS_SyncSAP_t t_MASAccessSensorBus;
}
AdcsController_Container_t;

/*---------------------------------------------------------------------------*
 * Global variables
 *---------------------------------------------------------------------------*/

/** The container function table for all AdcsController components */
extern const Component_FuncTable_t gt_AdcsController_Container_FuncTable;

/*---------------------------------------------------------------------------*
 * Functions
 *---------------------------------------------------------------------------*/

/**
 * Carry out local component initialisation for the AdcsController component
 * @param pt_AdcsControllerContainer The container of the AdcsController
 * component to initialise
 * @param pt_InitData Initialisation data for the AdcsController component
 * @return status of the initialisation
 * @retval STATUS_SUCCESS on success
 */
status_t AdcsController_Container_localInit
(
    AdcsController_Container_t *pt_AdcsControllerContainer,
    const AdcsController_Container_Init_t *pt_InitData
);

/**
 * Carry out inter-component initialisation for the AdcsController component.
 * @param pt_AdcsControllerContainer The container of the AdcsController
 * component to initialise
 * @return Status of the initialisation operation.
 * @retval STATUS_SUCCESS on success.
 */
status_t AdcsController_Container_connectionInit
(
    AdcsController_Container_t *pt_AdcsControllerContainer
);

/**
 * Carry out local component finalisation for the AdcsController component.
 * @param pt_AdcsControllerContainer The container of the AdcsController
 * component to finalise
 * @return status of the finalisation
 * @retval STATUS_SUCCESS on success
 */
status_t AdcsController_Container_localFini
(
    AdcsController_Container_t *pt_AdcsControllerContainer
);

/**
 * Carry out inter-component finalisation for the AdcsController component.
 * @param pt_AdcsControllerContainer The container of the AdcsController
 * component to finalise
 * @return Status of the finalisation operation.
 * @retval STATUS_SUCCESS on success.
 */
status_t AdcsController_Container_connectionFini
(
    AdcsController_Container_t *pt_AdcsControllerContainer
);


/**
 * Carry out configuration initialisation function for the AdcsController component.
 * @param pt_AdcsControllerContainer The container of the AdcsController component.
 * @param pu32_ConfigLength Should be set to the length of the component
 * configuration data, in bytes.
 * @return The status of the initialisation.
 * @retval STATUS_SUCCESS on success.
 */
status_t AdcsController_Container_configInit
(
    AdcsController_Container_t *pt_AdcsControllerContainer,
    uint32_t *pu32_ConfigLength
);

/**
 * Obtain component configuration for the AdcsController component.
 * @param pt_AdcsControllerContainer The container of the AdcsController component.
 * @param pv_ConfigContext The buffer for receiving the configuration data for
 * the component.
 * @param pu32_ConfigLength On entry, the size of the buffer for receiving
 * configuration data; on exit, the length of the configuration data, in bytes.
 * @return The status of the get.
 * @retval STATUS_SUCCESS on success.
 */
status_t AdcsController_Container_configGet
(
    AdcsController_Container_t *pt_AdcsControllerContainer,
    void *pv_ConfigContext,
    uint32_t *pu32_ConfigLength
);

/**
 * Apply component configuration for the AdcsController component.
 * @param pt_AdcsControllerContainer The container of the AdcsController component.
 * @param pv_ConfigContext The configuration data for the component. This may
 * be NULL if there is no configuration to apply.
 * @param u32_ConfigLength The length of the configuration data, in bytes.
 * @return The status of the set.
 * @retval STATUS_SUCCESS on success.
 */
status_t AdcsController_Container_configSet
(
    AdcsController_Container_t *pt_AdcsControllerContainer,
    const void *pv_ConfigContext,
    uint32_t u32_ConfigLength
);

/*
 * Task functions
 */

/**
 * Run one ADCS control iteration.
 * This is the task function for a periodic task.
 * @param pv_Context The AdcsController component container.
 * @param pv_QueueContext Not used.
 */
void AdcsController_Container_taskControl
(
    void *pv_Context,
    void *pv_QueueContext
);

#endif /* ADCSCONTROLLER_CONTAINER_H_ */
