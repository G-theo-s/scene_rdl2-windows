// Copyright 2023-2024 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0


#pragma once
#include "DllData.h"

#include "AttributeKey.h"
#include "Node.h"
#include "SceneClass.h"
#include "SceneObject.h"
#include "Types.h"

#include <scene_rdl2/common/except/exceptions.h>

#include <string>

namespace scene_rdl2 {
namespace rdl2 {

enum class TextureFilterType
{
    // Keep this in sync with moonray/lib/rendering/pbr/core/Distribution.h and .hh
    TEXTURE_FILTER_NEAREST = 0,
    TEXTURE_FILTER_BILINEAR,
    TEXTURE_FILTER_NEAREST_MIP_NEAREST,
    TEXTURE_FILTER_BILINEAR_MIP_NEAREST,

    TEXTURE_FILTER_NUM_TYPES
};
        
class Light : public Node
{
public:
    typedef Node Parent;

    Light(const SceneClass& sceneClass, const std::string& name);
    virtual ~Light();
    static SceneObjectInterface declare(SceneClass& sceneClass);

    /// Returns the visibility mask.
    int getVisibilityMask() const;

    // Attributes common to all Lights.
    static RDL2_DATA_API AttributeKey<Bool>  sOnKey;
    static RDL2_DATA_API AttributeKey<Bool>  sMbKey;
    static RDL2_DATA_API AttributeKey<Int> sVisibleInCameraKey;
    static RDL2_DATA_API AttributeKey<Rgb> sColorKey;
    static RDL2_DATA_API AttributeKey<Float> sIntensityKey;
    static RDL2_DATA_API AttributeKey<Float> sExposureKey;
    static RDL2_DATA_API AttributeKey<Float> sMaxShadowDistanceKey;
    static RDL2_DATA_API AttributeKey<Float> sMinShadowDistanceKey;
    /// enum PresenceShadows {
    ///    PRESENCE_SHADOWS_OFF,         // Presence shadows off for this light.
    ///    PRESENCE_SHADOWS_ON,          // Presence shadows on for this light.
    ///    PRESENCE_SHADOWS_USE_GLOBAL,  // Use "enable presence shadows" from scene vars.
    /// };
    static RDL2_DATA_API AttributeKey<Int> sPresenceShadowsKey;
    static RDL2_DATA_API AttributeKey<Bool> sRayTerminationKey;
    /// see enum class TextureFilterType above
    static RDL2_DATA_API AttributeKey<Int> sTextureFilterKey;

    static RDL2_DATA_API AttributeKey<String> sTextureKey;
    static RDL2_DATA_API AttributeKey<Rgb> sSaturationKey;
    static RDL2_DATA_API AttributeKey<Rgb> sContrastKey;
    static RDL2_DATA_API AttributeKey<Rgb> sGammaKey;
    static RDL2_DATA_API AttributeKey<Rgb> sGainKey;
    static RDL2_DATA_API AttributeKey<Rgb> sOffsetKey;
    static RDL2_DATA_API AttributeKey<Vec3f> sTemperatureKey;
    static RDL2_DATA_API AttributeKey<Float> sTextureRotationKey;
    static RDL2_DATA_API AttributeKey<Vec2f> sTextureTranslationKey;
    static RDL2_DATA_API AttributeKey<Vec2f> sTextureCoverageKey;
    static RDL2_DATA_API AttributeKey<Float> sTextureRepsUKey;
    static RDL2_DATA_API AttributeKey<Float> sTextureRepsVKey;
    static RDL2_DATA_API AttributeKey<Bool> sTextureMirrorUKey;
    static RDL2_DATA_API AttributeKey<Bool> sTextureMirrorVKey;
    static RDL2_DATA_API AttributeKey<Rgb> sTextureBorderColorKey;
    static RDL2_DATA_API AttributeKey<SceneObjectVector> sLightFiltersKey;
    static RDL2_DATA_API AttributeKey<String> sLabel;

    // visibility flags
    static RDL2_DATA_API AttributeKey<Bool> sVisibleDiffuseReflection;
    static RDL2_DATA_API AttributeKey<Bool> sVisibleDiffuseTransmission;
    static RDL2_DATA_API AttributeKey<Bool> sVisibleGlossyReflection;
    static RDL2_DATA_API AttributeKey<Bool> sVisibleGlossyTransmission;
    static RDL2_DATA_API AttributeKey<Bool> sVisibleMirrorReflection;
    static RDL2_DATA_API AttributeKey<Bool> sVisibleMirrorTransmission;
};

template <>
inline const Light*
SceneObject::asA() const
{
    return isA<Light>() ? static_cast<const Light*>(this) : nullptr;
}

template <>
inline Light*
SceneObject::asA()
{
    return isA<Light>() ? static_cast<Light*>(this) : nullptr;
}

} // namespace rdl2
} // namespace scene_rdl2

