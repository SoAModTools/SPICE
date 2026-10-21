#include "StdStructuredCodecSupport.h"

namespace spice::stdfile::detail
{
std::optional<StdEntryPayloadContent> parseStructured4(std::uint32_t key, const spice::root::EndianReader &r,
                                                       std::size_t offset, std::optional<StdReleaseProfile> profile)
{
    switch (key)
    {
    case 0x30040U: {
        StdMotionPause2Payload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.pauseStartTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.pauseEndTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30042U: {
        StdScreenBullerPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.optionalResourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.screenFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved14, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.captureTick, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.alphaRampStart, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1c, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.captureReleaseTick, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.screenScaleDeltaX, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.screenScaleDeltaY, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.alphaDelta, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialAlpha, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30043U: {
        StdTexcopymodelPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.copyFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved16, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetScalarByte, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1d, r, offset + 0x1dU, profile, ProfileFieldPolicy::Common);
        readValue(v.nodeEnableBits, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved4c, r, offset + 0x4cU, profile, ProfileFieldPolicy::Common);
        readValue(v.rampTicks, r, offset + 0x4eU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved50, r, offset + 0x50U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30044U: {
        StdEnvtexfadePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved16, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.rampTicks, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.targetAlpha, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1d, r, offset + 0x1dU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30045U: {
        StdMotionBindPlusPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.motionFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved14, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.combatantSlotRaw, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.boundPosition, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.motionFrameDelta, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.bindStartTick, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.bindEndTick, r, offset + 0x3aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30047U: {
        StdCharaUvPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.modelNodeOrdinal, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.textureStripSelectorA, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureStripSelectorB, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1e, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30048U: {
        StdPutmodelSpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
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
        readValue(v.positionStart, r, offset + 0x18eU, profile, ProfileFieldPolicy::Common);
        readValue(v.positionEnd, r, offset + 0x190U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved192, r, offset + 0x192U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30049U: {
        StdCallCharaPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.modelVariant, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.characterModelId, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3004aU: {
        StdUpsmokeDxPayload v;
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
        readValue(v.fadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.copiesPerGroup, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.staggerTicks, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved22, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalAcceleration, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.velocity, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.sizeControls, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.quadOrientation, r, offset + 0x40U, profile, ProfileFieldPolicy::UnsignedByteOnDc);
        readValue(v.textureDurationPairs, r, offset + 0x42U, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatFirst, r, offset + 0x142U, profile, ProfileFieldPolicy::Common);
        readValue(v.repeatLast, r, offset + 0x144U, profile, ProfileFieldPolicy::Common);
        readValue(v.groupCount, r, offset + 0x146U, profile, ProfileFieldPolicy::Common);
        readValue(v.baseSpread, r, offset + 0x148U, profile, ProfileFieldPolicy::Common);
        readValue(v.baseHeight, r, offset + 0x14cU, profile, ProfileFieldPolicy::Common);
        readValue(v.randomSpread, r, offset + 0x150U, profile, ProfileFieldPolicy::Common);
        readValue(v.randomHeight, r, offset + 0x154U, profile, ProfileFieldPolicy::Common);
        readValue(v.radiusBoundA, r, offset + 0x158U, profile, ProfileFieldPolicy::Common);
        readValue(v.radiusBoundB, r, offset + 0x15cU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialAlpha, r, offset + 0x160U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved162, r, offset + 0x162U, profile, ProfileFieldPolicy::Common);
        readValue(v.position, r, offset + 0x164U, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalWaveAmplitude, r, offset + 0x170U, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalWaveFrequency, r, offset + 0x174U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x178U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNode, r, offset + 0x184U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved186, r, offset + 0x186U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3004bU: {
        StdGattaiHaichiPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetActionId, r, offset + 0x54U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved56, r, offset + 0x56U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey5c, r, offset + 0x5cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved5e, r, offset + 0x5eU, profile, ProfileFieldPolicy::Common);
        readValue(v.applyTick, r, offset + 0x64U, profile, ProfileFieldPolicy::Common);
        readValue(v.restoreTick, r, offset + 0x66U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3004cU: {
        StdPartsSwitchPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.disableTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.restoreTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.modelNodeOrdinal, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3004dU: {
        StdCrewWazaPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationDelay, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved16, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3004fU: {
        StdMagicHaichi2Payload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.placementFlags, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.applyTick, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.restoreTick, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.placementRadius, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialAngleDegrees, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved24, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30050U: {
        StdSetPauseExPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetActionIds, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKeys, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.triggerTicks, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30051U: {
        StdStageLight2Payload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.transitionTicks, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialRampTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.transitionRampTicks, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.runtimeLightSlot, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved26, r, offset + 0x26U, profile, ProfileFieldPolicy::Common);
        readValue(v.lightVectorsA, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.lightVectorsB, r, offset + 0x4cU, profile, ProfileFieldPolicy::Common);
        readValue(v.waveStartTicks, r, offset + 0x70U, profile, ProfileFieldPolicy::Common);
        readValue(v.waveEndTicks, r, offset + 0x76U, profile, ProfileFieldPolicy::Common);
        readValue(v.waveAmplitudes, r, offset + 0x7cU, profile, ProfileFieldPolicy::Common);
        readValue(v.waveFrequencyDegrees, r, offset + 0x88U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialWavePhaseDegrees, r, offset + 0x8eU, profile, ProfileFieldPolicy::Common);
        readValue(v.rowPulsePeriods, r, offset + 0x94U, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseCount, r, offset + 0x9aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    default:
        return std::nullopt;
    }
}
std::optional<std::vector<std::uint8_t>> encodeStructured4(const StdEntryPayloadContent &content,
                                                           spice::root::Endian endian)
{
    if (const auto *v = std::get_if<StdMotionPause2Payload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x18U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->pauseStartTick);
        writeValue(w, v->pauseEndTick);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdScreenBullerPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x3cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->optionalResourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->screenFlags);
        writeValue(w, v->preserved14);
        writeValue(w, v->captureTick);
        writeValue(w, v->alphaRampStart);
        writeValue(w, v->preserved1c);
        writeValue(w, v->captureReleaseTick);
        writeValue(w, v->screenScaleDeltaX);
        writeValue(w, v->screenScaleDeltaY);
        writeValue(w, v->alphaDelta);
        writeValue(w, v->initialAlpha);
        writeValue(w, v->eulerDegrees);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdTexcopymodelPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x58U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->copyFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->preserved16);
        writeValue(w, v->targetScalarByte);
        writeValue(w, v->preserved1d);
        writeValue(w, v->nodeEnableBits);
        writeValue(w, v->preserved4c);
        writeValue(w, v->rampTicks);
        writeValue(w, v->preserved50);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdEnvtexfadePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x20U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->activationTick);
        writeValue(w, v->preserved16);
        writeValue(w, v->rampTicks);
        writeValue(w, v->preserved1a);
        writeValue(w, v->targetAlpha);
        writeValue(w, v->preserved1d);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdMotionBindPlusPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x3cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->motionFlags);
        writeValue(w, v->preserved14);
        writeValue(w, v->combatantSlotRaw);
        writeValue(w, v->preserved1a);
        writeValue(w, v->boundPosition);
        writeValue(w, v->eulerDegrees);
        writeValue(w, v->motionFrameDelta);
        writeValue(w, v->bindStartTick);
        writeValue(w, v->bindEndTick);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdCharaUvPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x20U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->modelNodeOrdinal);
        writeValue(w, v->textureStripSelectorA);
        writeValue(w, v->textureStripSelectorB);
        writeValue(w, v->preserved1e);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPutmodelSpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x194U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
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
        writeValue(w, v->positionStart);
        writeValue(w, v->positionEnd);
        writeValue(w, v->preserved192);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdCallCharaPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x1cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->activationTick);
        writeValue(w, v->modelVariant);
        writeValue(w, v->characterModelId);
        writeValue(w, v->preserved1a);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdUpsmokeDxPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x188U);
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
        writeValue(w, v->fadeInTicks);
        writeValue(w, v->fadeTicks);
        writeValue(w, v->copiesPerGroup);
        writeValue(w, v->staggerTicks);
        writeValue(w, v->preserved22);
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
        writeValue(w, v->initialAlpha);
        writeValue(w, v->preserved162);
        writeValue(w, v->position);
        writeValue(w, v->verticalWaveAmplitude);
        writeValue(w, v->verticalWaveFrequency);
        writeValue(w, v->eulerDegrees);
        writeValue(w, v->anchorNode);
        writeValue(w, v->preserved186);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdGattaiHaichiPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x68U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->targetActionId);
        writeValue(w, v->preserved56);
        writeValue(w, v->secondaryActionKey5c);
        writeValue(w, v->preserved5e);
        writeValue(w, v->applyTick);
        writeValue(w, v->restoreTick);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPartsSwitchPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x1cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->disableTick);
        writeValue(w, v->restoreTick);
        writeValue(w, v->modelNodeOrdinal);
        writeValue(w, v->preserved1a);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdCrewWazaPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x38U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->activationDelay);
        writeValue(w, v->preserved16);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdMagicHaichi2Payload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x28U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->placementFlags);
        writeValue(w, v->applyTick);
        writeValue(w, v->restoreTick);
        writeValue(w, v->placementRadius);
        writeValue(w, v->initialAngleDegrees);
        writeValue(w, v->preserved24);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdSetPauseExPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x50U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->targetActionIds);
        writeValue(w, v->secondaryActionKeys);
        writeValue(w, v->triggerTicks);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdStageLight2Payload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x9cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->activationTick);
        writeValue(w, v->transitionTicks);
        writeValue(w, v->initialRampTicks);
        writeValue(w, v->transitionRampTicks);
        writeValue(w, v->runtimeLightSlot);
        writeValue(w, v->preserved26);
        writeValue(w, v->lightVectorsA);
        writeValue(w, v->lightVectorsB);
        writeValue(w, v->waveStartTicks);
        writeValue(w, v->waveEndTicks);
        writeValue(w, v->waveAmplitudes);
        writeValue(w, v->waveFrequencyDegrees);
        writeValue(w, v->initialWavePhaseDegrees);
        writeValue(w, v->rowPulsePeriods);
        writeValue(w, v->phaseCount);
        return w.take_data();
    }
    return std::nullopt;
}
std::optional<StructuredPayloadInfo> infoStructured4(const StdEntryPayloadContent &content,
                                                     std::optional<StdReleaseProfile> profile)
{
    if (const auto *v = std::get_if<StdMotionPause2Payload>(&content))
    {
        return StructuredPayloadInfo{0x30040U, 0x18U, true, false, true};
    }
    if (const auto *v = std::get_if<StdScreenBullerPayload>(&content))
    {
        return StructuredPayloadInfo{0x30042U, 0x3cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdTexcopymodelPayload>(&content))
    {
        return StructuredPayloadInfo{0x30043U, 0x58U, true, false, true};
    }
    if (const auto *v = std::get_if<StdEnvtexfadePayload>(&content))
    {
        return StructuredPayloadInfo{0x30044U, 0x20U, true, false, true};
    }
    if (const auto *v = std::get_if<StdMotionBindPlusPayload>(&content))
    {
        return StructuredPayloadInfo{0x30045U, 0x3cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdCharaUvPayload>(&content))
    {
        return StructuredPayloadInfo{0x30047U, 0x20U, true, false, true};
    }
    if (const auto *v = std::get_if<StdPutmodelSpPayload>(&content))
    {
        return StructuredPayloadInfo{0x30048U, 0x194U, true, false, true};
    }
    if (const auto *v = std::get_if<StdCallCharaPayload>(&content))
    {
        return StructuredPayloadInfo{0x30049U, 0x1cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdUpsmokeDxPayload>(&content))
    {
        return StructuredPayloadInfo{
            0x3004aU, 0x188U, true, true,
            validProfileField(v->quadOrientation, profile, ProfileFieldPolicy::UnsignedByteOnDc)};
    }
    if (const auto *v = std::get_if<StdGattaiHaichiPayload>(&content))
    {
        return StructuredPayloadInfo{0x3004bU, 0x68U, true, false, true};
    }
    if (const auto *v = std::get_if<StdPartsSwitchPayload>(&content))
    {
        return StructuredPayloadInfo{0x3004cU, 0x1cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdCrewWazaPayload>(&content))
    {
        return StructuredPayloadInfo{0x3004dU, 0x38U, true, false, true};
    }
    if (const auto *v = std::get_if<StdMagicHaichi2Payload>(&content))
    {
        return StructuredPayloadInfo{0x3004fU, 0x28U, true, false, true};
    }
    if (const auto *v = std::get_if<StdSetPauseExPayload>(&content))
    {
        return StructuredPayloadInfo{0x30050U, 0x50U, true, false, true};
    }
    if (const auto *v = std::get_if<StdStageLight2Payload>(&content))
    {
        return StructuredPayloadInfo{0x30051U, 0x9cU, true, false, true};
    }
    return std::nullopt;
}
bool jsonStructured4(std::ostream &out, const StdEntryPayloadContent &content)
{
    if (const auto *v = std::get_if<StdMotionPause2Payload>(&content))
    {
        out << "{\"kind\":\"motionPause2\"";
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
        out << ",\"pauseStartTick\":";
        jsonValue(out, v->pauseStartTick);
        out << ",\"pauseEndTick\":";
        jsonValue(out, v->pauseEndTick);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdScreenBullerPayload>(&content))
    {
        out << "{\"kind\":\"screenBuller\"";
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
        out << ",\"preserved14\":";
        jsonValue(out, v->preserved14);
        out << ",\"captureTick\":";
        jsonValue(out, v->captureTick);
        out << ",\"alphaRampStart\":";
        jsonValue(out, v->alphaRampStart);
        out << ",\"preserved1c\":";
        jsonValue(out, v->preserved1c);
        out << ",\"captureReleaseTick\":";
        jsonValue(out, v->captureReleaseTick);
        out << ",\"screenScaleDeltaX\":";
        jsonValue(out, v->screenScaleDeltaX);
        out << ",\"screenScaleDeltaY\":";
        jsonValue(out, v->screenScaleDeltaY);
        out << ",\"alphaDelta\":";
        jsonValue(out, v->alphaDelta);
        out << ",\"initialAlpha\":";
        jsonValue(out, v->initialAlpha);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdTexcopymodelPayload>(&content))
    {
        out << "{\"kind\":\"texcopymodel\"";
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
        out << ",\"copyFlags\":";
        jsonValue(out, v->copyFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"preserved16\":";
        jsonValue(out, v->preserved16);
        out << ",\"targetScalarByte\":";
        jsonValue(out, v->targetScalarByte);
        out << ",\"preserved1d\":";
        jsonValue(out, v->preserved1d);
        out << ",\"nodeEnableBits\":";
        jsonValue(out, v->nodeEnableBits);
        out << ",\"preserved4c\":";
        jsonValue(out, v->preserved4c);
        out << ",\"rampTicks\":";
        jsonValue(out, v->rampTicks);
        out << ",\"preserved50\":";
        jsonValue(out, v->preserved50);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdEnvtexfadePayload>(&content))
    {
        out << "{\"kind\":\"envtexfade\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"preserved16\":";
        jsonValue(out, v->preserved16);
        out << ",\"rampTicks\":";
        jsonValue(out, v->rampTicks);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"targetAlpha\":";
        jsonValue(out, v->targetAlpha);
        out << ",\"preserved1d\":";
        jsonValue(out, v->preserved1d);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdMotionBindPlusPayload>(&content))
    {
        out << "{\"kind\":\"motionBindPlus\"";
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
        out << ",\"motionFlags\":";
        jsonValue(out, v->motionFlags);
        out << ",\"preserved14\":";
        jsonValue(out, v->preserved14);
        out << ",\"combatantSlotRaw\":";
        jsonValue(out, v->combatantSlotRaw);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"boundPosition\":";
        jsonValue(out, v->boundPosition);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << ",\"motionFrameDelta\":";
        jsonValue(out, v->motionFrameDelta);
        out << ",\"bindStartTick\":";
        jsonValue(out, v->bindStartTick);
        out << ",\"bindEndTick\":";
        jsonValue(out, v->bindEndTick);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdCharaUvPayload>(&content))
    {
        out << "{\"kind\":\"charaUv\"";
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
        out << ",\"modelNodeOrdinal\":";
        jsonValue(out, v->modelNodeOrdinal);
        out << ",\"textureStripSelectorA\":";
        jsonValue(out, v->textureStripSelectorA);
        out << ",\"textureStripSelectorB\":";
        jsonValue(out, v->textureStripSelectorB);
        out << ",\"preserved1e\":";
        jsonValue(out, v->preserved1e);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPutmodelSpPayload>(&content))
    {
        out << "{\"kind\":\"putmodelSp\"";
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
        out << ",\"positionStart\":";
        jsonValue(out, v->positionStart);
        out << ",\"positionEnd\":";
        jsonValue(out, v->positionEnd);
        out << ",\"preserved192\":";
        jsonValue(out, v->preserved192);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdCallCharaPayload>(&content))
    {
        out << "{\"kind\":\"callChara\"";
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
        out << ",\"modelVariant\":";
        jsonValue(out, v->modelVariant);
        out << ",\"characterModelId\":";
        jsonValue(out, v->characterModelId);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdUpsmokeDxPayload>(&content))
    {
        out << "{\"kind\":\"upsmokeDx\"";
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
        out << ",\"fadeInTicks\":";
        jsonValue(out, v->fadeInTicks);
        out << ",\"fadeTicks\":";
        jsonValue(out, v->fadeTicks);
        out << ",\"copiesPerGroup\":";
        jsonValue(out, v->copiesPerGroup);
        out << ",\"staggerTicks\":";
        jsonValue(out, v->staggerTicks);
        out << ",\"preserved22\":";
        jsonValue(out, v->preserved22);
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
        out << ",\"initialAlpha\":";
        jsonValue(out, v->initialAlpha);
        out << ",\"preserved162\":";
        jsonValue(out, v->preserved162);
        out << ",\"position\":";
        jsonValue(out, v->position);
        out << ",\"verticalWaveAmplitude\":";
        jsonValue(out, v->verticalWaveAmplitude);
        out << ",\"verticalWaveFrequency\":";
        jsonValue(out, v->verticalWaveFrequency);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << ",\"anchorNode\":";
        jsonValue(out, v->anchorNode);
        out << ",\"preserved186\":";
        jsonValue(out, v->preserved186);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdGattaiHaichiPayload>(&content))
    {
        out << "{\"kind\":\"gattaiHaichi\"";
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
        out << ",\"preserved56\":";
        jsonValue(out, v->preserved56);
        out << ",\"secondaryActionKey5c\":";
        jsonValue(out, v->secondaryActionKey5c);
        out << ",\"preserved5e\":";
        jsonValue(out, v->preserved5e);
        out << ",\"applyTick\":";
        jsonValue(out, v->applyTick);
        out << ",\"restoreTick\":";
        jsonValue(out, v->restoreTick);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPartsSwitchPayload>(&content))
    {
        out << "{\"kind\":\"partsSwitch\"";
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
        out << ",\"disableTick\":";
        jsonValue(out, v->disableTick);
        out << ",\"restoreTick\":";
        jsonValue(out, v->restoreTick);
        out << ",\"modelNodeOrdinal\":";
        jsonValue(out, v->modelNodeOrdinal);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdCrewWazaPayload>(&content))
    {
        out << "{\"kind\":\"crewWaza\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"activationDelay\":";
        jsonValue(out, v->activationDelay);
        out << ",\"preserved16\":";
        jsonValue(out, v->preserved16);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdMagicHaichi2Payload>(&content))
    {
        out << "{\"kind\":\"magicHaichi2\"";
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
        out << ",\"placementFlags\":";
        jsonValue(out, v->placementFlags);
        out << ",\"applyTick\":";
        jsonValue(out, v->applyTick);
        out << ",\"restoreTick\":";
        jsonValue(out, v->restoreTick);
        out << ",\"placementRadius\":";
        jsonValue(out, v->placementRadius);
        out << ",\"initialAngleDegrees\":";
        jsonValue(out, v->initialAngleDegrees);
        out << ",\"preserved24\":";
        jsonValue(out, v->preserved24);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdSetPauseExPayload>(&content))
    {
        out << "{\"kind\":\"setPauseEx\"";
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
        out << ",\"targetActionIds\":";
        jsonValue(out, v->targetActionIds);
        out << ",\"secondaryActionKeys\":";
        jsonValue(out, v->secondaryActionKeys);
        out << ",\"triggerTicks\":";
        jsonValue(out, v->triggerTicks);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdStageLight2Payload>(&content))
    {
        out << "{\"kind\":\"stageLight2\"";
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
        out << ",\"transitionTicks\":";
        jsonValue(out, v->transitionTicks);
        out << ",\"initialRampTicks\":";
        jsonValue(out, v->initialRampTicks);
        out << ",\"transitionRampTicks\":";
        jsonValue(out, v->transitionRampTicks);
        out << ",\"runtimeLightSlot\":";
        jsonValue(out, v->runtimeLightSlot);
        out << ",\"preserved26\":";
        jsonValue(out, v->preserved26);
        out << ",\"lightVectorsA\":";
        jsonValue(out, v->lightVectorsA);
        out << ",\"lightVectorsB\":";
        jsonValue(out, v->lightVectorsB);
        out << ",\"waveStartTicks\":";
        jsonValue(out, v->waveStartTicks);
        out << ",\"waveEndTicks\":";
        jsonValue(out, v->waveEndTicks);
        out << ",\"waveAmplitudes\":";
        jsonValue(out, v->waveAmplitudes);
        out << ",\"waveFrequencyDegrees\":";
        jsonValue(out, v->waveFrequencyDegrees);
        out << ",\"initialWavePhaseDegrees\":";
        jsonValue(out, v->initialWavePhaseDegrees);
        out << ",\"rowPulsePeriods\":";
        jsonValue(out, v->rowPulsePeriods);
        out << ",\"phaseCount\":";
        jsonValue(out, v->phaseCount);
        out << '}';
        return true;
    }
    return false;
}
} // namespace spice::stdfile::detail
