#include "StdStructuredCodecSupport.h"

namespace spice::stdfile::detail
{
std::optional<StdEntryPayloadContent> parseStructured1(std::uint32_t key, const spice::root::EndianReader &r,
                                                       std::size_t offset, std::optional<StdReleaseProfile> profile)
{
    switch (key)
    {
    case 0x30000U: {
        StdUpsmokePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.spriteFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.endTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeTicks, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNodeRaw, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.positionOrOffset, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.taskCount, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.taskStaggerTicks, r, offset + 0x2aU, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalAcceleration, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.velocityFactors, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialSize, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.maximumSize, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
        readValue(v.sizeDelta, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.quadOrientation, r, offset + 0x48U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialAlpha, r, offset + 0x4aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30001U: {
        StdUpcirclePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.spriteFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.endTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeTicks, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.positionOrOffset, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.taskCount, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.taskStaggerTicks, r, offset + 0x2aU, profile, ProfileFieldPolicy::Common);
        readValue(v.circlePointCount, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved2e, r, offset + 0x2eU, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalSpeed, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.angularDeltaDegrees, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalAcceleration, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.quadSize, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.circleRadius, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30011U: {
        StdUpcircleexPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.spriteFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.endTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeTicks, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.positionOrOffset, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNodeRaw, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.taskCount, r, offset + 0x2aU, profile, ProfileFieldPolicy::Common);
        readValue(v.taskStaggerTicks, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.circlePointCount, r, offset + 0x2eU, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalSpeed, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.angularDeltaDegrees, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalAcceleration, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.quadSize, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.sizeDelta, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
        readValue(v.circleRadius, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.radiusDelta, r, offset + 0x48U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x4cU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30005U: {
        StdPutmodelExPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.modelFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutStart, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInStart, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNodeRaw, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialPosition, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.selectorDurationPairs, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatFirst, r, offset + 0x138U, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatLast, r, offset + 0x13aU, profile, ProfileFieldPolicy::Common);
        readValue(v.positionDelta, r, offset + 0x13cU, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDeltaDegrees, r, offset + 0x148U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleDeltaA, r, offset + 0x154U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleAStart, r, offset + 0x160U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleATicks, r, offset + 0x162U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialScale, r, offset + 0x164U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleDeltaB, r, offset + 0x170U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleBStart, r, offset + 0x17cU, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleBTicks, r, offset + 0x17eU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureStripA, r, offset + 0x180U, profile, ProfileFieldPolicy::Common);
        readValue(v.textureStripB, r, offset + 0x182U, profile, ProfileFieldPolicy::Common);
        readValue(v.motionFrameDelta, r, offset + 0x184U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerStart, r, offset + 0x188U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerEnd, r, offset + 0x18aU, profile, ProfileFieldPolicy::Common);
        readValue(v.quadOrientation, r, offset + 0x18cU, profile, ProfileFieldPolicy::Common);
        readValue(v.breakupTick, r, offset + 0x18eU, profile, ProfileFieldPolicy::Common);
        readValue(v.breakupVector, r, offset + 0x190U, profile, ProfileFieldPolicy::Common);
        readValue(v.breakupScalar, r, offset + 0x19cU, profile, ProfileFieldPolicy::Common);
        readValue(v.breakupArgumentA, r, offset + 0x1a0U, profile, ProfileFieldPolicy::Common);
        readValue(v.breakupArgumentB, r, offset + 0x1a2U, profile, ProfileFieldPolicy::Common);
        readValue(v.positionStart, r, offset + 0x1a4U, profile, ProfileFieldPolicy::Common);
        readValue(v.positionEnd, r, offset + 0x1a6U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30006U: {
        StdPutitemPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.cleanupFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Cleanup);
        readValue(v.resourceKeyOrContextSelector, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.modelFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.modelNodeOrdinal, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved16, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.position, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30008U: {
        StdUpsmokeExPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.smokeFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.randomDelayDivisor, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.endTick, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.copiesPerGroup, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.staggerTicks, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalAcceleration, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.velocity, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.sizeControls, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.quadOrientation, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureDurationPairs, r, offset + 0x3eU, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatFirst, r, offset + 0x13eU, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatLast, r, offset + 0x140U, profile, ProfileFieldPolicy::Common);
        readValue(v.groupCount, r, offset + 0x142U, profile, ProfileFieldPolicy::Common);
        readValue(v.baseSpread, r, offset + 0x144U, profile, ProfileFieldPolicy::Common);
        readValue(v.baseHeight, r, offset + 0x148U, profile, ProfileFieldPolicy::Common);
        readValue(v.randomSpread, r, offset + 0x14cU, profile, ProfileFieldPolicy::Common);
        readValue(v.randomHeight, r, offset + 0x150U, profile, ProfileFieldPolicy::Common);
        readValue(v.radiusBoundA, r, offset + 0x154U, profile, ProfileFieldPolicy::Common);
        readValue(v.radiusBoundB, r, offset + 0x158U, profile, ProfileFieldPolicy::Common);
        readValue(v.ignoredAlphaOnTracedPath, r, offset + 0x15cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved15e, r, offset + 0x15eU, profile, ProfileFieldPolicy::Common);
        readValue(v.position, r, offset + 0x160U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30009U: {
        StdPolybordPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.optionalResourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.trailFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeStart, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeTicks, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.historyPointCount, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.historySamplePeriod, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNode, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.firstEndpoint, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondEndpoint, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.optionalCapPosition, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.colorBytes, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved48, r, offset + 0x48U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3000fU: {
        StdStageFadePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstStart, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstDuration, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondStart, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondDuration, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.thirdStart, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.thirdDuration, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.fourthStart, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.fourthDuration, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.stageFadeFlags, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved22, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30010U: {
        StdWeaponContPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionStart, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionEnd, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionPeriod, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.childFadeTicks, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.motionBoundaryA, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.motionBoundaryB, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.firstFadeStart, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.firstFadeTicks, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.secondFadeStart, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondFadeTicks, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        readValue(v.weaponSelector, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved26, r, offset + 0x26U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30012U: {
        StdFadeModelPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.modelFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutStart, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInStart, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNodeRaw, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialPosition, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.positionDelta, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDeltaDegrees, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleDeltaA, r, offset + 0x50U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleAStart, r, offset + 0x5cU, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleATicks, r, offset + 0x5eU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialScale, r, offset + 0x60U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleDeltaB, r, offset + 0x6cU, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleBStart, r, offset + 0x78U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleBTicks, r, offset + 0x7aU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureStripA, r, offset + 0x7cU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureStripB, r, offset + 0x7eU, profile, ProfileFieldPolicy::Common);
        readValue(v.motionFrameDelta, r, offset + 0x80U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerStart, r, offset + 0x84U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerEnd, r, offset + 0x86U, profile, ProfileFieldPolicy::Common);
        readValue(v.positionStart, r, offset + 0x88U, profile, ProfileFieldPolicy::Common);
        readValue(v.positionEnd, r, offset + 0x8aU, profile, ProfileFieldPolicy::Common);
        readValue(v.childEmissionPeriod, r, offset + 0x8cU, profile, ProfileFieldPolicy::Common);
        readValue(v.childFadeTicks, r, offset + 0x8eU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30013U: {
        StdTargetModelPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.modelFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionStartTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionEndTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.childFadeOutStart, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.childFadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.childFadeOutTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNodeRaw, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorOffset, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved2c, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.targetDirectionSpeed, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.childEulerDeltaDegrees, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.childScaleDelta, r, offset + 0x48U, profile, ProfileFieldPolicy::Common);
        readValue(v.childScaleStart, r, offset + 0x54U, profile, ProfileFieldPolicy::Common);
        readValue(v.childScaleTicks, r, offset + 0x56U, profile, ProfileFieldPolicy::Common);
        readValue(v.childInitialScale, r, offset + 0x58U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstChildTextureA, r, offset + 0x64U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstChildTextureB, r, offset + 0x66U, profile, ProfileFieldPolicy::Common);
        readValue(v.childMotionDelta, r, offset + 0x68U, profile, ProfileFieldPolicy::Common);
        readValue(v.childEulerStart, r, offset + 0x6cU, profile, ProfileFieldPolicy::Common);
        readValue(v.childEulerEnd, r, offset + 0x6eU, profile, ProfileFieldPolicy::Common);
        readValue(v.childPositionStart, r, offset + 0x70U, profile, ProfileFieldPolicy::Common);
        readValue(v.childPositionEnd, r, offset + 0x72U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionPeriod, r, offset + 0x74U, profile, ProfileFieldPolicy::Common);
        readValue(v.childEmissionPeriod, r, offset + 0x76U, profile, ProfileFieldPolicy::Common);
        readValue(v.childFadeTicks, r, offset + 0x78U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved7a, r, offset + 0x7aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30014U: {
        StdTargetSprPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.spriteFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionEnd, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.childFadeOutDelay, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNode, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.emitterPosition, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetSpeed, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.sizeDelta, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.sizeStart, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved36, r, offset + 0x36U, profile, ProfileFieldPolicy::Common);
        readValue(v.maximumSize, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialSize, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.movementStart, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
        readValue(v.movementEnd, r, offset + 0x42U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionPeriod, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.textureDurationPairs, r, offset + 0x46U, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatFirst, r, offset + 0x146U, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatLast, r, offset + 0x148U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved14a, r, offset + 0x14aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30016U: {
        StdCharaColorPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.colorBytes, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialColorScalar, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.maximumColorScalar, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstScalarDelta, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.secondScalarDelta, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstStartTick, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstEndTick, r, offset + 0x26U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondStartTick, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondEndTick, r, offset + 0x2aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30017U: {
        StdPolywallPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.wallFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutStart, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInStart, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1e, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialScale, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleDelta, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleStart, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleTicks, r, offset + 0x3aU, profile, ProfileFieldPolicy::Common);
        readValue(v.quadVertices, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.vertexColors, r, offset + 0x6cU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureDeltaU, r, offset + 0x7cU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureDeltaV, r, offset + 0x7eU, profile, ProfileFieldPolicy::Common);
        readValue(v.rendererBits, r, offset + 0x80U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30018U: {
        StdTexchangePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    default:
        return std::nullopt;
    }
}
std::optional<std::vector<std::uint8_t>> encodeStructured1(const StdEntryPayloadContent &content,
                                                           spice::root::Endian endian)
{
    if (const auto *v = std::get_if<StdUpsmokePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x4cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->spriteFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->endTick);
        writeValue(w, v->fadeTicks);
        writeValue(w, v->anchorNodeRaw);
        writeValue(w, v->positionOrOffset);
        writeValue(w, v->taskCount);
        writeValue(w, v->taskStaggerTicks);
        writeValue(w, v->verticalAcceleration);
        writeValue(w, v->velocityFactors);
        writeValue(w, v->initialSize);
        writeValue(w, v->maximumSize);
        writeValue(w, v->sizeDelta);
        writeValue(w, v->quadOrientation);
        writeValue(w, v->initialAlpha);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdUpcirclePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x44U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->spriteFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->endTick);
        writeValue(w, v->fadeTicks);
        writeValue(w, v->preserved1a);
        writeValue(w, v->positionOrOffset);
        writeValue(w, v->taskCount);
        writeValue(w, v->taskStaggerTicks);
        writeValue(w, v->circlePointCount);
        writeValue(w, v->preserved2e);
        writeValue(w, v->verticalSpeed);
        writeValue(w, v->angularDeltaDegrees);
        writeValue(w, v->verticalAcceleration);
        writeValue(w, v->quadSize);
        writeValue(w, v->circleRadius);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdUpcircleexPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x58U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->spriteFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->endTick);
        writeValue(w, v->fadeTicks);
        writeValue(w, v->preserved1a);
        writeValue(w, v->positionOrOffset);
        writeValue(w, v->anchorNodeRaw);
        writeValue(w, v->taskCount);
        writeValue(w, v->taskStaggerTicks);
        writeValue(w, v->circlePointCount);
        writeValue(w, v->verticalSpeed);
        writeValue(w, v->angularDeltaDegrees);
        writeValue(w, v->verticalAcceleration);
        writeValue(w, v->quadSize);
        writeValue(w, v->sizeDelta);
        writeValue(w, v->circleRadius);
        writeValue(w, v->radiusDelta);
        writeValue(w, v->eulerDegrees);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPutmodelExPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x1a8U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->modelFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->fadeOutStart);
        writeValue(w, v->fadeInStart);
        writeValue(w, v->fadeInTicks);
        writeValue(w, v->fadeOutTicks);
        writeValue(w, v->anchorNodeRaw);
        writeValue(w, v->initialPosition);
        writeValue(w, v->eulerDegrees);
        writeValue(w, v->selectorDurationPairs);
        writeValue(w, v->repeatFirst);
        writeValue(w, v->repeatLast);
        writeValue(w, v->positionDelta);
        writeValue(w, v->eulerDeltaDegrees);
        writeValue(w, v->scaleDeltaA);
        writeValue(w, v->scaleAStart);
        writeValue(w, v->scaleATicks);
        writeValue(w, v->initialScale);
        writeValue(w, v->scaleDeltaB);
        writeValue(w, v->scaleBStart);
        writeValue(w, v->scaleBTicks);
        writeValue(w, v->textureStripA);
        writeValue(w, v->textureStripB);
        writeValue(w, v->motionFrameDelta);
        writeValue(w, v->eulerStart);
        writeValue(w, v->eulerEnd);
        writeValue(w, v->quadOrientation);
        writeValue(w, v->breakupTick);
        writeValue(w, v->breakupVector);
        writeValue(w, v->breakupScalar);
        writeValue(w, v->breakupArgumentA);
        writeValue(w, v->breakupArgumentB);
        writeValue(w, v->positionStart);
        writeValue(w, v->positionEnd);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPutitemPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x30U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->cleanupFlags);
        writeValue(w, v->resourceKeyOrContextSelector);
        writeValue(w, v->preserved0c);
        writeValue(w, v->modelFlags);
        writeValue(w, v->modelNodeOrdinal);
        writeValue(w, v->preserved16);
        writeValue(w, v->position);
        writeValue(w, v->eulerDegrees);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdUpsmokeExPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x16cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->smokeFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->randomDelayDivisor);
        writeValue(w, v->endTick);
        writeValue(w, v->fadeTicks);
        writeValue(w, v->copiesPerGroup);
        writeValue(w, v->staggerTicks);
        writeValue(w, v->verticalAcceleration);
        writeValue(w, v->velocity);
        writeValue(w, v->sizeControls);
        writeValue(w, v->quadOrientation);
        writeValue(w, v->textureDurationPairs);
        writeValue(w, v->repeatFirst);
        writeValue(w, v->repeatLast);
        writeValue(w, v->groupCount);
        writeValue(w, v->baseSpread);
        writeValue(w, v->baseHeight);
        writeValue(w, v->randomSpread);
        writeValue(w, v->randomHeight);
        writeValue(w, v->radiusBoundA);
        writeValue(w, v->radiusBoundB);
        writeValue(w, v->ignoredAlphaOnTracedPath);
        writeValue(w, v->preserved15e);
        writeValue(w, v->position);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPolybordPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x50U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->optionalResourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->trailFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->fadeStart);
        writeValue(w, v->fadeTicks);
        writeValue(w, v->historyPointCount);
        writeValue(w, v->historySamplePeriod);
        writeValue(w, v->anchorNode);
        writeValue(w, v->firstEndpoint);
        writeValue(w, v->secondEndpoint);
        writeValue(w, v->optionalCapPosition);
        writeValue(w, v->colorBytes);
        writeValue(w, v->preserved48);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdStageFadePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x28U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->firstStart);
        writeValue(w, v->firstDuration);
        writeValue(w, v->secondStart);
        writeValue(w, v->secondDuration);
        writeValue(w, v->thirdStart);
        writeValue(w, v->thirdDuration);
        writeValue(w, v->fourthStart);
        writeValue(w, v->fourthDuration);
        writeValue(w, v->stageFadeFlags);
        writeValue(w, v->preserved22);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdWeaponContPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x28U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->emissionStart);
        writeValue(w, v->emissionEnd);
        writeValue(w, v->emissionPeriod);
        writeValue(w, v->childFadeTicks);
        writeValue(w, v->motionBoundaryA);
        writeValue(w, v->motionBoundaryB);
        writeValue(w, v->firstFadeStart);
        writeValue(w, v->firstFadeTicks);
        writeValue(w, v->secondFadeStart);
        writeValue(w, v->secondFadeTicks);
        writeValue(w, v->weaponSelector);
        writeValue(w, v->preserved26);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdFadeModelPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x90U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->modelFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->fadeOutStart);
        writeValue(w, v->fadeInStart);
        writeValue(w, v->fadeInTicks);
        writeValue(w, v->fadeOutTicks);
        writeValue(w, v->anchorNodeRaw);
        writeValue(w, v->initialPosition);
        writeValue(w, v->eulerDegrees);
        writeValue(w, v->positionDelta);
        writeValue(w, v->eulerDeltaDegrees);
        writeValue(w, v->scaleDeltaA);
        writeValue(w, v->scaleAStart);
        writeValue(w, v->scaleATicks);
        writeValue(w, v->initialScale);
        writeValue(w, v->scaleDeltaB);
        writeValue(w, v->scaleBStart);
        writeValue(w, v->scaleBTicks);
        writeValue(w, v->textureStripA);
        writeValue(w, v->textureStripB);
        writeValue(w, v->motionFrameDelta);
        writeValue(w, v->eulerStart);
        writeValue(w, v->eulerEnd);
        writeValue(w, v->positionStart);
        writeValue(w, v->positionEnd);
        writeValue(w, v->childEmissionPeriod);
        writeValue(w, v->childFadeTicks);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdTargetModelPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x7cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->modelFlags);
        writeValue(w, v->emissionStartTick);
        writeValue(w, v->emissionEndTick);
        writeValue(w, v->childFadeOutStart);
        writeValue(w, v->childFadeInTicks);
        writeValue(w, v->childFadeOutTicks);
        writeValue(w, v->anchorNodeRaw);
        writeValue(w, v->anchorOffset);
        writeValue(w, v->preserved2c);
        writeValue(w, v->targetDirectionSpeed);
        writeValue(w, v->childEulerDeltaDegrees);
        writeValue(w, v->childScaleDelta);
        writeValue(w, v->childScaleStart);
        writeValue(w, v->childScaleTicks);
        writeValue(w, v->childInitialScale);
        writeValue(w, v->firstChildTextureA);
        writeValue(w, v->firstChildTextureB);
        writeValue(w, v->childMotionDelta);
        writeValue(w, v->childEulerStart);
        writeValue(w, v->childEulerEnd);
        writeValue(w, v->childPositionStart);
        writeValue(w, v->childPositionEnd);
        writeValue(w, v->emissionPeriod);
        writeValue(w, v->childEmissionPeriod);
        writeValue(w, v->childFadeTicks);
        writeValue(w, v->preserved7a);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdTargetSprPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x14cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->spriteFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->emissionEnd);
        writeValue(w, v->childFadeOutDelay);
        writeValue(w, v->fadeInTicks);
        writeValue(w, v->fadeOutTicks);
        writeValue(w, v->anchorNode);
        writeValue(w, v->emitterPosition);
        writeValue(w, v->targetSpeed);
        writeValue(w, v->sizeDelta);
        writeValue(w, v->sizeStart);
        writeValue(w, v->preserved36);
        writeValue(w, v->maximumSize);
        writeValue(w, v->initialSize);
        writeValue(w, v->movementStart);
        writeValue(w, v->movementEnd);
        writeValue(w, v->emissionPeriod);
        writeValue(w, v->textureDurationPairs);
        writeValue(w, v->repeatFirst);
        writeValue(w, v->repeatLast);
        writeValue(w, v->preserved14a);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdCharaColorPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x2cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->colorBytes);
        writeValue(w, v->initialColorScalar);
        writeValue(w, v->maximumColorScalar);
        writeValue(w, v->firstScalarDelta);
        writeValue(w, v->secondScalarDelta);
        writeValue(w, v->firstStartTick);
        writeValue(w, v->firstEndTick);
        writeValue(w, v->secondStartTick);
        writeValue(w, v->secondEndTick);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPolywallPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x84U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->wallFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->fadeOutStart);
        writeValue(w, v->fadeInStart);
        writeValue(w, v->fadeInTicks);
        writeValue(w, v->fadeOutTicks);
        writeValue(w, v->preserved1e);
        writeValue(w, v->initialScale);
        writeValue(w, v->scaleDelta);
        writeValue(w, v->scaleStart);
        writeValue(w, v->scaleTicks);
        writeValue(w, v->quadVertices);
        writeValue(w, v->vertexColors);
        writeValue(w, v->textureDeltaU);
        writeValue(w, v->textureDeltaV);
        writeValue(w, v->rendererBits);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdTexchangePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x2cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        return w.take_data();
    }
    return std::nullopt;
}
std::optional<StructuredPayloadInfo> infoStructured1(const StdEntryPayloadContent &content,
                                                     std::optional<StdReleaseProfile> profile)
{
    if (const auto *v = std::get_if<StdUpsmokePayload>(&content))
    {
        return StructuredPayloadInfo{0x30000U, 0x4cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdUpcirclePayload>(&content))
    {
        return StructuredPayloadInfo{0x30001U, 0x44U, true, false, true};
    }
    if (const auto *v = std::get_if<StdUpcircleexPayload>(&content))
    {
        return StructuredPayloadInfo{0x30011U, 0x58U, true, false, true};
    }
    if (const auto *v = std::get_if<StdPutmodelExPayload>(&content))
    {
        return StructuredPayloadInfo{0x30005U, 0x1a8U, true, false, true};
    }
    if (const auto *v = std::get_if<StdPutitemPayload>(&content))
    {
        return StructuredPayloadInfo{0x30006U, 0x30U, true, true,
                                     validProfileField(v->cleanupFlags, profile, ProfileFieldPolicy::Cleanup)};
    }
    if (const auto *v = std::get_if<StdUpsmokeExPayload>(&content))
    {
        return StructuredPayloadInfo{0x30008U, 0x16cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdPolybordPayload>(&content))
    {
        return StructuredPayloadInfo{0x30009U, 0x50U, true, false, true};
    }
    if (const auto *v = std::get_if<StdStageFadePayload>(&content))
    {
        return StructuredPayloadInfo{0x3000fU, 0x28U, true, false, true};
    }
    if (const auto *v = std::get_if<StdWeaponContPayload>(&content))
    {
        return StructuredPayloadInfo{0x30010U, 0x28U, true, false, true};
    }
    if (const auto *v = std::get_if<StdFadeModelPayload>(&content))
    {
        return StructuredPayloadInfo{0x30012U, 0x90U, true, false, true};
    }
    if (const auto *v = std::get_if<StdTargetModelPayload>(&content))
    {
        return StructuredPayloadInfo{0x30013U, 0x7cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdTargetSprPayload>(&content))
    {
        return StructuredPayloadInfo{0x30014U, 0x14cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdCharaColorPayload>(&content))
    {
        return StructuredPayloadInfo{0x30016U, 0x2cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdPolywallPayload>(&content))
    {
        return StructuredPayloadInfo{0x30017U, 0x84U, true, false, true};
    }
    if (const auto *v = std::get_if<StdTexchangePayload>(&content))
    {
        return StructuredPayloadInfo{0x30018U, 0x2cU, true, false, true};
    }
    return std::nullopt;
}
bool jsonStructured1(std::ostream &out, const StdEntryPayloadContent &content)
{
    if (const auto *v = std::get_if<StdUpsmokePayload>(&content))
    {
        out << "{\"kind\":\"upsmoke\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"spriteFlags\":";
        jsonValue(out, v->spriteFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"endTick\":";
        jsonValue(out, v->endTick);
        out << ",\"fadeTicks\":";
        jsonValue(out, v->fadeTicks);
        out << ",\"anchorNodeRaw\":";
        jsonValue(out, v->anchorNodeRaw);
        out << ",\"positionOrOffset\":";
        jsonValue(out, v->positionOrOffset);
        out << ",\"taskCount\":";
        jsonValue(out, v->taskCount);
        out << ",\"taskStaggerTicks\":";
        jsonValue(out, v->taskStaggerTicks);
        out << ",\"verticalAcceleration\":";
        jsonValue(out, v->verticalAcceleration);
        out << ",\"velocityFactors\":";
        jsonValue(out, v->velocityFactors);
        out << ",\"initialSize\":";
        jsonValue(out, v->initialSize);
        out << ",\"maximumSize\":";
        jsonValue(out, v->maximumSize);
        out << ",\"sizeDelta\":";
        jsonValue(out, v->sizeDelta);
        out << ",\"quadOrientation\":";
        jsonValue(out, v->quadOrientation);
        out << ",\"initialAlpha\":";
        jsonValue(out, v->initialAlpha);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdUpcirclePayload>(&content))
    {
        out << "{\"kind\":\"upcircle\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"spriteFlags\":";
        jsonValue(out, v->spriteFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"endTick\":";
        jsonValue(out, v->endTick);
        out << ",\"fadeTicks\":";
        jsonValue(out, v->fadeTicks);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"positionOrOffset\":";
        jsonValue(out, v->positionOrOffset);
        out << ",\"taskCount\":";
        jsonValue(out, v->taskCount);
        out << ",\"taskStaggerTicks\":";
        jsonValue(out, v->taskStaggerTicks);
        out << ",\"circlePointCount\":";
        jsonValue(out, v->circlePointCount);
        out << ",\"preserved2e\":";
        jsonValue(out, v->preserved2e);
        out << ",\"verticalSpeed\":";
        jsonValue(out, v->verticalSpeed);
        out << ",\"angularDeltaDegrees\":";
        jsonValue(out, v->angularDeltaDegrees);
        out << ",\"verticalAcceleration\":";
        jsonValue(out, v->verticalAcceleration);
        out << ",\"quadSize\":";
        jsonValue(out, v->quadSize);
        out << ",\"circleRadius\":";
        jsonValue(out, v->circleRadius);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdUpcircleexPayload>(&content))
    {
        out << "{\"kind\":\"upcircleex\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"spriteFlags\":";
        jsonValue(out, v->spriteFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"endTick\":";
        jsonValue(out, v->endTick);
        out << ",\"fadeTicks\":";
        jsonValue(out, v->fadeTicks);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"positionOrOffset\":";
        jsonValue(out, v->positionOrOffset);
        out << ",\"anchorNodeRaw\":";
        jsonValue(out, v->anchorNodeRaw);
        out << ",\"taskCount\":";
        jsonValue(out, v->taskCount);
        out << ",\"taskStaggerTicks\":";
        jsonValue(out, v->taskStaggerTicks);
        out << ",\"circlePointCount\":";
        jsonValue(out, v->circlePointCount);
        out << ",\"verticalSpeed\":";
        jsonValue(out, v->verticalSpeed);
        out << ",\"angularDeltaDegrees\":";
        jsonValue(out, v->angularDeltaDegrees);
        out << ",\"verticalAcceleration\":";
        jsonValue(out, v->verticalAcceleration);
        out << ",\"quadSize\":";
        jsonValue(out, v->quadSize);
        out << ",\"sizeDelta\":";
        jsonValue(out, v->sizeDelta);
        out << ",\"circleRadius\":";
        jsonValue(out, v->circleRadius);
        out << ",\"radiusDelta\":";
        jsonValue(out, v->radiusDelta);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPutmodelExPayload>(&content))
    {
        out << "{\"kind\":\"putmodelEx\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"modelFlags\":";
        jsonValue(out, v->modelFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"fadeOutStart\":";
        jsonValue(out, v->fadeOutStart);
        out << ",\"fadeInStart\":";
        jsonValue(out, v->fadeInStart);
        out << ",\"fadeInTicks\":";
        jsonValue(out, v->fadeInTicks);
        out << ",\"fadeOutTicks\":";
        jsonValue(out, v->fadeOutTicks);
        out << ",\"anchorNodeRaw\":";
        jsonValue(out, v->anchorNodeRaw);
        out << ",\"initialPosition\":";
        jsonValue(out, v->initialPosition);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << ",\"selectorDurationPairs\":";
        jsonValue(out, v->selectorDurationPairs);
        out << ",\"repeatFirst\":";
        jsonValue(out, v->repeatFirst);
        out << ",\"repeatLast\":";
        jsonValue(out, v->repeatLast);
        out << ",\"positionDelta\":";
        jsonValue(out, v->positionDelta);
        out << ",\"eulerDeltaDegrees\":";
        jsonValue(out, v->eulerDeltaDegrees);
        out << ",\"scaleDeltaA\":";
        jsonValue(out, v->scaleDeltaA);
        out << ",\"scaleAStart\":";
        jsonValue(out, v->scaleAStart);
        out << ",\"scaleATicks\":";
        jsonValue(out, v->scaleATicks);
        out << ",\"initialScale\":";
        jsonValue(out, v->initialScale);
        out << ",\"scaleDeltaB\":";
        jsonValue(out, v->scaleDeltaB);
        out << ",\"scaleBStart\":";
        jsonValue(out, v->scaleBStart);
        out << ",\"scaleBTicks\":";
        jsonValue(out, v->scaleBTicks);
        out << ",\"textureStripA\":";
        jsonValue(out, v->textureStripA);
        out << ",\"textureStripB\":";
        jsonValue(out, v->textureStripB);
        out << ",\"motionFrameDelta\":";
        jsonValue(out, v->motionFrameDelta);
        out << ",\"eulerStart\":";
        jsonValue(out, v->eulerStart);
        out << ",\"eulerEnd\":";
        jsonValue(out, v->eulerEnd);
        out << ",\"quadOrientation\":";
        jsonValue(out, v->quadOrientation);
        out << ",\"breakupTick\":";
        jsonValue(out, v->breakupTick);
        out << ",\"breakupVector\":";
        jsonValue(out, v->breakupVector);
        out << ",\"breakupScalar\":";
        jsonValue(out, v->breakupScalar);
        out << ",\"breakupArgumentA\":";
        jsonValue(out, v->breakupArgumentA);
        out << ",\"breakupArgumentB\":";
        jsonValue(out, v->breakupArgumentB);
        out << ",\"positionStart\":";
        jsonValue(out, v->positionStart);
        out << ",\"positionEnd\":";
        jsonValue(out, v->positionEnd);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPutitemPayload>(&content))
    {
        out << "{\"kind\":\"putitem\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"cleanupFlags\":";
        jsonValue(out, v->cleanupFlags);
        out << ",\"resourceKeyOrContextSelector\":";
        jsonValue(out, v->resourceKeyOrContextSelector);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"modelFlags\":";
        jsonValue(out, v->modelFlags);
        out << ",\"modelNodeOrdinal\":";
        jsonValue(out, v->modelNodeOrdinal);
        out << ",\"preserved16\":";
        jsonValue(out, v->preserved16);
        out << ",\"position\":";
        jsonValue(out, v->position);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdUpsmokeExPayload>(&content))
    {
        out << "{\"kind\":\"upsmokeEx\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"smokeFlags\":";
        jsonValue(out, v->smokeFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"randomDelayDivisor\":";
        jsonValue(out, v->randomDelayDivisor);
        out << ",\"endTick\":";
        jsonValue(out, v->endTick);
        out << ",\"fadeTicks\":";
        jsonValue(out, v->fadeTicks);
        out << ",\"copiesPerGroup\":";
        jsonValue(out, v->copiesPerGroup);
        out << ",\"staggerTicks\":";
        jsonValue(out, v->staggerTicks);
        out << ",\"verticalAcceleration\":";
        jsonValue(out, v->verticalAcceleration);
        out << ",\"velocity\":";
        jsonValue(out, v->velocity);
        out << ",\"sizeControls\":";
        jsonValue(out, v->sizeControls);
        out << ",\"quadOrientation\":";
        jsonValue(out, v->quadOrientation);
        out << ",\"textureDurationPairs\":";
        jsonValue(out, v->textureDurationPairs);
        out << ",\"repeatFirst\":";
        jsonValue(out, v->repeatFirst);
        out << ",\"repeatLast\":";
        jsonValue(out, v->repeatLast);
        out << ",\"groupCount\":";
        jsonValue(out, v->groupCount);
        out << ",\"baseSpread\":";
        jsonValue(out, v->baseSpread);
        out << ",\"baseHeight\":";
        jsonValue(out, v->baseHeight);
        out << ",\"randomSpread\":";
        jsonValue(out, v->randomSpread);
        out << ",\"randomHeight\":";
        jsonValue(out, v->randomHeight);
        out << ",\"radiusBoundA\":";
        jsonValue(out, v->radiusBoundA);
        out << ",\"radiusBoundB\":";
        jsonValue(out, v->radiusBoundB);
        out << ",\"ignoredAlphaOnTracedPath\":";
        jsonValue(out, v->ignoredAlphaOnTracedPath);
        out << ",\"preserved15e\":";
        jsonValue(out, v->preserved15e);
        out << ",\"position\":";
        jsonValue(out, v->position);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPolybordPayload>(&content))
    {
        out << "{\"kind\":\"polybord\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"optionalResourceKey\":";
        jsonValue(out, v->optionalResourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"trailFlags\":";
        jsonValue(out, v->trailFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"fadeStart\":";
        jsonValue(out, v->fadeStart);
        out << ",\"fadeTicks\":";
        jsonValue(out, v->fadeTicks);
        out << ",\"historyPointCount\":";
        jsonValue(out, v->historyPointCount);
        out << ",\"historySamplePeriod\":";
        jsonValue(out, v->historySamplePeriod);
        out << ",\"anchorNode\":";
        jsonValue(out, v->anchorNode);
        out << ",\"firstEndpoint\":";
        jsonValue(out, v->firstEndpoint);
        out << ",\"secondEndpoint\":";
        jsonValue(out, v->secondEndpoint);
        out << ",\"optionalCapPosition\":";
        jsonValue(out, v->optionalCapPosition);
        out << ",\"colorBytes\":";
        jsonValue(out, v->colorBytes);
        out << ",\"preserved48\":";
        jsonValue(out, v->preserved48);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdStageFadePayload>(&content))
    {
        out << "{\"kind\":\"stageFade\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"preserved08\":";
        jsonValue(out, v->preserved08);
        out << ",\"firstStart\":";
        jsonValue(out, v->firstStart);
        out << ",\"firstDuration\":";
        jsonValue(out, v->firstDuration);
        out << ",\"secondStart\":";
        jsonValue(out, v->secondStart);
        out << ",\"secondDuration\":";
        jsonValue(out, v->secondDuration);
        out << ",\"thirdStart\":";
        jsonValue(out, v->thirdStart);
        out << ",\"thirdDuration\":";
        jsonValue(out, v->thirdDuration);
        out << ",\"fourthStart\":";
        jsonValue(out, v->fourthStart);
        out << ",\"fourthDuration\":";
        jsonValue(out, v->fourthDuration);
        out << ",\"stageFadeFlags\":";
        jsonValue(out, v->stageFadeFlags);
        out << ",\"preserved22\":";
        jsonValue(out, v->preserved22);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdWeaponContPayload>(&content))
    {
        out << "{\"kind\":\"weaponCont\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"preserved08\":";
        jsonValue(out, v->preserved08);
        out << ",\"emissionStart\":";
        jsonValue(out, v->emissionStart);
        out << ",\"emissionEnd\":";
        jsonValue(out, v->emissionEnd);
        out << ",\"emissionPeriod\":";
        jsonValue(out, v->emissionPeriod);
        out << ",\"childFadeTicks\":";
        jsonValue(out, v->childFadeTicks);
        out << ",\"motionBoundaryA\":";
        jsonValue(out, v->motionBoundaryA);
        out << ",\"motionBoundaryB\":";
        jsonValue(out, v->motionBoundaryB);
        out << ",\"firstFadeStart\":";
        jsonValue(out, v->firstFadeStart);
        out << ",\"firstFadeTicks\":";
        jsonValue(out, v->firstFadeTicks);
        out << ",\"secondFadeStart\":";
        jsonValue(out, v->secondFadeStart);
        out << ",\"secondFadeTicks\":";
        jsonValue(out, v->secondFadeTicks);
        out << ",\"weaponSelector\":";
        jsonValue(out, v->weaponSelector);
        out << ",\"preserved26\":";
        jsonValue(out, v->preserved26);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdFadeModelPayload>(&content))
    {
        out << "{\"kind\":\"fadeModel\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"modelFlags\":";
        jsonValue(out, v->modelFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"fadeOutStart\":";
        jsonValue(out, v->fadeOutStart);
        out << ",\"fadeInStart\":";
        jsonValue(out, v->fadeInStart);
        out << ",\"fadeInTicks\":";
        jsonValue(out, v->fadeInTicks);
        out << ",\"fadeOutTicks\":";
        jsonValue(out, v->fadeOutTicks);
        out << ",\"anchorNodeRaw\":";
        jsonValue(out, v->anchorNodeRaw);
        out << ",\"initialPosition\":";
        jsonValue(out, v->initialPosition);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << ",\"positionDelta\":";
        jsonValue(out, v->positionDelta);
        out << ",\"eulerDeltaDegrees\":";
        jsonValue(out, v->eulerDeltaDegrees);
        out << ",\"scaleDeltaA\":";
        jsonValue(out, v->scaleDeltaA);
        out << ",\"scaleAStart\":";
        jsonValue(out, v->scaleAStart);
        out << ",\"scaleATicks\":";
        jsonValue(out, v->scaleATicks);
        out << ",\"initialScale\":";
        jsonValue(out, v->initialScale);
        out << ",\"scaleDeltaB\":";
        jsonValue(out, v->scaleDeltaB);
        out << ",\"scaleBStart\":";
        jsonValue(out, v->scaleBStart);
        out << ",\"scaleBTicks\":";
        jsonValue(out, v->scaleBTicks);
        out << ",\"textureStripA\":";
        jsonValue(out, v->textureStripA);
        out << ",\"textureStripB\":";
        jsonValue(out, v->textureStripB);
        out << ",\"motionFrameDelta\":";
        jsonValue(out, v->motionFrameDelta);
        out << ",\"eulerStart\":";
        jsonValue(out, v->eulerStart);
        out << ",\"eulerEnd\":";
        jsonValue(out, v->eulerEnd);
        out << ",\"positionStart\":";
        jsonValue(out, v->positionStart);
        out << ",\"positionEnd\":";
        jsonValue(out, v->positionEnd);
        out << ",\"childEmissionPeriod\":";
        jsonValue(out, v->childEmissionPeriod);
        out << ",\"childFadeTicks\":";
        jsonValue(out, v->childFadeTicks);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdTargetModelPayload>(&content))
    {
        out << "{\"kind\":\"targetModel\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"modelFlags\":";
        jsonValue(out, v->modelFlags);
        out << ",\"emissionStartTick\":";
        jsonValue(out, v->emissionStartTick);
        out << ",\"emissionEndTick\":";
        jsonValue(out, v->emissionEndTick);
        out << ",\"childFadeOutStart\":";
        jsonValue(out, v->childFadeOutStart);
        out << ",\"childFadeInTicks\":";
        jsonValue(out, v->childFadeInTicks);
        out << ",\"childFadeOutTicks\":";
        jsonValue(out, v->childFadeOutTicks);
        out << ",\"anchorNodeRaw\":";
        jsonValue(out, v->anchorNodeRaw);
        out << ",\"anchorOffset\":";
        jsonValue(out, v->anchorOffset);
        out << ",\"preserved2c\":";
        jsonValue(out, v->preserved2c);
        out << ",\"targetDirectionSpeed\":";
        jsonValue(out, v->targetDirectionSpeed);
        out << ",\"childEulerDeltaDegrees\":";
        jsonValue(out, v->childEulerDeltaDegrees);
        out << ",\"childScaleDelta\":";
        jsonValue(out, v->childScaleDelta);
        out << ",\"childScaleStart\":";
        jsonValue(out, v->childScaleStart);
        out << ",\"childScaleTicks\":";
        jsonValue(out, v->childScaleTicks);
        out << ",\"childInitialScale\":";
        jsonValue(out, v->childInitialScale);
        out << ",\"firstChildTextureA\":";
        jsonValue(out, v->firstChildTextureA);
        out << ",\"firstChildTextureB\":";
        jsonValue(out, v->firstChildTextureB);
        out << ",\"childMotionDelta\":";
        jsonValue(out, v->childMotionDelta);
        out << ",\"childEulerStart\":";
        jsonValue(out, v->childEulerStart);
        out << ",\"childEulerEnd\":";
        jsonValue(out, v->childEulerEnd);
        out << ",\"childPositionStart\":";
        jsonValue(out, v->childPositionStart);
        out << ",\"childPositionEnd\":";
        jsonValue(out, v->childPositionEnd);
        out << ",\"emissionPeriod\":";
        jsonValue(out, v->emissionPeriod);
        out << ",\"childEmissionPeriod\":";
        jsonValue(out, v->childEmissionPeriod);
        out << ",\"childFadeTicks\":";
        jsonValue(out, v->childFadeTicks);
        out << ",\"preserved7a\":";
        jsonValue(out, v->preserved7a);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdTargetSprPayload>(&content))
    {
        out << "{\"kind\":\"targetSpr\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"spriteFlags\":";
        jsonValue(out, v->spriteFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"emissionEnd\":";
        jsonValue(out, v->emissionEnd);
        out << ",\"childFadeOutDelay\":";
        jsonValue(out, v->childFadeOutDelay);
        out << ",\"fadeInTicks\":";
        jsonValue(out, v->fadeInTicks);
        out << ",\"fadeOutTicks\":";
        jsonValue(out, v->fadeOutTicks);
        out << ",\"anchorNode\":";
        jsonValue(out, v->anchorNode);
        out << ",\"emitterPosition\":";
        jsonValue(out, v->emitterPosition);
        out << ",\"targetSpeed\":";
        jsonValue(out, v->targetSpeed);
        out << ",\"sizeDelta\":";
        jsonValue(out, v->sizeDelta);
        out << ",\"sizeStart\":";
        jsonValue(out, v->sizeStart);
        out << ",\"preserved36\":";
        jsonValue(out, v->preserved36);
        out << ",\"maximumSize\":";
        jsonValue(out, v->maximumSize);
        out << ",\"initialSize\":";
        jsonValue(out, v->initialSize);
        out << ",\"movementStart\":";
        jsonValue(out, v->movementStart);
        out << ",\"movementEnd\":";
        jsonValue(out, v->movementEnd);
        out << ",\"emissionPeriod\":";
        jsonValue(out, v->emissionPeriod);
        out << ",\"textureDurationPairs\":";
        jsonValue(out, v->textureDurationPairs);
        out << ",\"repeatFirst\":";
        jsonValue(out, v->repeatFirst);
        out << ",\"repeatLast\":";
        jsonValue(out, v->repeatLast);
        out << ",\"preserved14a\":";
        jsonValue(out, v->preserved14a);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdCharaColorPayload>(&content))
    {
        out << "{\"kind\":\"charaColor\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"preserved08\":";
        jsonValue(out, v->preserved08);
        out << ",\"colorBytes\":";
        jsonValue(out, v->colorBytes);
        out << ",\"initialColorScalar\":";
        jsonValue(out, v->initialColorScalar);
        out << ",\"maximumColorScalar\":";
        jsonValue(out, v->maximumColorScalar);
        out << ",\"firstScalarDelta\":";
        jsonValue(out, v->firstScalarDelta);
        out << ",\"secondScalarDelta\":";
        jsonValue(out, v->secondScalarDelta);
        out << ",\"firstStartTick\":";
        jsonValue(out, v->firstStartTick);
        out << ",\"firstEndTick\":";
        jsonValue(out, v->firstEndTick);
        out << ",\"secondStartTick\":";
        jsonValue(out, v->secondStartTick);
        out << ",\"secondEndTick\":";
        jsonValue(out, v->secondEndTick);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPolywallPayload>(&content))
    {
        out << "{\"kind\":\"polywall\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"wallFlags\":";
        jsonValue(out, v->wallFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"fadeOutStart\":";
        jsonValue(out, v->fadeOutStart);
        out << ",\"fadeInStart\":";
        jsonValue(out, v->fadeInStart);
        out << ",\"fadeInTicks\":";
        jsonValue(out, v->fadeInTicks);
        out << ",\"fadeOutTicks\":";
        jsonValue(out, v->fadeOutTicks);
        out << ",\"preserved1e\":";
        jsonValue(out, v->preserved1e);
        out << ",\"initialScale\":";
        jsonValue(out, v->initialScale);
        out << ",\"scaleDelta\":";
        jsonValue(out, v->scaleDelta);
        out << ",\"scaleStart\":";
        jsonValue(out, v->scaleStart);
        out << ",\"scaleTicks\":";
        jsonValue(out, v->scaleTicks);
        out << ",\"quadVertices\":";
        jsonValue(out, v->quadVertices);
        out << ",\"vertexColors\":";
        jsonValue(out, v->vertexColors);
        out << ",\"textureDeltaU\":";
        jsonValue(out, v->textureDeltaU);
        out << ",\"textureDeltaV\":";
        jsonValue(out, v->textureDeltaV);
        out << ",\"rendererBits\":";
        jsonValue(out, v->rendererBits);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdTexchangePayload>(&content))
    {
        out << "{\"kind\":\"texchange\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"commonFlags\":";
        jsonValue(out, v->commonFlags);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << '}';
        return true;
    }
    return false;
}
} // namespace spice::stdfile::detail
