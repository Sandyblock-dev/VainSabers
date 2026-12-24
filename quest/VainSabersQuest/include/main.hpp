#pragma once

#include "scotland2/shared/modloader.h"
#include "paper2_scotland2/shared/paper.hpp"

inline Paper::ConstLoggerContext<"VainSabers"> logger;

extern "C" void setup(CModInfo* info) noexcept;
extern "C" void late_load() noexcept;
