// Copyright 2023-2024 DreamWorks Animation LLC
// SPDX-License-Identifier: Apache-2.0


#pragma once
#include "DllData.h"

// Include this before any other includes!
#include <scene_rdl2/common/platform/Platform.h>

#include "AttributeKey.h"
#include "SceneClass.h"
#include "SceneObject.h"
#include "Types.h"
#include <scene_rdl2/common/math/Viewport.h>

#include <string>

namespace scene_rdl2 {
namespace rdl2 {

enum class PixelFilterType
{
    box = 0,
    cubicBSpline = 1,
    quadraticBSpline = 2
};

enum class TaskDistributionType : int
{
    NON_OVERLAPPED_TILE = 0,
    MULTIPLEX_PIXEL = 1
};

enum class VolumeOverlapMode
{
    SUM = 0,
    MAX = 1,
    RND = 2
};

enum class ShadowTerminatorFix
{
    OFF = 0,
    CUSTOM = 1,
    SINE_COMPENSATION = 2,
    GGX = 3,
    COSINE_COMPENSATION = 4
};

/**
 * The SceneVariables are a SceneObject which contain render globals. This
 * object is created by the SceneContext when it is constructed, and the context
 * enforces that no additional SceneVariables objects are created (it's a
 * singleton within the SceneContext). Its name is "__SceneVariables__", but
 * you don't need to remember that because you can access the object directly
 * from the SceneContext.
 *
 * Thread Safety:
 *  - The guarantees are exactly the same as any other SceneObject. There is
 *      no sychronization from RDL on accessing or modifying SceneObjects once
 *      you get the pointer back from the SceneContext.
 *  - During rendering, accessing the SceneVariables from multiple threads is
 *      safe because the whole context is const and nobody is updating it.
 *      In areas where the context is not const (outside the render loop),
 *      synchronization is up to you.
 */
class SceneVariables : public SceneObject
{
public:
    typedef SceneObject Parent;

    SceneVariables(const SceneClass& sceneClass, const std::string& name);
    static SceneObjectInterface declare(SceneClass& sceneClass);

    /// Retrieves the region window width (AFTER applying the resolution divisor)
    /// in pixels. The higher level render buffers are this width.
    uint32_t getRezedWidth() const;

    /// Retrieves the region window height (AFTER applying the resolution divisor)
    /// in pixels. The higher level render buffers are this height.
    uint32_t getRezedHeight() const;

    /// The camera is mapped to this window. It is defined in pixel space
    math::HalfOpenViewport getRezedApertureWindow() const;

    /// A pixel is rendered for every point in this window. It is defined in pixel space
    math::HalfOpenViewport getRezedRegionWindow() const;

    // Defined relative to the region window and clipped to the region window.
    math::HalfOpenViewport getRezedSubViewport() const;

    /// Get the machine ID. Machine IDs must be >= 0 and < numMachines.
    int getMachineId() const;

    /// Get the number of machines in the cluster. If not rendering in a
    /// cluster, this is 1.
    int getNumMachines() const;

    /// Retrieves the active RDL layer object we're rendering from. Returns NULL
    /// if no layer could be found.
    SceneObject* getLayer() const;

    /// Retrieves the active RDL camera object we're rendering from. Returns NULL
    /// if no camera could be found.
    SceneObject* getCamera() const;

    /// Retrieves metadata for image output. Returns NULL if there is no metadata.
    const SceneObject* getExrHeaderAttributes() const;

    /// Get the pixel to debug. The get call also returns whether or not
    /// the debug pixel was set (false by default).
    /// The debug pixel is expressed in rezed / region window coordinates
    /// The debug pixel is initialized to an invalid value. If it has not been
    /// set to something else, the getter will return false. Therefore, the
    /// return boolean should be checked by the caller.
    bool getDebugPixel(math::Vec2i &pixel) const;

    /// Get sub-viewport. We don't render pixels outside of this viewport.
    /// Max x and y coordinates are inclusive, i.e. we render them.
    /// The sub-viewport is expressed in rezed / frame-viewport coordinates.
    /// The subviewport is initialized to an invalid value. If it has not been
    /// set to something else, the getter will return false. Therefore, the
    /// return boolean should be checked by the caller.
    bool getSubViewport(math::HalfOpenViewport& viewport) const;

    void disableSubViewport();

