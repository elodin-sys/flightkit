#ifndef SITL_PACKETS_H_
#define SITL_PACKETS_H_

#include <stdint.h>

#define SITL_DEFAULT_HOST "127.0.0.1"
#define SITL_PORT_SENSORS 9101U
#define SITL_PORT_ACTUATORS 9102U

#define SITL_FLAG_SUN_VALID (1U << 0)

#define SITL_REG_GYRO 0U
#define SITL_REG_MAG_BODY 1U
#define SITL_REG_SUN_BODY 2U
#define SITL_REG_RW_TORQUE 16U

typedef struct __attribute__((packed))
{
    uint64_t u64_Tick;
    double f64_SimTime;
    float af32_Gyro[3];
    float af32_MagBody[3];
    float af32_SunBody[3];
    uint32_t u32_Flags;
}
SitlSensorPacket_t;

typedef struct __attribute__((packed))
{
    uint64_t u64_Tick;
    double f64_SimTime;
    float af32_RwTorque[3];
    uint32_t u32_Reserved;
}
SitlActuatorPacket_t;

_Static_assert(sizeof(SitlSensorPacket_t) == 56, "SitlSensorPacket_t must be 56 bytes");
_Static_assert(sizeof(SitlActuatorPacket_t) == 32, "SitlActuatorPacket_t must be 32 bytes");

#endif /* SITL_PACKETS_H_ */
