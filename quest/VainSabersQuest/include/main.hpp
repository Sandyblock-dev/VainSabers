#pragma once

#include "beatsaber-hook/shared/utils/logging.hpp"
#include "scotland2/shared/modloader.h"

constexpr auto logger = Paper::ConstLoggerContext(MOD_ID);

extern "C" void setup(CModInfo* info) noexcept;
extern "C" void late_load() noexcept;