    /// Return temporary directory path name
    std::string getTmpDir() const;

    //
    // Frame
    //

    static RDL2_DATA_API AttributeKey<Float> sMinFrameKey;
    static RDL2_DATA_API AttributeKey<Float> sMaxFrameKey;
    static RDL2_DATA_API AttributeKey<Float> sFrameKey;

    //
    // Camera and Layer
    //

    // The primary RDL camera object we're rendering from.
    static RDL2_DATA_API AttributeKey<SceneObject*> sCamera;
    // Dicing RDL camera
    static RDL2_DATA_API AttributeKey<SceneObject*> sDicingCamera;
    // The active RDL layer object we're rendering from.
    static RDL2_DATA_API AttributeKey<SceneObject*> sLayer;

    //
    // Exr Header Attributes
    //

    static RDL2_DATA_API AttributeKey<SceneObject*> sAttrExrHeaderAttributes;

    //
    // Image Size
    //

    // Canonical frame width (BEFORE applying the resolution divisor or viewport), in pixels.
    static RDL2_DATA_API AttributeKey<Int> sImageWidth;
    // Canonical frame height (BEFORE applying the resolution divisor or viewport), in pixels.
    static RDL2_DATA_API AttributeKey<Int> sImageHeight;
    // The resolution divisor.
    static RDL2_DATA_API AttributeKey<Float> sResKey;

    // Refer to the rdl2_print info for the definitions of aperture_window and region_window.
    static RDL2_DATA_API AttributeKey<IntVector> sApertureWindow;
    static RDL2_DATA_API AttributeKey<IntVector> sRegionWindow;

    // The sub-viewport. We don't render pixels outside of this viewport - they are left black.
    static RDL2_DATA_API AttributeKey<IntVector> sSubViewport;

    //
    // Motion and Scale
    //

    static RDL2_DATA_API AttributeKey<FloatVector> sMotionSteps;
    static RDL2_DATA_API AttributeKey<Bool> sSlerpXforms;
    static RDL2_DATA_API AttributeKey<Float> sFpsKey;
    static RDL2_DATA_API AttributeKey<Float> sSceneScaleKey;

    //
    // Sampling
    //

    static RDL2_DATA_API AttributeKey<Int> sSamplingMode;
    static RDL2_DATA_API AttributeKey<Int> sMinAdaptiveSamples;
    static RDL2_DATA_API AttributeKey<Int> sMaxAdaptiveSamples;
    static RDL2_DATA_API AttributeKey<Float> sTargetAdaptiveError;

    static RDL2_DATA_API AttributeKey<Int> sLightSamplingMode;
    static RDL2_DATA_API AttributeKey<Float> sLightSamplingQuality;

    static RDL2_DATA_API AttributeKey<Int> sPixelSamplesSqrt;     // Traditional non-adaptive sampling sample count.
    static RDL2_DATA_API AttributeKey<Int> sLightSamplesSqrt;
    static RDL2_DATA_API AttributeKey<Int> sBsdfSamplesSqrt;
    static RDL2_DATA_API AttributeKey<Int> sBssrdfSamplesSqrt;
    static RDL2_DATA_API AttributeKey<Int> sMaxDepth;
    static RDL2_DATA_API AttributeKey<Int> sMaxDiffuseDepth;
    static RDL2_DATA_API AttributeKey<Int> sMaxGlossyDepth;
    static RDL2_DATA_API AttributeKey<Int> sMaxMirrorDepth;
    static RDL2_DATA_API AttributeKey<Int> sMaxVolumeDepth;
    static RDL2_DATA_API AttributeKey<Int> sMaxPresenceDepth;
    // Note: hair material has glossy lobes. So the max depth
    // for hair materials is actually max(sMaxGlossyDepth, sMaxHairDepth)
    static RDL2_DATA_API AttributeKey<Int> sMaxHairDepth;
    static RDL2_DATA_API AttributeKey<Bool> sDisableOptimizedHairSampling;

    // The following is a control for max subsurface evaluations
    // after which it switches to a diffuse approximation
    static RDL2_DATA_API AttributeKey<Int> sMaxSubsurfacePerPath;

