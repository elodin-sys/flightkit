/**
 * @file ElodinSimBridge_Container_package.h
 * @brief ElodinSimBridge container package function declaration
 *
 * Contains function declarations and macros that help when using the container
 * such as to get the component from the container and vice versa.
 */
/*
 * Generated using Bright Ascension GenerationOne tooling.
 * Licensed Material - Property of Bright Ascension Ltd.
 */

#ifndef ELODINSIMBRIDGE_CONTAINER_PACKAGE_H_
#define ELODINSIMBRIDGE_CONTAINER_PACKAGE_H_

#include "types.h"
#include "status.h"
#include "container/ElodinSimBridge_Container.h"
#include "Task_Types.h"
#include "Util_Log.h"

/*---------------------------------------------------------------------------*
 * Defines
 *---------------------------------------------------------------------------*/

/**
 * Accessor macro for the ElodinSimBridge tasking type.
 * Effective signature:
 *   Task_TaskingType_t ELODINSIMBRIDGE_CONTAINER_TASKING_TYPE(
 *       const ElodinSimBridge_t *pt_ElodinSimBridge) */
#define ELODINSIMBRIDGE_CONTAINER_TASKING_TYPE(pt_ElodinSimBridge) \
    ((ELODINSIMBRIDGE_CONTAINER_FROM_COMPONENT_CONST(pt_ElodinSimBridge))->pt_Init->t_TaskingType)

/**
 * Accessor macro for the ElodinSimBridge component ID.
 * Effective signature:
 *   Component_ID_t ELODINSIMBRIDGE_CONTAINER_COMPONENT_ID(
 *       const ElodinSimBridge_t *pt_ElodinSimBridge) */
#define ELODINSIMBRIDGE_CONTAINER_COMPONENT_ID(pt_ElodinSimBridge) \
    ((ELODINSIMBRIDGE_CONTAINER_FROM_COMPONENT_CONST(pt_ElodinSimBridge))->pt_Init->t_ID)

/**
 * Accessor macro for the ElodinSimBridge initialisation data.
 * Effective signature:
 *   ElodinSimBridge_Init_t *ELODINSIMBRIDGE_CONTAINER_INIT_DATA(
 *       const ElodinSimBridge_t *pt_ElodinSimBridge) */
#define ELODINSIMBRIDGE_CONTAINER_INIT_DATA(pt_ElodinSimBridge) \
    ((ELODINSIMBRIDGE_CONTAINER_FROM_COMPONENT_CONST(pt_ElodinSimBridge))->pt_Init->pt_ElodinSimBridgeInit)

/**
 * Accessor macro for the ElodinSimBridge instance name.
 * Effective signature:
 *   cstring_t ELODINSIMBRIDGE_CONTAINER_INSTANCE_NAME(
 *       const ElodinSimBridge_t *pt_ElodinSimBridge) */
#define ELODINSIMBRIDGE_CONTAINER_INSTANCE_NAME(pt_ElodinSimBridge) \
    ((ELODINSIMBRIDGE_CONTAINER_FROM_COMPONENT_CONST(pt_ElodinSimBridge))->pt_Init->z_InstanceName)

/** Macro for logging an error message containing the instance name
 * Effective signature:
 *   void ELODINSIMBRIDGE_CONTAINER_LOG_ERROR(
 *       const ElodinSimBridge_t *pt_ElodinSimBridge,
 *       cstring_t z_Format,
 *       ...) */
#define ELODINSIMBRIDGE_CONTAINER_LOG_ERROR(pt_ElodinSimBridge, z_Format, t_Args...) \
    UTIL_LOG_ERROR_FROM_CONTAINER( \
        ELODINSIMBRIDGE_CONTAINER_INSTANCE_NAME(pt_ElodinSimBridge), \
        z_Format, \
        ##t_Args)

/** Macro for logging a warning message containing the instance name
 * Effective signature:
 *   void ELODINSIMBRIDGE_CONTAINER_LOG_WARNING(
 *       const ElodinSimBridge_t *pt_ElodinSimBridge,
 *       cstring_t z_Format,
 *       ...) */
#define ELODINSIMBRIDGE_CONTAINER_LOG_WARNING(pt_ElodinSimBridge, z_Format, t_Args...) \
    UTIL_LOG_WARNING_FROM_CONTAINER( \
        ELODINSIMBRIDGE_CONTAINER_INSTANCE_NAME(pt_ElodinSimBridge), \
        z_Format, \
        ##t_Args)

/** Macro for logging an info message containing the instance name
 * Effective signature:
 *   void ELODINSIMBRIDGE_CONTAINER_LOG_INFO(
 *       const ElodinSimBridge_t *pt_ElodinSimBridge,
 *       cstring_t z_Format,
 *       ...) */
#define ELODINSIMBRIDGE_CONTAINER_LOG_INFO(pt_ElodinSimBridge, z_Format, t_Args...) \
    UTIL_LOG_INFO_FROM_CONTAINER( \
        ELODINSIMBRIDGE_CONTAINER_INSTANCE_NAME(pt_ElodinSimBridge), \
        z_Format, \
        ##t_Args)

/** Macro for logging a debug message containing the instance name
 * Effective signature:
 *   void ELODINSIMBRIDGE_CONTAINER_LOG_DEBUG(
 *       const ElodinSimBridge_t *pt_ElodinSimBridge,
 *       cstring_t z_Format,
 *       ...) */
#define ELODINSIMBRIDGE_CONTAINER_LOG_DEBUG(pt_ElodinSimBridge, z_Format, t_Args...) \
    UTIL_LOG_DEBUG_FROM_CONTAINER( \
        ELODINSIMBRIDGE_CONTAINER_INSTANCE_NAME(pt_ElodinSimBridge), \
        z_Format, \
        ##t_Args)

/*---------------------------------------------------------------------------*
 * Functions
 *---------------------------------------------------------------------------*/


#endif /* ELODINSIMBRIDGE_CONTAINER_PACKAGE_H_ */
