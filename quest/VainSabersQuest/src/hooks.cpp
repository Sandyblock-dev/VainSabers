#include "hooks.hpp"

#include "GlobalNamespace/BladeMovementDataElement.hpp"
#include "GlobalNamespace/Saber.hpp"
#include "GlobalNamespace/SaberModelController.hpp"
#include "GlobalNamespace/SaberTrail.hpp"
#include "GlobalNamespace/SaberTrailRenderer.hpp"
#include "GlobalNamespace/SaberType.hpp"
#include "GlobalNamespace/TrailElementCollection.hpp"
#include "UnityEngine/Color.hpp"
#include "UnityEngine/Transform.hpp"
#include "config.hpp"
#include "main.hpp"

#include <algorithm>

using namespace GlobalNamespace;
using namespace UnityEngine;

static constexpr float DefaultHandleLength = 0.17f;
static constexpr float DefaultTrailDuration = 0.4f;

static SaberTrail* leftTrail = nullptr;
static SaberTrail* rightTrail = nullptr;

MAKE_HOOK_MATCH(
  SaberModelController_Init,
  &SaberModelController::Init,
  void,
  SaberModelController* self,
  Transform* parent,
  Saber* saber,
  Color color
) {
  SaberModelController_Init(self, parent, saber, color);

  if (!getConfig().Enabled.GetValue()) return;

  float width = getConfig().SaberWidth.GetValue();
  float length = getConfig().SaberLength.GetValue();

  if (self->transform.isAlive()) {
    auto transform = self->transform;

    auto basicSaber = transform->Find("BasicSaber");
    if (basicSaber.isAlive()) {
      basicSaber->localScale = {width, width, length};
      basicSaber->localPosition = {0.0f, 0.0f, DefaultHandleLength * (length - 1.0f)};
    }

    auto fakeGlow0 = transform->Find("FakeGlow0");
    if (fakeGlow0.isAlive()) {
      fakeGlow0->localScale = {width, length, width};
      fakeGlow0->localPosition = {0.0f, 0.0f, length + DefaultHandleLength * (length - 1.0f)};
    }

    auto fakeGlow1 = transform->Find("FakeGlow1");
    if (fakeGlow1.isAlive()) {
      fakeGlow1->localScale = {width, length, width};
      fakeGlow1->localPosition = {0.0f, 0.0f, length + DefaultHandleLength * (length - 1.0f)};
    }
  }

  if (saber && saber->saberType == SaberType::SaberA) {
    leftTrail = self->_saberTrail;
  } else if (saber && saber->saberType == SaberType::SaberB) {
    rightTrail = self->_saberTrail;
  }
}

MAKE_HOOK_MATCH(SaberTrail_Init, &SaberTrail::Init, void, SaberTrail* self) {
  if (getConfig().Enabled.GetValue()) {
    int duration = self == leftTrail
      ? getConfig().BladeTrailMS.GetValue()
      : getConfig().TipTrailMS.GetValue();
    self->_trailDuration = std::clamp(duration / 1000.0f, 0.0f, 0.5f);

    if (self == leftTrail) {
      self->_color = getConfig().LeftTrailColor.GetValue().get_linear();
    } else if (self == rightTrail) {
      self->_color = getConfig().RightTrailColor.GetValue().get_linear();
    }
    self->_color.a = getConfig().TrailOpacity.GetValue();
  }

  SaberTrail_Init(self);
}

MAKE_HOOK_MATCH(
  SaberTrail_GetTrailWidth,
  &SaberTrail::GetTrailWidth,
  float,
  SaberTrail* self,
  BladeMovementDataElement lastAddedData
) {
  float width = SaberTrail_GetTrailWidth(self, lastAddedData);
  if (!getConfig().Enabled.GetValue()) return width;
  return width * getConfig().TrailWidth.GetValue() * getConfig().SaberLength.GetValue();
}

MAKE_HOOK_MATCH(
  TrailElementCollection_SetHeadData,
  &TrailElementCollection::SetHeadData,
  void,
  TrailElementCollection* self,
  Vector3 start,
  Vector3 end,
  float time
) {
  if (getConfig().Enabled.GetValue()) {
    float length = getConfig().SaberLength.GetValue();
    Vector3 blade = Vector3::op_Subtraction(end, start);
    blade = Vector3::op_Multiply(blade, length);
    end = Vector3::op_Addition(start, blade);

    Vector3 handle = Vector3::op_Multiply(blade.normalized, DefaultHandleLength * (length - 1.0f));
    end = Vector3::op_Addition(end, handle);
  }

  TrailElementCollection_SetHeadData(self, start, end, time);
}

void InstallVainSabersHooks() {
  INSTALL_HOOK(logger, SaberModelController_Init);
  INSTALL_HOOK(logger, SaberTrail_Init);
  INSTALL_HOOK(logger, SaberTrail_GetTrailWidth);
  INSTALL_HOOK(logger, TrailElementCollection_SetHeadData);
  logger.info("Installed VainSabers hooks");
}
