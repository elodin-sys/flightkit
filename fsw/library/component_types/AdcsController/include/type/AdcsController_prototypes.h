/**
 * @file AdcsController_prototypes.h
 * @brief Function prototypes for the AdcsController component type
 *
 */
/*
 * Generated using Bright Ascension GenerationOne tooling.
 * Licensed Material - Property of Bright Ascension Ltd.
 */

#ifndef ADCSCONTROLLER_PROTOTYPES_H_
#define ADCSCONTROLLER_PROTOTYPES_H_

#include "types.h"
#include "status.h"

/* Doxygen commands to add this component to the generated documentation */
/**
 * @defgroup AdcsController AdcsController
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
 * Carry out local component initialisation for the AdcsController component
 * @param pt_AdcsController The AdcsController component to initialise.
 * @param pt_InitData Initialisation data for the AdcsController component
 * @return The status of the initialisation operation.
 * @retval STATUS_SUCCESS on success
 */
status_t AdcsController_localInit
(
    AdcsController_t *pt_AdcsController,
    const AdcsController_Init_t *pt_InitData
);

/**
 * Carry out local component finalisation for the AdcsController component.
 * @param pt_AdcsController The AdcsController component to finalise.
 * @return The status of the finalisation operation.
 * @retval STATUS_SUCCESS on success
 */
status_t AdcsController_localFini
(
    AdcsController_t *pt_AdcsController
);

/*
 * Task functions
 */

/**
 * Run one ADCS control iteration.
 * This is the task function for a periodic task.
 * @param pt_AdcsController The AdcsController component.
 */
void AdcsController_taskControl
(
    AdcsController_t *pt_AdcsController
);

/** @} */

#endif /* ADCSCONTROLLER_PROTOTYPES_H_ */
