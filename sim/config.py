"""Configuration for the Flightkit x Elodin CubeSat SITL simulation."""

from __future__ import annotations

from dataclasses import dataclass
import os
from pathlib import Path
from typing import ClassVar, Optional, Self


class _classproperty:
    def __init__(self, func):
        self.fget = func

    def __get__(self, obj, cls=None):
        if cls is None:
            cls = type(obj)
        return self.fget(cls)


def _float_env(name: str, default: float) -> float:
    value = os.environ.get(name)
    if value is None:
        return default
    return float(value)


def _int_env(name: str, default: int) -> int:
    value = os.environ.get(name)
    if value is None:
        return default
    return int(value)


@dataclass
class CubeSatConfig:
    _GLOBAL: ClassVar[Optional[Self]] = None

    simulation_rate: float = _float_env("CUBESAT_SIM_RATE", 120.0)
    simulation_time: float = _float_env("CUBESAT_SIM_TIME", 180.0)
    default_playback_speed: float = _float_env("CUBESAT_PLAYBACK_SPEED", 60.0)
    egm_degree: int = _int_env("CUBESAT_EGM_DEGREE", 10)
    bridge_timeout_ms: int = _int_env("CUBESAT_BRIDGE_TIMEOUT_MS", 1000)
    generate_real_time: bool = os.environ.get("CUBESAT_REALTIME", "1") != "0"
    db_pattern: str = "cubesat_sitl_dbXXX"

    @property
    def dt(self) -> float:
        return 1.0 / self.simulation_rate

    @property
    def total_sim_ticks(self) -> int:
        return int(self.simulation_time / self.dt)

    @property
    def fsw_binary(self) -> Path:
        return (
            Path(__file__).resolve().parent.parent
            / "fsw/output/missions/CubeSatSitl/CubeSatSitl/Default/Default"
        )

    @_classproperty
    def GLOBAL(cls) -> Self:
        if cls._GLOBAL is None:
            raise ValueError("No global CubeSatConfig set")
        return cls._GLOBAL

    def set_as_global(self) -> None:
        CubeSatConfig._GLOBAL = self


DEFAULT_CONFIG = CubeSatConfig()
