#include "StdStructuredCodecSupport.h"

namespace spice::stdfile::detail
{
std::optional<StdEntryPayloadContent> parseStructured2(std::uint32_t key, const spice::root::EndianReader &r,
                                                       std::size_t offset, std::optional<StdReleaseProfile> profile)
{
    switch (key)
    {
    case 0x30019U: {
        StdPutCopyModelPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.copyFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionStartTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionEndTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeTicks, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.colorBytes, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleMultipliers, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.nodeEnableBits, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved4c, r, offset + 0x4cU, profile, ProfileFieldPolicy::Common);
        readValue(v.emissionPeriod, r, offset + 0x4eU, profile, ProfileFieldPolicy::Common);
        readValue(v.renderEffectOperand, r, offset + 0x50U, profile, ProfileFieldPolicy::Common);
        readValue(v.holdTicks, r, offset + 0x54U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved56, r, offset + 0x56U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3001aU: {
        StdSmokePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.smokeFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.endTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeTicks, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.position, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNode, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.taskCount, r, offset + 0x2aU, profile, ProfileFieldPolicy::Common);
        readValue(v.staggerTicks, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.circlePointCount, r, offset + 0x2eU, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalSpeed, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.angularDelta, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalAcceleration, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialSize, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.sizeDelta, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
        readValue(v.circleRadius, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.radiusDelta, r, offset + 0x48U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x4cU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureDurationPairs, r, offset + 0x58U, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatFirst, r, offset + 0x158U, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatLast, r, offset + 0x15aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3001bU: {
        StdTexscreenPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.optionalResourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.screenFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutStart, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInStart, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureDurationPairs, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatFirst, r, offset + 0x11eU, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatLast, r, offset + 0x120U, profile, ProfileFieldPolicy::Common);
        readValue(v.colorBytesBGR, r, offset + 0x122U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved125, r, offset + 0x125U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3001cU: {
        StdThunderPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.thunderFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutStart, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInStart, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureDurationPairs, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatFirst, r, offset + 0x11eU, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatLast, r, offset + 0x120U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNode, r, offset + 0x122U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved124, r, offset + 0x124U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstEndpoint, r, offset + 0x128U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondEndpoint, r, offset + 0x134U, profile, ProfileFieldPolicy::Common);
        readValue(v.curveAmplitude, r, offset + 0x140U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved144, r, offset + 0x144U, profile, ProfileFieldPolicy::Common);
        readValue(v.segmentPointCount, r, offset + 0x146U, profile, ProfileFieldPolicy::Common);
        readValue(v.segmentPhaseDegrees, r, offset + 0x148U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved14a, r, offset + 0x14aU, profile, ProfileFieldPolicy::Common);
        readValue(v.waveAmplitude, r, offset + 0x14cU, profile, ProfileFieldPolicy::Common);
        readValue(v.segmentFlags, r, offset + 0x150U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved154, r, offset + 0x154U, profile, ProfileFieldPolicy::Common);
        readValue(v.drawScalarA, r, offset + 0x158U, profile, ProfileFieldPolicy::Common);
        readValue(v.drawScalarB, r, offset + 0x15cU, profile, ProfileFieldPolicy::Common);
        readValue(v.endpointDelta, r, offset + 0x160U, profile, ProfileFieldPolicy::Common);
        readValue(v.movementStart, r, offset + 0x16cU, profile, ProfileFieldPolicy::Common);
        readValue(v.movementEnd, r, offset + 0x16eU, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseDeltaDegrees, r, offset + 0x170U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved172, r, offset + 0x172U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3001eU: {
        StdStageLightPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.returnStart, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstRampTicks, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.returnRampTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.runtimeLightSlot, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1e, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.lightVectorA, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.lightVectorB, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.waveStart, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.waveEnd, r, offset + 0x3aU, profile, ProfileFieldPolicy::Common);
        readValue(v.waveAmplitude, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.waveFrequencyDegrees, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialWavePhaseDegrees, r, offset + 0x42U, profile, ProfileFieldPolicy::Common);
        readValue(v.rowPulsePeriod, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved46, r, offset + 0x46U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3001fU: {
        StdMotionCameraPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.cameraFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.completionTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorMode, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.motionPairCount, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30020U: {
        StdCharaFadePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstRampStart, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstRampTicks, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondRampStart, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondRampTicks, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetSelectionMode, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.selectionArgumentA, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.selectionArgumentB, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeFlags, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30021U: {
        StdRanbuHaichiPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.applyTick, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.restoreTick, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.ownerPosition, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.ownerYawDegrees, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetPosition, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetYawDegrees, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30022U: {
        StdStageColorPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstRampStart, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstRampTicks, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondRampStart, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondRampTicks, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetScalar, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30023U: {
        StdAllhitPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved12, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.hitControlBits, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.radiusDeltaPerTick, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30025U: {
        StdDraqmaHandPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.cleanupFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Cleanup);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.renderFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNode, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved18, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialPosition, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.positionStep, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerStepDegrees, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerStart, r, offset + 0x4cU, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerEnd, r, offset + 0x4eU, profile, ProfileFieldPolicy::Common);
        readValue(v.returnThresholdTick, r, offset + 0x50U, profile, ProfileFieldPolicy::Common);
        readValue(v.ownerFlagMode, r, offset + 0x52U, profile, ProfileFieldPolicy::Common);
        readValue(v.childEmissionPeriod, r, offset + 0x54U, profile, ProfileFieldPolicy::Common);
        readValue(v.childFadeTicks, r, offset + 0x56U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30026U: {
        StdCharaBreakPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.breakFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeStartTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeEndTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved18, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.cleanupTick, r, offset + 0x2aU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved2c, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30028U: {
        StdCharashadowPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNodes, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.positions, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.shadowMode, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved42, r, offset + 0x42U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialScalar, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleOrLengthFactors, r, offset + 0x48U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30029U: {
        StdRangehitPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.hitFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstTriggerTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.hitTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.effectArgumentA, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.effectArgumentB, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1c, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.gridWidthRaw, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.gridDepthRaw, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved24, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3002bU: {
        StdPauseRangePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetActionId, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.randomDelayDivisor, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.baseTriggerTick, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.gridWidthRaw, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.gridDepthRaw, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1e, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.selectionGridOrigin, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    default:
        return std::nullopt;
    }
}
std::optional<std::vector<std::uint8_t>> encodeStructured2(const StdEntryPayloadContent &content,
                                                           spice::root::Endian endian)
{
    if (const auto *v = std::get_if<StdPutCopyModelPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x58U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->copyFlags);
        writeValue(w, v->emissionStartTick);
        writeValue(w, v->emissionEndTick);
        writeValue(w, v->fadeTicks);
        writeValue(w, v->preserved1a);
        writeValue(w, v->colorBytes);
        writeValue(w, v->scaleMultipliers);
        writeValue(w, v->nodeEnableBits);
        writeValue(w, v->preserved4c);
        writeValue(w, v->emissionPeriod);
        writeValue(w, v->renderEffectOperand);
        writeValue(w, v->holdTicks);
        writeValue(w, v->preserved56);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdSmokePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x15cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->smokeFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->endTick);
        writeValue(w, v->fadeTicks);
        writeValue(w, v->preserved1a);
        writeValue(w, v->position);
        writeValue(w, v->anchorNode);
        writeValue(w, v->taskCount);
        writeValue(w, v->staggerTicks);
        writeValue(w, v->circlePointCount);
        writeValue(w, v->verticalSpeed);
        writeValue(w, v->angularDelta);
        writeValue(w, v->verticalAcceleration);
        writeValue(w, v->initialSize);
        writeValue(w, v->sizeDelta);
        writeValue(w, v->circleRadius);
        writeValue(w, v->radiusDelta);
        writeValue(w, v->eulerDegrees);
        writeValue(w, v->textureDurationPairs);
        writeValue(w, v->repeatFirst);
        writeValue(w, v->repeatLast);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdTexscreenPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x128U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->optionalResourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->screenFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->fadeOutStart);
        writeValue(w, v->fadeInStart);
        writeValue(w, v->fadeInTicks);
        writeValue(w, v->fadeOutTicks);
        writeValue(w, v->textureDurationPairs);
        writeValue(w, v->repeatFirst);
        writeValue(w, v->repeatLast);
        writeValue(w, v->colorBytesBGR);
        writeValue(w, v->preserved125);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdThunderPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x174U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->thunderFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->fadeOutStart);
        writeValue(w, v->fadeInStart);
        writeValue(w, v->fadeInTicks);
        writeValue(w, v->fadeOutTicks);
        writeValue(w, v->textureDurationPairs);
        writeValue(w, v->repeatFirst);
        writeValue(w, v->repeatLast);
        writeValue(w, v->anchorNode);
        writeValue(w, v->preserved124);
        writeValue(w, v->firstEndpoint);
        writeValue(w, v->secondEndpoint);
        writeValue(w, v->curveAmplitude);
        writeValue(w, v->preserved144);
        writeValue(w, v->segmentPointCount);
        writeValue(w, v->segmentPhaseDegrees);
        writeValue(w, v->preserved14a);
        writeValue(w, v->waveAmplitude);
        writeValue(w, v->segmentFlags);
        writeValue(w, v->preserved154);
        writeValue(w, v->drawScalarA);
        writeValue(w, v->drawScalarB);
        writeValue(w, v->endpointDelta);
        writeValue(w, v->movementStart);
        writeValue(w, v->movementEnd);
        writeValue(w, v->phaseDeltaDegrees);
        writeValue(w, v->preserved172);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdStageLightPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x70U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->activationTick);
        writeValue(w, v->returnStart);
        writeValue(w, v->firstRampTicks);
        writeValue(w, v->returnRampTicks);
        writeValue(w, v->runtimeLightSlot);
        writeValue(w, v->preserved1e);
        writeValue(w, v->lightVectorA);
        writeValue(w, v->lightVectorB);
        writeValue(w, v->waveStart);
        writeValue(w, v->waveEnd);
        writeValue(w, v->waveAmplitude);
        writeValue(w, v->waveFrequencyDegrees);
        writeValue(w, v->initialWavePhaseDegrees);
        writeValue(w, v->rowPulsePeriod);
        writeValue(w, v->preserved46);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdMotionCameraPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x1cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->cameraFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->completionTick);
        writeValue(w, v->anchorMode);
        writeValue(w, v->motionPairCount);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdCharaFadePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x20U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->firstRampStart);
        writeValue(w, v->firstRampTicks);
        writeValue(w, v->secondRampStart);
        writeValue(w, v->secondRampTicks);
        writeValue(w, v->targetSelectionMode);
        writeValue(w, v->selectionArgumentA);
        writeValue(w, v->selectionArgumentB);
        writeValue(w, v->fadeFlags);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdRanbuHaichiPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x34U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->applyTick);
        writeValue(w, v->restoreTick);
        writeValue(w, v->ownerPosition);
        writeValue(w, v->ownerYawDegrees);
        writeValue(w, v->targetPosition);
        writeValue(w, v->targetYawDegrees);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdStageColorPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x1cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->firstRampStart);
        writeValue(w, v->firstRampTicks);
        writeValue(w, v->secondRampStart);
        writeValue(w, v->secondRampTicks);
        writeValue(w, v->targetScalar);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdAllhitPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x1cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->activationTick);
        writeValue(w, v->preserved12);
        writeValue(w, v->hitControlBits);
        writeValue(w, v->radiusDeltaPerTick);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdDraqmaHandPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x58U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->cleanupFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->renderFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->anchorNode);
        writeValue(w, v->preserved18);
        writeValue(w, v->initialPosition);
        writeValue(w, v->eulerDegrees);
        writeValue(w, v->positionStep);
        writeValue(w, v->eulerStepDegrees);
        writeValue(w, v->eulerStart);
        writeValue(w, v->eulerEnd);
        writeValue(w, v->returnThresholdTick);
        writeValue(w, v->ownerFlagMode);
        writeValue(w, v->childEmissionPeriod);
        writeValue(w, v->childFadeTicks);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdCharaBreakPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x34U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->breakFlags);
        writeValue(w, v->fadeStartTick);
        writeValue(w, v->fadeEndTick);
        writeValue(w, v->preserved18);
        writeValue(w, v->cleanupTick);
        writeValue(w, v->preserved2c);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdCharashadowPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x54U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->anchorFlags);
        writeValue(w, v->anchorNodes);
        writeValue(w, v->preserved1a);
        writeValue(w, v->positions);
        writeValue(w, v->shadowMode);
        writeValue(w, v->preserved42);
        writeValue(w, v->initialScalar);
        writeValue(w, v->scaleOrLengthFactors);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdRangehitPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x28U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->hitFlags);
        writeValue(w, v->firstTriggerTick);
        writeValue(w, v->hitTick);
        writeValue(w, v->effectArgumentA);
        writeValue(w, v->effectArgumentB);
        writeValue(w, v->preserved1c);
        writeValue(w, v->gridWidthRaw);
        writeValue(w, v->gridDepthRaw);
        writeValue(w, v->preserved24);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPauseRangePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x2cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->targetActionId);
        writeValue(w, v->randomDelayDivisor);
        writeValue(w, v->baseTriggerTick);
        writeValue(w, v->gridWidthRaw);
        writeValue(w, v->gridDepthRaw);
        writeValue(w, v->preserved1e);
        writeValue(w, v->selectionGridOrigin);
        return w.take_data();
    }
    return std::nullopt;
}
std::optional<StructuredPayloadInfo> infoStructured2(const StdEntryPayloadContent &content,
                                                     std::optional<StdReleaseProfile> profile)
{
    if (const auto *v = std::get_if<StdPutCopyModelPayload>(&content))
    {
        return StructuredPayloadInfo{0x30019U, 0x58U, true, false, true};
    }
    if (const auto *v = std::get_if<StdSmokePayload>(&content))
    {
        return StructuredPayloadInfo{0x3001aU, 0x15cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdTexscreenPayload>(&content))
    {
        return StructuredPayloadInfo{0x3001bU, 0x128U, true, false, true};
    }
    if (const auto *v = std::get_if<StdThunderPayload>(&content))
    {
        return StructuredPayloadInfo{0x3001cU, 0x174U, true, false, true};
    }
    if (const auto *v = std::get_if<StdStageLightPayload>(&content))
    {
        return StructuredPayloadInfo{0x3001eU, 0x70U, true, false, true};
    }
    if (const auto *v = std::get_if<StdMotionCameraPayload>(&content))
    {
        return StructuredPayloadInfo{0x3001fU, 0x1cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdCharaFadePayload>(&content))
    {
        return StructuredPayloadInfo{0x30020U, 0x20U, true, false, true};
    }
    if (const auto *v = std::get_if<StdRanbuHaichiPayload>(&content))
    {
        return StructuredPayloadInfo{0x30021U, 0x34U, true, false, true};
    }
    if (const auto *v = std::get_if<StdStageColorPayload>(&content))
    {
        return StructuredPayloadInfo{0x30022U, 0x1cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdAllhitPayload>(&content))
    {
        return StructuredPayloadInfo{0x30023U, 0x1cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdDraqmaHandPayload>(&content))
    {
        return StructuredPayloadInfo{0x30025U, 0x58U, true, true,
                                     validProfileField(v->cleanupFlags, profile, ProfileFieldPolicy::Cleanup)};
    }
    if (const auto *v = std::get_if<StdCharaBreakPayload>(&content))
    {
        return StructuredPayloadInfo{0x30026U, 0x34U, true, false, true};
    }
    if (const auto *v = std::get_if<StdCharashadowPayload>(&content))
    {
        return StructuredPayloadInfo{0x30028U, 0x54U, true, false, true};
    }
    if (const auto *v = std::get_if<StdRangehitPayload>(&content))
    {
        return StructuredPayloadInfo{0x30029U, 0x28U, true, false, true};
    }
    if (const auto *v = std::get_if<StdPauseRangePayload>(&content))
    {
        return StructuredPayloadInfo{0x3002bU, 0x2cU, true, false, true};
    }
    return std::nullopt;
}
bool jsonStructured2(std::ostream &out, const StdEntryPayloadContent &content)
{
    if (const auto *v = std::get_if<StdPutCopyModelPayload>(&content))
    {
        out << "{\"kind\":\"putCopyModel\"";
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
        out << ",\"copyFlags\":";
        jsonValue(out, v->copyFlags);
        out << ",\"emissionStartTick\":";
        jsonValue(out, v->emissionStartTick);
        out << ",\"emissionEndTick\":";
        jsonValue(out, v->emissionEndTick);
        out << ",\"fadeTicks\":";
        jsonValue(out, v->fadeTicks);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"colorBytes\":";
        jsonValue(out, v->colorBytes);
        out << ",\"scaleMultipliers\":";
        jsonValue(out, v->scaleMultipliers);
        out << ",\"nodeEnableBits\":";
        jsonValue(out, v->nodeEnableBits);
        out << ",\"preserved4c\":";
        jsonValue(out, v->preserved4c);
        out << ",\"emissionPeriod\":";
        jsonValue(out, v->emissionPeriod);
        out << ",\"renderEffectOperand\":";
        jsonValue(out, v->renderEffectOperand);
        out << ",\"holdTicks\":";
        jsonValue(out, v->holdTicks);
        out << ",\"preserved56\":";
        jsonValue(out, v->preserved56);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdSmokePayload>(&content))
    {
        out << "{\"kind\":\"smoke\"";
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
        out << ",\"endTick\":";
        jsonValue(out, v->endTick);
        out << ",\"fadeTicks\":";
        jsonValue(out, v->fadeTicks);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"position\":";
        jsonValue(out, v->position);
        out << ",\"anchorNode\":";
        jsonValue(out, v->anchorNode);
        out << ",\"taskCount\":";
        jsonValue(out, v->taskCount);
        out << ",\"staggerTicks\":";
        jsonValue(out, v->staggerTicks);
        out << ",\"circlePointCount\":";
        jsonValue(out, v->circlePointCount);
        out << ",\"verticalSpeed\":";
        jsonValue(out, v->verticalSpeed);
        out << ",\"angularDelta\":";
        jsonValue(out, v->angularDelta);
        out << ",\"verticalAcceleration\":";
        jsonValue(out, v->verticalAcceleration);
        out << ",\"initialSize\":";
        jsonValue(out, v->initialSize);
        out << ",\"sizeDelta\":";
        jsonValue(out, v->sizeDelta);
        out << ",\"circleRadius\":";
        jsonValue(out, v->circleRadius);
        out << ",\"radiusDelta\":";
        jsonValue(out, v->radiusDelta);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << ",\"textureDurationPairs\":";
        jsonValue(out, v->textureDurationPairs);
        out << ",\"repeatFirst\":";
        jsonValue(out, v->repeatFirst);
        out << ",\"repeatLast\":";
        jsonValue(out, v->repeatLast);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdTexscreenPayload>(&content))
    {
        out << "{\"kind\":\"texscreen\"";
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
        out << ",\"screenFlags\":";
        jsonValue(out, v->screenFlags);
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
        out << ",\"textureDurationPairs\":";
        jsonValue(out, v->textureDurationPairs);
        out << ",\"repeatFirst\":";
        jsonValue(out, v->repeatFirst);
        out << ",\"repeatLast\":";
        jsonValue(out, v->repeatLast);
        out << ",\"colorBytesBGR\":";
        jsonValue(out, v->colorBytesBGR);
        out << ",\"preserved125\":";
        jsonValue(out, v->preserved125);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdThunderPayload>(&content))
    {
        out << "{\"kind\":\"thunder\"";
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
        out << ",\"thunderFlags\":";
        jsonValue(out, v->thunderFlags);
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
        out << ",\"textureDurationPairs\":";
        jsonValue(out, v->textureDurationPairs);
        out << ",\"repeatFirst\":";
        jsonValue(out, v->repeatFirst);
        out << ",\"repeatLast\":";
        jsonValue(out, v->repeatLast);
        out << ",\"anchorNode\":";
        jsonValue(out, v->anchorNode);
        out << ",\"preserved124\":";
        jsonValue(out, v->preserved124);
        out << ",\"firstEndpoint\":";
        jsonValue(out, v->firstEndpoint);
        out << ",\"secondEndpoint\":";
        jsonValue(out, v->secondEndpoint);
        out << ",\"curveAmplitude\":";
        jsonValue(out, v->curveAmplitude);
        out << ",\"preserved144\":";
        jsonValue(out, v->preserved144);
        out << ",\"segmentPointCount\":";
        jsonValue(out, v->segmentPointCount);
        out << ",\"segmentPhaseDegrees\":";
        jsonValue(out, v->segmentPhaseDegrees);
        out << ",\"preserved14a\":";
        jsonValue(out, v->preserved14a);
        out << ",\"waveAmplitude\":";
        jsonValue(out, v->waveAmplitude);
        out << ",\"segmentFlags\":";
        jsonValue(out, v->segmentFlags);
        out << ",\"preserved154\":";
        jsonValue(out, v->preserved154);
        out << ",\"drawScalarA\":";
        jsonValue(out, v->drawScalarA);
        out << ",\"drawScalarB\":";
        jsonValue(out, v->drawScalarB);
        out << ",\"endpointDelta\":";
        jsonValue(out, v->endpointDelta);
        out << ",\"movementStart\":";
        jsonValue(out, v->movementStart);
        out << ",\"movementEnd\":";
        jsonValue(out, v->movementEnd);
        out << ",\"phaseDeltaDegrees\":";
        jsonValue(out, v->phaseDeltaDegrees);
        out << ",\"preserved172\":";
        jsonValue(out, v->preserved172);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdStageLightPayload>(&content))
    {
        out << "{\"kind\":\"stageLight\"";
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
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"returnStart\":";
        jsonValue(out, v->returnStart);
        out << ",\"firstRampTicks\":";
        jsonValue(out, v->firstRampTicks);
        out << ",\"returnRampTicks\":";
        jsonValue(out, v->returnRampTicks);
        out << ",\"runtimeLightSlot\":";
        jsonValue(out, v->runtimeLightSlot);
        out << ",\"preserved1e\":";
        jsonValue(out, v->preserved1e);
        out << ",\"lightVectorA\":";
        jsonValue(out, v->lightVectorA);
        out << ",\"lightVectorB\":";
        jsonValue(out, v->lightVectorB);
        out << ",\"waveStart\":";
        jsonValue(out, v->waveStart);
        out << ",\"waveEnd\":";
        jsonValue(out, v->waveEnd);
        out << ",\"waveAmplitude\":";
        jsonValue(out, v->waveAmplitude);
        out << ",\"waveFrequencyDegrees\":";
        jsonValue(out, v->waveFrequencyDegrees);
        out << ",\"initialWavePhaseDegrees\":";
        jsonValue(out, v->initialWavePhaseDegrees);
        out << ",\"rowPulsePeriod\":";
        jsonValue(out, v->rowPulsePeriod);
        out << ",\"preserved46\":";
        jsonValue(out, v->preserved46);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdMotionCameraPayload>(&content))
    {
        out << "{\"kind\":\"motionCamera\"";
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
        out << ",\"cameraFlags\":";
        jsonValue(out, v->cameraFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"completionTick\":";
        jsonValue(out, v->completionTick);
        out << ",\"anchorMode\":";
        jsonValue(out, v->anchorMode);
        out << ",\"motionPairCount\":";
        jsonValue(out, v->motionPairCount);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdCharaFadePayload>(&content))
    {
        out << "{\"kind\":\"charaFade\"";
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
        out << ",\"firstRampStart\":";
        jsonValue(out, v->firstRampStart);
        out << ",\"firstRampTicks\":";
        jsonValue(out, v->firstRampTicks);
        out << ",\"secondRampStart\":";
        jsonValue(out, v->secondRampStart);
        out << ",\"secondRampTicks\":";
        jsonValue(out, v->secondRampTicks);
        out << ",\"targetSelectionMode\":";
        jsonValue(out, v->targetSelectionMode);
        out << ",\"selectionArgumentA\":";
        jsonValue(out, v->selectionArgumentA);
        out << ",\"selectionArgumentB\":";
        jsonValue(out, v->selectionArgumentB);
        out << ",\"fadeFlags\":";
        jsonValue(out, v->fadeFlags);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdRanbuHaichiPayload>(&content))
    {
        out << "{\"kind\":\"ranbuHaichi\"";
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
        out << ",\"applyTick\":";
        jsonValue(out, v->applyTick);
        out << ",\"restoreTick\":";
        jsonValue(out, v->restoreTick);
        out << ",\"ownerPosition\":";
        jsonValue(out, v->ownerPosition);
        out << ",\"ownerYawDegrees\":";
        jsonValue(out, v->ownerYawDegrees);
        out << ",\"targetPosition\":";
        jsonValue(out, v->targetPosition);
        out << ",\"targetYawDegrees\":";
        jsonValue(out, v->targetYawDegrees);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdStageColorPayload>(&content))
    {
        out << "{\"kind\":\"stageColor\"";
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
        out << ",\"firstRampStart\":";
        jsonValue(out, v->firstRampStart);
        out << ",\"firstRampTicks\":";
        jsonValue(out, v->firstRampTicks);
        out << ",\"secondRampStart\":";
        jsonValue(out, v->secondRampStart);
        out << ",\"secondRampTicks\":";
        jsonValue(out, v->secondRampTicks);
        out << ",\"targetScalar\":";
        jsonValue(out, v->targetScalar);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdAllhitPayload>(&content))
    {
        out << "{\"kind\":\"allhit\"";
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
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"preserved12\":";
        jsonValue(out, v->preserved12);
        out << ",\"hitControlBits\":";
        jsonValue(out, v->hitControlBits);
        out << ",\"radiusDeltaPerTick\":";
        jsonValue(out, v->radiusDeltaPerTick);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdDraqmaHandPayload>(&content))
    {
        out << "{\"kind\":\"draqmaHand\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"cleanupFlags\":";
        jsonValue(out, v->cleanupFlags);
        out << ",\"preserved08\":";
        jsonValue(out, v->preserved08);
        out << ",\"renderFlags\":";
        jsonValue(out, v->renderFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"anchorNode\":";
        jsonValue(out, v->anchorNode);
        out << ",\"preserved18\":";
        jsonValue(out, v->preserved18);
        out << ",\"initialPosition\":";
        jsonValue(out, v->initialPosition);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << ",\"positionStep\":";
        jsonValue(out, v->positionStep);
        out << ",\"eulerStepDegrees\":";
        jsonValue(out, v->eulerStepDegrees);
        out << ",\"eulerStart\":";
        jsonValue(out, v->eulerStart);
        out << ",\"eulerEnd\":";
        jsonValue(out, v->eulerEnd);
        out << ",\"returnThresholdTick\":";
        jsonValue(out, v->returnThresholdTick);
        out << ",\"ownerFlagMode\":";
        jsonValue(out, v->ownerFlagMode);
        out << ",\"childEmissionPeriod\":";
        jsonValue(out, v->childEmissionPeriod);
        out << ",\"childFadeTicks\":";
        jsonValue(out, v->childFadeTicks);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdCharaBreakPayload>(&content))
    {
        out << "{\"kind\":\"charaBreak\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"breakFlags\":";
        jsonValue(out, v->breakFlags);
        out << ",\"fadeStartTick\":";
        jsonValue(out, v->fadeStartTick);
        out << ",\"fadeEndTick\":";
        jsonValue(out, v->fadeEndTick);
        out << ",\"preserved18\":";
        jsonValue(out, v->preserved18);
        out << ",\"cleanupTick\":";
        jsonValue(out, v->cleanupTick);
        out << ",\"preserved2c\":";
        jsonValue(out, v->preserved2c);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdCharashadowPayload>(&content))
    {
        out << "{\"kind\":\"charashadow\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"resourceKey\":";
        jsonValue(out, v->resourceKey);
        out << ",\"preserved0c\":";
        jsonValue(out, v->preserved0c);
        out << ",\"anchorFlags\":";
        jsonValue(out, v->anchorFlags);
        out << ",\"anchorNodes\":";
        jsonValue(out, v->anchorNodes);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"positions\":";
        jsonValue(out, v->positions);
        out << ",\"shadowMode\":";
        jsonValue(out, v->shadowMode);
        out << ",\"preserved42\":";
        jsonValue(out, v->preserved42);
        out << ",\"initialScalar\":";
        jsonValue(out, v->initialScalar);
        out << ",\"scaleOrLengthFactors\":";
        jsonValue(out, v->scaleOrLengthFactors);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdRangehitPayload>(&content))
    {
        out << "{\"kind\":\"rangehit\"";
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
        out << ",\"hitFlags\":";
        jsonValue(out, v->hitFlags);
        out << ",\"firstTriggerTick\":";
        jsonValue(out, v->firstTriggerTick);
        out << ",\"hitTick\":";
        jsonValue(out, v->hitTick);
        out << ",\"effectArgumentA\":";
        jsonValue(out, v->effectArgumentA);
        out << ",\"effectArgumentB\":";
        jsonValue(out, v->effectArgumentB);
        out << ",\"preserved1c\":";
        jsonValue(out, v->preserved1c);
        out << ",\"gridWidthRaw\":";
        jsonValue(out, v->gridWidthRaw);
        out << ",\"gridDepthRaw\":";
        jsonValue(out, v->gridDepthRaw);
        out << ",\"preserved24\":";
        jsonValue(out, v->preserved24);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPauseRangePayload>(&content))
    {
        out << "{\"kind\":\"pauseRange\"";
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
        out << ",\"targetActionId\":";
        jsonValue(out, v->targetActionId);
        out << ",\"randomDelayDivisor\":";
        jsonValue(out, v->randomDelayDivisor);
        out << ",\"baseTriggerTick\":";
        jsonValue(out, v->baseTriggerTick);
        out << ",\"gridWidthRaw\":";
        jsonValue(out, v->gridWidthRaw);
        out << ",\"gridDepthRaw\":";
        jsonValue(out, v->gridDepthRaw);
        out << ",\"preserved1e\":";
        jsonValue(out, v->preserved1e);
        out << ",\"selectionGridOrigin\":";
        jsonValue(out, v->selectionGridOrigin);
        out << '}';
        return true;
    }
    return false;
}
} // namespace spice::stdfile::detail
