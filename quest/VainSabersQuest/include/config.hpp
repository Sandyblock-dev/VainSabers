#pragma once

#include "config-utils/shared/config-utils.hpp"
#include "UnityEngine/Color.hpp"

DECLARE_CONFIG(VainSabersConfig) {
  CONFIG_VALUE(Enabled, bool, "Enabled", true);
  CONFIG_VALUE(BlurMS, int, "Blur Length (ms)", 16);
  CONFIG_VALUE(BlurSoftness, float, "Blur Softness", 0.8);
  CONFIG_VALUE(TipTrailMS, int, "Tip Trail Length (ms)", 140);
  CONFIG_VALUE(BladeTrailMS, int, "Blade Trail Length (ms)", 60);
  CONFIG_VALUE(SaberWidth, float, "Saber Width", 1.0);
  CONFIG_VALUE(SaberLength, float, "Saber Length", 1.0);
  CONFIG_VALUE(TrailWidth, float, "Trail Width", 1.0);
  CONFIG_VALUE(TrailOpacity, float, "Trail Opacity", 1.0);
  CONFIG_VALUE(PositionSmoothing, bool, "Position Smoothing", false);
  CONFIG_VALUE(PositionSmoothingStrength, float, "Position Smoothing Strength", 0.5);
  CONFIG_VALUE(RotationSmoothing, bool, "Rotation Smoothing", false);
  CONFIG_VALUE(RotationSmoothingStrength, float, "Rotation Smoothing Strength", 0.5);
  CONFIG_VALUE(ZRotationOffset, float, "Z Rotation Offset", 0.0);
  CONFIG_VALUE(LeftTrailColor, UnityEngine::Color, "Left Trail Color", UnityEngine::Color::get_white());
  CONFIG_VALUE(RightTrailColor, UnityEngine::Color, "Right Trail Color", UnityEngine::Color::get_white());
};