    static RDL2_DATA_API AttributeKey<Float> sTransparencyThreshold;
    static RDL2_DATA_API AttributeKey<Float> sPresenceThreshold;
    static RDL2_DATA_API AttributeKey<Float> sPresenceQuality;
    static RDL2_DATA_API AttributeKey<Float> sRussianRouletteThreshold;
    static RDL2_DATA_API AttributeKey<Bool> sLockFrameNoise;
    static RDL2_DATA_API AttributeKey<Float> sVolumeQuality;
    static RDL2_DATA_API AttributeKey<Float> sVolumeShadowQuality;
    static RDL2_DATA_API AttributeKey<Int> sVolumeIlluminationSamples;
    static RDL2_DATA_API AttributeKey<Float> sVolumeOpacityThreshold;
    static RDL2_DATA_API AttributeKey<Int> sVolumeOverlapMode;
    static RDL2_DATA_API AttributeKey<Int>  sVolumeIndirectSamples;

    //
    // Volume Multiple Scattering coefficient
    //
    static RDL2_DATA_API AttributeKey<Float> sVolumeAttenuationFactor;
    static RDL2_DATA_API AttributeKey<Float> sVolumeContributionFactor;
    static RDL2_DATA_API AttributeKey<Float> sVolumePhaseAttenuationFactor;

    //
    // Fireflies removal
    //

    static RDL2_DATA_API AttributeKey<Float> sSampleClampingValue;
    static RDL2_DATA_API AttributeKey<Int> sSampleClampingDepth;
    static RDL2_DATA_API AttributeKey<Float> sRoughnessClampingFactor;

    //
    // Filtering
    //

    static RDL2_DATA_API AttributeKey<Float> sTextureBlur;
    static RDL2_DATA_API AttributeKey<Float> sPixelFilterWidth;
    static RDL2_DATA_API AttributeKey<Int> sPixelFilterType;

    //
    // Deep file output
    //

    static RDL2_DATA_API AttributeKey<Int> sDeepFormat;
    static RDL2_DATA_API AttributeKey<Float> sDeepCurvatureTolerance;
    static RDL2_DATA_API AttributeKey<Float> sDeepZTolerance;
    static RDL2_DATA_API AttributeKey<Int> sDeepVolCompressionRes;
    static RDL2_DATA_API AttributeKey<StringVector> sDeepIDAttributeNames;

    static RDL2_DATA_API AttributeKey<String> sCryptoUVAttributeName;

    //
    // Caching
    //

    static RDL2_DATA_API AttributeKey<Int> sTextureCacheSizeMb;
    static RDL2_DATA_API AttributeKey<Int> sTextureFileHandleCount;
    static RDL2_DATA_API AttributeKey<Bool> sFastGeomUpdate;

    //
    // Checkpoint render
    //
    static RDL2_DATA_API AttributeKey<Bool>   sCheckpointActive; // The toggle for checkpoint render
    static RDL2_DATA_API AttributeKey<Float>  sCheckpointInterval; // Unit is minute
    static RDL2_DATA_API AttributeKey<Int>    sCheckpointQualitySteps;
    static RDL2_DATA_API AttributeKey<Float>  sCheckpointTimeCap; // Unit is minute
    static RDL2_DATA_API AttributeKey<Int>    sCheckpointSampleCap;
    static RDL2_DATA_API AttributeKey<Bool>   sCheckpointOverwrite;
    static RDL2_DATA_API AttributeKey<Int>    sCheckpointMode;
    static RDL2_DATA_API AttributeKey<Int>    sCheckpointStartSPP; // Samples per pixel
    static RDL2_DATA_API AttributeKey<Bool>   sCheckpointBgWrite;
    static RDL2_DATA_API AttributeKey<String> sCheckpointPostScript; // Post checkpoint lua script name
    static RDL2_DATA_API AttributeKey<Int>    sCheckpointTotalFiles; // for quality based checkpoint mode
    static RDL2_DATA_API AttributeKey<Int>    sCheckpointMaxBgCache; // for sCheckpointBgWrite = true
    // max threshold fraction of snapshot overhead
    static RDL2_DATA_API AttributeKey<Float>  sCheckpointMaxSnapshotOverhead;
    static RDL2_DATA_API AttributeKey<Float>  sCheckpointSnapshotInterval; // Unit is minute

    //
    // Resume render
    //
    static RDL2_DATA_API AttributeKey<Bool>   sResumableOutput;
    static RDL2_DATA_API AttributeKey<Bool>   sResumeRender;
    static RDL2_DATA_API AttributeKey<String> sOnResumeScript; // on resume lua script name

