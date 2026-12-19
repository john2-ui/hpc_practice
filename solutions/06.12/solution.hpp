#pragma once
#include "experiment.hpp"

bool neon_ok(U caps) { return (caps & HWCAP_ASIMD) != 0; }
