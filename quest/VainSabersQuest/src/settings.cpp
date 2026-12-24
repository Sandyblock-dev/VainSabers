#include "settings.hpp"

#include "main.hpp"
#include "bsml/shared/BSML-Lite.hpp"
#include "bsml/shared/BSML.hpp"
#include "config.hpp"

static void DidActivate(
  HMUI::ViewController* self,
  bool firstActivation,
  bool,
  bool
) {
  if (!firstActivation) return;

  auto vertical = BSML::Lite::CreateVerticalLayoutGroup(self);
  vertical->childControlHeight = false;
  vertical->childForceExpandHeight = false;

  AddConfigValueToggle(vertical, getConfig().Enabled);
  AddConfigValueIncrementInt(vertical, getConfig().BlurMS, 1, 1, 25);
  AddConfigValueSliderIncrement(vertical, getConfig().BlurSoftness, 0.01, 0.0, 1.0);
  AddConfigValueIncrementInt(vertical, getConfig().TipTrailMS, 10, 0, 500);
  AddConfigValueIncrementInt(vertical, getConfig().BladeTrailMS, 10, 0, 500);
  AddConfigValueSliderIncrement(vertical, getConfig().SaberWidth, 0.01, 0.25, 2.0);
  AddConfigValueSliderIncrement(vertical, getConfig().SaberLength, 0.01, 0.25, 2.0);
  AddConfigValueSliderIncrement(vertical, getConfig().TrailWidth, 0.01, 0.0, 2.0);
  AddConfigValueSliderIncrement(vertical, getConfig().TrailOpacity, 0.01, 0.0, 1.0);
  AddConfigValueToggle(vertical, getConfig().PositionSmoothing);
  AddConfigValueSliderIncrement(vertical, getConfig().PositionSmoothingStrength, 0.01, 0.0, 1.0);
  AddConfigValueToggle(vertical, getConfig().RotationSmoothing);
  AddConfigValueSliderIncrement(vertical, getConfig().RotationSmoothingStrength, 0.01, 0.0, 1.0);
  AddConfigValueSliderIncrement(vertical, getConfig().ZRotationOffset, 1.0, -180.0, 180.0);
  AddConfigValueColorPicker(vertical, getConfig().LeftTrailColor);
  AddConfigValueColorPicker(vertical, getConfig().RightTrailColor);
}

void RegisterVainSabersSettings() {
  BSML::Register::RegisterSettingsMenu("VainSabers", DidActivate, false);
}