    //
    // Global overriding toggles
    //

    // The toggle for camera motion blur
    static RDL2_DATA_API AttributeKey<Bool> sEnableMotionBlur;
    // The toggle for camera depth of field
    static RDL2_DATA_API AttributeKey<Bool> sEnableDof;
    // The toggle for limiting the max subdivision
    static RDL2_DATA_API AttributeKey<Bool> sEnableMaxGeomResolution;
    // Max subdivision limit
    static RDL2_DATA_API AttributeKey<Int> sMaxGeomResolution;
    // The toggle for displacement map
    static RDL2_DATA_API AttributeKey<Bool> sEnableDisplacement;
    // The toggle for subsurface scattering
    static RDL2_DATA_API AttributeKey<Bool> sEnableSSS;
    // The toggle for shadow
    static RDL2_DATA_API AttributeKey<Bool> sEnableShadowing;
    static RDL2_DATA_API AttributeKey<Bool> sEnablePresenceShadows;
    static RDL2_DATA_API AttributeKey<Bool> sLightsVisibleInCameraKey;
    static RDL2_DATA_API AttributeKey<Bool> sPropagateVisibilityBounceType;
    static RDL2_DATA_API AttributeKey<Int>  sShadowTerminatorFix;

    //
    // Driver
    //

    // The machine ID. Machine IDs must be >= 0 and < numMachines.
    static RDL2_DATA_API AttributeKey<Int> sMachineId;

    // The number of machines in the cluster. If not rendering in a cluster, this is 1.
    static RDL2_DATA_API AttributeKey<Int> sNumMachines;

    // Task distribution type for multi-machine context.
    static RDL2_DATA_API AttributeKey<Int> sTaskDistributionType;

    // Batch/Realime mode tile scheduling pattern.
    static RDL2_DATA_API AttributeKey<Int> sBatchTileOrder;

    // Progressive mode tile scheduling pattern.
    static RDL2_DATA_API AttributeKey<Int> sProgressiveTileOrder;

    // Checkpoint mode tile scheduling pattern.
    static RDL2_DATA_API AttributeKey<Int> sCheckpointTileOrder;

    // The output image file path.
    static RDL2_DATA_API AttributeKey<String> sOutputFile;

    // Temporary directory
    static RDL2_DATA_API AttributeKey<String> sTemporaryDirectory;

    // The aov to use as the primary output
    static RDL2_DATA_API AttributeKey<SceneObject*> sPrimaryAov;

    // File output logic
    static RDL2_DATA_API AttributeKey<Bool> sTwoStageOutput;

    //
    // Logging
    //

    static RDL2_DATA_API AttributeKey<Bool> sDebugKey;
    static RDL2_DATA_API AttributeKey<Bool> sInfoKey;
    static RDL2_DATA_API AttributeKey<Rgb> sFatalColor;
    static RDL2_DATA_API AttributeKey<Bool> sFatalBool;
    static RDL2_DATA_API AttributeKey<Int> sFatalInt;
    static RDL2_DATA_API AttributeKey<Vec4f> sFatalVec4f;
    static RDL2_DATA_API AttributeKey<Rgba> sFatalRgba;
    static RDL2_DATA_API AttributeKey<Mat3f> sFatalMat3f;
    static RDL2_DATA_API AttributeKey<Mat4f> sFatalMat4f;
    static RDL2_DATA_API AttributeKey<Vec3f> sFatalNormal;
    // The statsfile file path.
    static RDL2_DATA_API AttributeKey<String> sStatsFile;

    // Athena Data Collection
    static RDL2_DATA_API AttributeKey<Bool> sAthenaDebug;

    //
    // Debug
    //

    // The pixel to debug, expressed in rezed / frame-viewport coordinates.
    static RDL2_DATA_API AttributeKey<IntVector> sDebugPixel;

    // Debug console
    static RDL2_DATA_API AttributeKey<Int> sDebugConsole;

    // Geometry validation
    static RDL2_DATA_API AttributeKey<Bool> sValidateGeometry;

    // capture multiple layers of presence for cryptomatte
    static RDL2_DATA_API AttributeKey<Bool> sCryptomatteMultiPresence;
};

} // namespace rdl2
} // namespace scene_rdl2

