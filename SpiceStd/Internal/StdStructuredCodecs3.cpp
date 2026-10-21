#include "StdStructuredCodecSupport.h"

namespace spice::stdfile::detail
{
std::optional<StdEntryPayloadContent> parseStructured3(std::uint32_t key, const spice::root::EndianReader &r,
                                                       std::size_t offset, std::optional<StdReleaseProfile> profile)
{
    switch (key)
    {
    case 0x3002cU: {
        StdCharaPressPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleStart, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleRampTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.curveStart, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.targetBitSetTick, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.targetBitClearTick, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved22, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        readValue(v.targetScaleFactors, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.curveDamping, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.curveFrequency, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.curveDisplacement, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved3c, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3002dU: {
        StdModelBindPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved14, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.bindStartTick, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.bindEndTick, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNodeRaw, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1e, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3002fU: {
        StdUpsmokeSpPayload v;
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
        readValue(v.quadOrientation, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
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
        return v;
    }
    case 0x30030U: {
        StdScreenshotPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.motionFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.captureTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeStart, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved18, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.captureReleaseTick, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1e, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDegrees, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialMotionFrame, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30031U: {
        StdConeColisionPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.movementEndTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNode, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.coneOrigin, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.edgeSpeed, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.hitFlags, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.spreadAngle, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30033U: {
        StdParticleSprPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.particleFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.endTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutTicks, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialSize, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.maximumSize, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.sizeDelta, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNode, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved2a, r, offset + 0x2aU, profile, ProfileFieldPolicy::Common);
        readValue(v.particleCount, r, offset + 0x12eU, profile, ProfileFieldPolicy::Common);
        readValue(v.randomRadius, r, offset + 0x130U, profile, ProfileFieldPolicy::Common);
        readValue(v.baseHeight, r, offset + 0x134U, profile, ProfileFieldPolicy::Common);
        readValue(v.randomHeight, r, offset + 0x138U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved13c, r, offset + 0x13cU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialAlpha, r, offset + 0x144U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved146, r, offset + 0x146U, profile, ProfileFieldPolicy::Common);
        readValue(v.baseX, r, offset + 0x148U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved14c, r, offset + 0x14cU, profile, ProfileFieldPolicy::Common);
        readValue(v.baseZ, r, offset + 0x150U, profile, ProfileFieldPolicy::Common);
        readValue(v.waveAmplitude, r, offset + 0x154U, profile, ProfileFieldPolicy::Common);
        readValue(v.waveFrequency, r, offset + 0x158U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30034U: {
        StdZoomScreenPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30035U: {
        StdDebugFramePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30037U: {
        StdRangeFadePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.selectionFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstRampStart, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstRampTicks, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondRampStart, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondRampTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.rangeSelectionMode, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.rangeSelectionArgument, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved20, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30038U: {
        StdOffsetMovePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.applyTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.restoreTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.relativePosition, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved24, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30039U: {
        StdTexscreenexPayload v;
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
        readValue(v.textureDeltaU, r, offset + 0x122U, profile, ProfileFieldPolicy::Common);
        readValue(v.textureDeltaV, r, offset + 0x124U, profile, ProfileFieldPolicy::Common);
        readValue(v.colorBytesBGR, r, offset + 0x126U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved129, r, offset + 0x129U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3003aU: {
        StdMagicHaichiPayload v;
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
        readValue(v.angularDivisor, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved25, r, offset + 0x25U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3003cU: {
        StdDragonmovePayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.placementMode, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.placementCount, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.placementPositions, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.placementAngles, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3003eU: {
        StdCameraEffectPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.offsetAxisFlags, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.completionTick, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.curveDamping, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.curveFrequency, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialDisplacement, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved28, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x3003fU: {
        StdMotionBindPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.motionFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved14, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.boundPosition, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.motionFrameDelta, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.bindStartTick, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.bindEndTick, r, offset + 0x2aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    default:
        return std::nullopt;
    }
}
std::optional<std::vector<std::uint8_t>> encodeStructured3(const StdEntryPayloadContent &content,
                                                           spice::root::Endian endian)
{
    if (const auto *v = std::get_if<StdCharaPressPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x44U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->scaleStart);
        writeValue(w, v->scaleRampTicks);
        writeValue(w, v->curveStart);
        writeValue(w, v->targetBitSetTick);
        writeValue(w, v->targetBitClearTick);
        writeValue(w, v->preserved22);
        writeValue(w, v->targetScaleFactors);
        writeValue(w, v->curveDamping);
        writeValue(w, v->curveFrequency);
        writeValue(w, v->curveDisplacement);
        writeValue(w, v->preserved3c);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdModelBindPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x2cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->anchorFlags);
        writeValue(w, v->preserved14);
        writeValue(w, v->bindStartTick);
        writeValue(w, v->bindEndTick);
        writeValue(w, v->anchorNodeRaw);
        writeValue(w, v->preserved1e);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdUpsmokeSpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x178U);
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
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdScreenshotPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x30U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->motionFlags);
        writeValue(w, v->captureTick);
        writeValue(w, v->fadeStart);
        writeValue(w, v->preserved18);
        writeValue(w, v->fadeTicks);
        writeValue(w, v->captureReleaseTick);
        writeValue(w, v->preserved1e);
        writeValue(w, v->eulerDegrees);
        writeValue(w, v->initialMotionFrame);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdConeColisionPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x34U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->anchorFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->movementEndTick);
        writeValue(w, v->anchorNode);
        writeValue(w, v->preserved1a);
        writeValue(w, v->coneOrigin);
        writeValue(w, v->edgeSpeed);
        writeValue(w, v->hitFlags);
        writeValue(w, v->spreadAngle);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdParticleSprPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x15cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->particleFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->endTick);
        writeValue(w, v->fadeOutTicks);
        writeValue(w, v->fadeInTicks);
        writeValue(w, v->initialSize);
        writeValue(w, v->maximumSize);
        writeValue(w, v->sizeDelta);
        writeValue(w, v->anchorNode);
        writeValue(w, v->preserved2a);
        writeValue(w, v->particleCount);
        writeValue(w, v->randomRadius);
        writeValue(w, v->baseHeight);
        writeValue(w, v->randomHeight);
        writeValue(w, v->preserved13c);
        writeValue(w, v->initialAlpha);
        writeValue(w, v->preserved146);
        writeValue(w, v->baseX);
        writeValue(w, v->preserved14c);
        writeValue(w, v->baseZ);
        writeValue(w, v->waveAmplitude);
        writeValue(w, v->waveFrequency);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdZoomScreenPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x38U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdDebugFramePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x18U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdRangeFadePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x28U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->selectionFlags);
        writeValue(w, v->firstRampStart);
        writeValue(w, v->firstRampTicks);
        writeValue(w, v->secondRampStart);
        writeValue(w, v->secondRampTicks);
        writeValue(w, v->rangeSelectionMode);
        writeValue(w, v->rangeSelectionArgument);
        writeValue(w, v->preserved20);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdOffsetMovePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x30U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->applyTick);
        writeValue(w, v->restoreTick);
        writeValue(w, v->relativePosition);
        writeValue(w, v->preserved24);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdTexscreenexPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x12cU);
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
        writeValue(w, v->textureDeltaU);
        writeValue(w, v->textureDeltaV);
        writeValue(w, v->colorBytesBGR);
        writeValue(w, v->preserved129);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdMagicHaichiPayload>(&content))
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
        writeValue(w, v->angularDivisor);
        writeValue(w, v->preserved25);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdDragonmovePayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x54U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->placementMode);
        writeValue(w, v->placementCount);
        writeValue(w, v->placementPositions);
        writeValue(w, v->placementAngles);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdCameraEffectPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x30U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->offsetAxisFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->completionTick);
        writeValue(w, v->curveDamping);
        writeValue(w, v->curveFrequency);
        writeValue(w, v->initialDisplacement);
        writeValue(w, v->preserved28);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdMotionBindPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x2cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->motionFlags);
        writeValue(w, v->preserved14);
        writeValue(w, v->boundPosition);
        writeValue(w, v->motionFrameDelta);
        writeValue(w, v->bindStartTick);
        writeValue(w, v->bindEndTick);
        return w.take_data();
    }
    return std::nullopt;
}
std::optional<StructuredPayloadInfo> infoStructured3(const StdEntryPayloadContent &content,
                                                     std::optional<StdReleaseProfile> profile)
{
    if (const auto *v = std::get_if<StdCharaPressPayload>(&content))
    {
        return StructuredPayloadInfo{0x3002cU, 0x44U, true, false, true};
    }
    if (const auto *v = std::get_if<StdModelBindPayload>(&content))
    {
        return StructuredPayloadInfo{0x3002dU, 0x2cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdUpsmokeSpPayload>(&content))
    {
        return StructuredPayloadInfo{0x3002fU, 0x178U, true, false, true};
    }
    if (const auto *v = std::get_if<StdScreenshotPayload>(&content))
    {
        return StructuredPayloadInfo{0x30030U, 0x30U, true, false, true};
    }
    if (const auto *v = std::get_if<StdConeColisionPayload>(&content))
    {
        return StructuredPayloadInfo{0x30031U, 0x34U, true, false, true};
    }
    if (const auto *v = std::get_if<StdParticleSprPayload>(&content))
    {
        return StructuredPayloadInfo{0x30033U, 0x15cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdZoomScreenPayload>(&content))
    {
        return StructuredPayloadInfo{0x30034U, 0x38U, true, false, true};
    }
    if (const auto *v = std::get_if<StdDebugFramePayload>(&content))
    {
        return StructuredPayloadInfo{0x30035U, 0x18U, true, false, true};
    }
    if (const auto *v = std::get_if<StdRangeFadePayload>(&content))
    {
        return StructuredPayloadInfo{0x30037U, 0x28U, true, false, true};
    }
    if (const auto *v = std::get_if<StdOffsetMovePayload>(&content))
    {
        return StructuredPayloadInfo{0x30038U, 0x30U, true, false, true};
    }
    if (const auto *v = std::get_if<StdTexscreenexPayload>(&content))
    {
        return StructuredPayloadInfo{0x30039U, 0x12cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdMagicHaichiPayload>(&content))
    {
        return StructuredPayloadInfo{0x3003aU, 0x28U, true, false, true};
    }
    if (const auto *v = std::get_if<StdDragonmovePayload>(&content))
    {
        return StructuredPayloadInfo{0x3003cU, 0x54U, true, false, true};
    }
    if (const auto *v = std::get_if<StdCameraEffectPayload>(&content))
    {
        return StructuredPayloadInfo{0x3003eU, 0x30U, true, false, true};
    }
    if (const auto *v = std::get_if<StdMotionBindPayload>(&content))
    {
        return StructuredPayloadInfo{0x3003fU, 0x2cU, true, false, true};
    }
    return std::nullopt;
}
bool jsonStructured3(std::ostream &out, const StdEntryPayloadContent &content)
{
    if (const auto *v = std::get_if<StdCharaPressPayload>(&content))
    {
        out << "{\"kind\":\"charaPress\"";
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
        out << ",\"scaleStart\":";
        jsonValue(out, v->scaleStart);
        out << ",\"scaleRampTicks\":";
        jsonValue(out, v->scaleRampTicks);
        out << ",\"curveStart\":";
        jsonValue(out, v->curveStart);
        out << ",\"targetBitSetTick\":";
        jsonValue(out, v->targetBitSetTick);
        out << ",\"targetBitClearTick\":";
        jsonValue(out, v->targetBitClearTick);
        out << ",\"preserved22\":";
        jsonValue(out, v->preserved22);
        out << ",\"targetScaleFactors\":";
        jsonValue(out, v->targetScaleFactors);
        out << ",\"curveDamping\":";
        jsonValue(out, v->curveDamping);
        out << ",\"curveFrequency\":";
        jsonValue(out, v->curveFrequency);
        out << ",\"curveDisplacement\":";
        jsonValue(out, v->curveDisplacement);
        out << ",\"preserved3c\":";
        jsonValue(out, v->preserved3c);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdModelBindPayload>(&content))
    {
        out << "{\"kind\":\"modelBind\"";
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
        out << ",\"anchorFlags\":";
        jsonValue(out, v->anchorFlags);
        out << ",\"preserved14\":";
        jsonValue(out, v->preserved14);
        out << ",\"bindStartTick\":";
        jsonValue(out, v->bindStartTick);
        out << ",\"bindEndTick\":";
        jsonValue(out, v->bindEndTick);
        out << ",\"anchorNodeRaw\":";
        jsonValue(out, v->anchorNodeRaw);
        out << ",\"preserved1e\":";
        jsonValue(out, v->preserved1e);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdUpsmokeSpPayload>(&content))
    {
        out << "{\"kind\":\"upsmokeSp\"";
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
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdScreenshotPayload>(&content))
    {
        out << "{\"kind\":\"screenshot\"";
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
        out << ",\"captureTick\":";
        jsonValue(out, v->captureTick);
        out << ",\"fadeStart\":";
        jsonValue(out, v->fadeStart);
        out << ",\"preserved18\":";
        jsonValue(out, v->preserved18);
        out << ",\"fadeTicks\":";
        jsonValue(out, v->fadeTicks);
        out << ",\"captureReleaseTick\":";
        jsonValue(out, v->captureReleaseTick);
        out << ",\"preserved1e\":";
        jsonValue(out, v->preserved1e);
        out << ",\"eulerDegrees\":";
        jsonValue(out, v->eulerDegrees);
        out << ",\"initialMotionFrame\":";
        jsonValue(out, v->initialMotionFrame);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdConeColisionPayload>(&content))
    {
        out << "{\"kind\":\"coneColision\"";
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
        out << ",\"anchorFlags\":";
        jsonValue(out, v->anchorFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"movementEndTick\":";
        jsonValue(out, v->movementEndTick);
        out << ",\"anchorNode\":";
        jsonValue(out, v->anchorNode);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"coneOrigin\":";
        jsonValue(out, v->coneOrigin);
        out << ",\"edgeSpeed\":";
        jsonValue(out, v->edgeSpeed);
        out << ",\"hitFlags\":";
        jsonValue(out, v->hitFlags);
        out << ",\"spreadAngle\":";
        jsonValue(out, v->spreadAngle);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdParticleSprPayload>(&content))
    {
        out << "{\"kind\":\"particleSpr\"";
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
        out << ",\"particleFlags\":";
        jsonValue(out, v->particleFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"endTick\":";
        jsonValue(out, v->endTick);
        out << ",\"fadeOutTicks\":";
        jsonValue(out, v->fadeOutTicks);
        out << ",\"fadeInTicks\":";
        jsonValue(out, v->fadeInTicks);
        out << ",\"initialSize\":";
        jsonValue(out, v->initialSize);
        out << ",\"maximumSize\":";
        jsonValue(out, v->maximumSize);
        out << ",\"sizeDelta\":";
        jsonValue(out, v->sizeDelta);
        out << ",\"anchorNode\":";
        jsonValue(out, v->anchorNode);
        out << ",\"preserved2a\":";
        jsonValue(out, v->preserved2a);
        out << ",\"particleCount\":";
        jsonValue(out, v->particleCount);
        out << ",\"randomRadius\":";
        jsonValue(out, v->randomRadius);
        out << ",\"baseHeight\":";
        jsonValue(out, v->baseHeight);
        out << ",\"randomHeight\":";
        jsonValue(out, v->randomHeight);
        out << ",\"preserved13c\":";
        jsonValue(out, v->preserved13c);
        out << ",\"initialAlpha\":";
        jsonValue(out, v->initialAlpha);
        out << ",\"preserved146\":";
        jsonValue(out, v->preserved146);
        out << ",\"baseX\":";
        jsonValue(out, v->baseX);
        out << ",\"preserved14c\":";
        jsonValue(out, v->preserved14c);
        out << ",\"baseZ\":";
        jsonValue(out, v->baseZ);
        out << ",\"waveAmplitude\":";
        jsonValue(out, v->waveAmplitude);
        out << ",\"waveFrequency\":";
        jsonValue(out, v->waveFrequency);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdZoomScreenPayload>(&content))
    {
        out << "{\"kind\":\"zoomScreen\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdDebugFramePayload>(&content))
    {
        out << "{\"kind\":\"debugFrame\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdRangeFadePayload>(&content))
    {
        out << "{\"kind\":\"rangeFade\"";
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
        out << ",\"selectionFlags\":";
        jsonValue(out, v->selectionFlags);
        out << ",\"firstRampStart\":";
        jsonValue(out, v->firstRampStart);
        out << ",\"firstRampTicks\":";
        jsonValue(out, v->firstRampTicks);
        out << ",\"secondRampStart\":";
        jsonValue(out, v->secondRampStart);
        out << ",\"secondRampTicks\":";
        jsonValue(out, v->secondRampTicks);
        out << ",\"rangeSelectionMode\":";
        jsonValue(out, v->rangeSelectionMode);
        out << ",\"rangeSelectionArgument\":";
        jsonValue(out, v->rangeSelectionArgument);
        out << ",\"preserved20\":";
        jsonValue(out, v->preserved20);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdOffsetMovePayload>(&content))
    {
        out << "{\"kind\":\"offsetMove\"";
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
        out << ",\"relativePosition\":";
        jsonValue(out, v->relativePosition);
        out << ",\"preserved24\":";
        jsonValue(out, v->preserved24);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdTexscreenexPayload>(&content))
    {
        out << "{\"kind\":\"texscreenex\"";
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
        out << ",\"textureDeltaU\":";
        jsonValue(out, v->textureDeltaU);
        out << ",\"textureDeltaV\":";
        jsonValue(out, v->textureDeltaV);
        out << ",\"colorBytesBGR\":";
        jsonValue(out, v->colorBytesBGR);
        out << ",\"preserved129\":";
        jsonValue(out, v->preserved129);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdMagicHaichiPayload>(&content))
    {
        out << "{\"kind\":\"magicHaichi\"";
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
        out << ",\"angularDivisor\":";
        jsonValue(out, v->angularDivisor);
        out << ",\"preserved25\":";
        jsonValue(out, v->preserved25);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdDragonmovePayload>(&content))
    {
        out << "{\"kind\":\"dragonmove\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"placementMode\":";
        jsonValue(out, v->placementMode);
        out << ",\"placementCount\":";
        jsonValue(out, v->placementCount);
        out << ",\"placementPositions\":";
        jsonValue(out, v->placementPositions);
        out << ",\"placementAngles\":";
        jsonValue(out, v->placementAngles);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdCameraEffectPayload>(&content))
    {
        out << "{\"kind\":\"cameraEffect\"";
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
        out << ",\"offsetAxisFlags\":";
        jsonValue(out, v->offsetAxisFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"completionTick\":";
        jsonValue(out, v->completionTick);
        out << ",\"curveDamping\":";
        jsonValue(out, v->curveDamping);
        out << ",\"curveFrequency\":";
        jsonValue(out, v->curveFrequency);
        out << ",\"initialDisplacement\":";
        jsonValue(out, v->initialDisplacement);
        out << ",\"preserved28\":";
        jsonValue(out, v->preserved28);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdMotionBindPayload>(&content))
    {
        out << "{\"kind\":\"motionBind\"";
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
        out << ",\"boundPosition\":";
        jsonValue(out, v->boundPosition);
        out << ",\"motionFrameDelta\":";
        jsonValue(out, v->motionFrameDelta);
        out << ",\"bindStartTick\":";
        jsonValue(out, v->bindStartTick);
        out << ",\"bindEndTick\":";
        jsonValue(out, v->bindEndTick);
        out << '}';
        return true;
    }
    return false;
}
} // namespace spice::stdfile::detail
