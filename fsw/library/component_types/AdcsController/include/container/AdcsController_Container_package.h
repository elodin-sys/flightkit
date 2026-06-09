/**
 * @file AdcsController_Container_package.h
 * @brief AdcsController container package function declaration
 *
 * Contains function declarations and macros that help when using the container
 * such as to get the component from the container and vice versa.
 */
/*
 * Generated using Bright Ascension GenerationOne tooling.
 * Licensed Material - Property of Bright Ascension Ltd.
 */

#ifndef ADCSCONTROLLER_CONTAINER_PACKAGE_H_
#define ADCSCONTROLLER_CONTAINER_PACKAGE_H_

#include "types.h"
#include "status.h"
#include "container/AdcsController_Container.h"
#include "Task_Types.h"
#include "Util_Log.h"

/*---------------------------------------------------------------------------*
 * Defines
 *---------------------------------------------------------------------------*/

/**
 * Accessor macro for the AdcsController tasking type.
 * Effective signature:
 *   Task_TaskingType_t ADCSCONTROLLER_CONTAINER_TASKING_TYPE(
 *       const AdcsController_t *pt_AdcsController) */
#define ADCSCONTROLLER_CONTAINER_TASKING_TYPE(pt_AdcsController) \
    ((ADCSCONTROLLER_CONTAINER_FROM_COMPONENT_CONST(pt_AdcsController))->pt_Init->t_TaskingType)

/**
 * Accessor macro for the AdcsController component ID.
 * Effective signature:
 *   Component_ID_t ADCSCONTROLLER_CONTAINER_COMPONENT_ID(
 *       const AdcsController_t *pt_AdcsController) */
#define ADCSCONTROLLER_CONTAINER_COMPONENT_ID(pt_AdcsController) \
    ((ADCSCONTROLLER_CONTAINER_FROM_COMPONENT_CONST(pt_AdcsController))->pt_Init->t_ID)

/**
 * Accessor macro for the AdcsController initialisation data.
 * Effective signature:
 *   AdcsController_Init_t *ADCSCONTROLLER_CONTAINER_INIT_DATA(
 *       const AdcsController_t *pt_AdcsController) */
#define ADCSCONTROLLER_CONTAINER_INIT_DATA(pt_AdcsController) \
    ((ADCSCONTROLLER_CONTAINER_FROM_COMPONENT_CONST(pt_AdcsController))->pt_Init->pt_AdcsControllerInit)

/**
 * Accessor macro for the AdcsController instance name.
 * Effective signature:
 *   cstring_t ADCSCONTROLLER_CONTAINER_INSTANCE_NAME(
 *       const AdcsController_t *pt_AdcsController) */
#define ADCSCONTROLLER_CONTAINER_INSTANCE_NAME(pt_AdcsController) \
    ((ADCSCONTROLLER_CONTAINER_FROM_COMPONENT_CONST(pt_AdcsController))->pt_Init->z_InstanceName)

/** Macro for logging an error message containing the instance name
 * Effective signature:
 *   void ADCSCONTROLLER_CONTAINER_LOG_ERROR(
 *       const AdcsController_t *pt_AdcsController,
 *       cstring_t z_Format,
 *       ...) */
#define ADCSCONTROLLER_CONTAINER_LOG_ERROR(pt_AdcsController, z_Format, t_Args...) \
    UTIL_LOG_ERROR_FROM_CONTAINER( \
        ADCSCONTROLLER_CONTAINER_INSTANCE_NAME(pt_AdcsController), \
        z_Format, \
        ##t_Args)

/** Macro for logging a warning message containing the instance name
 * Effective signature:
 *   void ADCSCONTROLLER_CONTAINER_LOG_WARNING(
 *       const AdcsController_t *pt_AdcsController,
 *       cstring_t z_Format,
 *       ...) */
#define ADCSCONTROLLER_CONTAINER_LOG_WARNING(pt_AdcsController, z_Format, t_Args...) \
    UTIL_LOG_WARNING_FROM_CONTAINER( \
        ADCSCONTROLLER_CONTAINER_INSTANCE_NAME(pt_AdcsController), \
        z_Format, \
        ##t_Args)

/** Macro for logging an info message containing the instance name
 * Effective signature:
 *   void ADCSCONTROLLER_CONTAINER_LOG_INFO(
 *       const AdcsController_t *pt_AdcsController,
 *       cstring_t z_Format,
 *       ...) */
#define ADCSCONTROLLER_CONTAINER_LOG_INFO(pt_AdcsController, z_Format, t_Args...) \
    UTIL_LOG_INFO_FROM_CONTAINER( \
        ADCSCONTROLLER_CONTAINER_INSTANCE_NAME(pt_AdcsController), \
        z_Format, \
        ##t_Args)

/** Macro for logging a debug message containing the instance name
 * Effective signature:
 *   void ADCSCONTROLLER_CONTAINER_LOG_DEBUG(
 *       const AdcsController_t *pt_AdcsController,
 *       cstring_t z_Format,
 *       ...) */
#define ADCSCONTROLLER_CONTAINER_LOG_DEBUG(pt_AdcsController, z_Format, t_Args...) \
    UTIL_LOG_DEBUG_FROM_CONTAINER( \
        ADCSCONTROLLER_CONTAINER_INSTANCE_NAME(pt_AdcsController), \
        z_Format, \
        ##t_Args)

/*---------------------------------------------------------------------------*
 * Functions
 *---------------------------------------------------------------------------*/


#endif /* ADCSCONTROLLER_CONTAINER_PACKAGE_H_ */
