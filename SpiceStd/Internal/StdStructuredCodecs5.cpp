#include "StdStructuredCodecSupport.h"

namespace spice::stdfile::detail
{
std::optional<StdEntryPayloadContent> parseStructured5(std::uint32_t key, const spice::root::EndianReader &r,
                                                       std::size_t offset, std::optional<StdReleaseProfile> profile)
{
    switch (key)
    {
    case 0x30052U: {
        StdDuplimotionPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved16, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30053U: {
        StdPutModelMinusPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.resourceKey, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved0c, r, offset + 0xcU, profile, ProfileFieldPolicy::Common);
        readValue(v.modelFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutStartTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInStartTick, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeInTicks, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeOutTicks, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNodeRaw, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialPosition, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialEulerDegrees, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.positionDeltaPerTick, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerDeltaDegreesPerTick, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleDeltaA, r, offset + 0x50U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleAStartTick, r, offset + 0x5cU, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleATicks, r, offset + 0x5eU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialScale, r, offset + 0x60U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleDeltaB, r, offset + 0x6cU, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleBStartTick, r, offset + 0x78U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleBTicks, r, offset + 0x7aU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureStripSelectorA, r, offset + 0x7cU, profile, ProfileFieldPolicy::Common);
        readValue(v.textureStripSelectorB, r, offset + 0x7eU, profile, ProfileFieldPolicy::Common);
        readValue(v.motionFrameDelta, r, offset + 0x80U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerStartTick, r, offset + 0x84U, profile, ProfileFieldPolicy::Common);
        readValue(v.eulerEndTick, r, offset + 0x86U, profile, ProfileFieldPolicy::Common);
        readValue(v.fallbackRenderParam, r, offset + 0x88U, profile, ProfileFieldPolicy::Common);
        readValue(v.positionStartTick, r, offset + 0x8aU, profile, ProfileFieldPolicy::Common);
        readValue(v.positionEndTick, r, offset + 0x8cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved8e, r, offset + 0x8eU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30054U: {
        StdHighShadowPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.completionTick, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.shadowPosition, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorNodes, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.anchorPositions, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.shadowMode, r, offset + 0x44U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved46, r, offset + 0x46U, profile, ProfileFieldPolicy::Common);
        readValue(v.shadowScalar, r, offset + 0x48U, profile, ProfileFieldPolicy::Common);
        readValue(v.scaleFactors, r, offset + 0x4cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved58, r, offset + 0x58U, profile, ProfileFieldPolicy::Common);
        readValue(v.nodeEnableBits, r, offset + 0x6cU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30055U: {
        StdPulPackPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.pulseFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved14, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.outputChannelRaw, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.sampleInterval, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.prewarmSamples, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.endSample, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.pulseMode, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        readValue(v.packedArgumentRaw, r, offset + 0x24U, profile, ProfileFieldPolicy::SignedByteOnDc);
        readValue(v.preserved26, r, offset + 0x26U, profile, ProfileFieldPolicy::Common);
        readValue(v.curveDamping, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.curveFrequency, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialAmplitude, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialVelocity, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.timeStep, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30056U: {
        StdScreenEffPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.screenFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.completionTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved18, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.depthChangeStart, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.depthChangeEnd, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.drawMode, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.requestWordA, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        readValue(v.requestWordB, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved26, r, offset + 0x26U, profile, ProfileFieldPolicy::Common);
        readValue(v.alphaFactor, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.waveFrequency, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.offsetX, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.offsetY, r, offset + 0x32U, profile, ProfileFieldPolicy::Common);
        readValue(v.waveAmplitudeX, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.waveAmplitudeY, r, offset + 0x36U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialDepth, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        readValue(v.depthDelta, r, offset + 0x3cU, profile, ProfileFieldPolicy::Common);
        readValue(v.changedDepth, r, offset + 0x40U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30057U: {
        StdExtCharaPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.familyFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationOrAction, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.completionOrSecondaryKey, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.sinePhaseMultiplier, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialRenderScalar, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.initialMode, r, offset + 0x20U, profile, ProfileFieldPolicy::SignedByteOnDc);
        readValue(v.modeChangeTick, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        readValue(v.changedMode, r, offset + 0x24U, profile, ProfileFieldPolicy::SignedByteOnDc);
        readValue(v.packedBitsShift11, r, offset + 0x26U, profile, ProfileFieldPolicy::Common);
        readValue(v.packedBitsShift8, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.sineClampTick, r, offset + 0x2aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30058U: {
        StdSysCamera2Payload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.commonFlags, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.familyFlags, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.activationOrAction, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.completionOrSecondaryKey, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.interpolationDuration, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.modeUnionScalars, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.ownerNodeOrdinal, r, offset + 0x64U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved66, r, offset + 0x66U, profile, ProfileFieldPolicy::Common);
        readValue(v.linkedNodeLocalOffset, r, offset + 0x68U, profile, ProfileFieldPolicy::Common);
        readValue(v.orbitAngularStep, r, offset + 0x74U, profile, ProfileFieldPolicy::Common);
        readValue(v.submode, r, offset + 0x78U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved7a, r, offset + 0x7aU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x30059U: {
        StdAllFadeOutPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.firstTransitionTick, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondTransitionTick, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50001U: {
        StdSetPosFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.positionX, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.positionY, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.positionZ, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.heightOrVerticalBase, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved20, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.primaryEulerX, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.primaryEulerY, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.primaryEulerZ, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryEulerX, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryEulerY, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryEulerZ, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50002U: {
        StdBoundFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseIncrementFactor, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.sineAmplitude, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50003U: {
        StdSetAng1FpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryEulerTarget0, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryEulerTarget1, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryEulerTarget2, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50004U: {
        StdSetAng2FpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryEulerDelta0, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryEulerDelta1, r, offset + 0x34U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryEulerDelta2, r, offset + 0x38U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50005U: {
        StdInitPosFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.basePosition0, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.basePosition1, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.basePosition2, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1c, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50006U: {
        StdPubAngFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.primaryEulerDelta0, r, offset + 0x24U, profile, ProfileFieldPolicy::Common);
        readValue(v.primaryEulerDelta1, r, offset + 0x28U, profile, ProfileFieldPolicy::Common);
        readValue(v.primaryEulerDelta2, r, offset + 0x2cU, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved30, r, offset + 0x30U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50007U: {
        StdAttackFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.horizontalScaleFactor, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseDuration, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.motionOrPhaseThreshold, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.attackMode, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.verticalOffset, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryPhaseThreshold, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved22, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    default:
        return std::nullopt;
    }
}
std::optional<std::vector<std::uint8_t>> encodeStructured5(const StdEntryPayloadContent &content,
                                                           spice::root::Endian endian)
{
    if (const auto *v = std::get_if<StdDuplimotionPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x1cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->resourceKey);
        writeValue(w, v->preserved0c);
        writeValue(w, v->activationTick);
        writeValue(w, v->preserved16);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPutModelMinusPayload>(&content))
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
        writeValue(w, v->fadeOutStartTick);
        writeValue(w, v->fadeInStartTick);
        writeValue(w, v->fadeInTicks);
        writeValue(w, v->fadeOutTicks);
        writeValue(w, v->anchorNodeRaw);
        writeValue(w, v->initialPosition);
        writeValue(w, v->initialEulerDegrees);
        writeValue(w, v->positionDeltaPerTick);
        writeValue(w, v->eulerDeltaDegreesPerTick);
        writeValue(w, v->scaleDeltaA);
        writeValue(w, v->scaleAStartTick);
        writeValue(w, v->scaleATicks);
        writeValue(w, v->initialScale);
        writeValue(w, v->scaleDeltaB);
        writeValue(w, v->scaleBStartTick);
        writeValue(w, v->scaleBTicks);
        writeValue(w, v->textureStripSelectorA);
        writeValue(w, v->textureStripSelectorB);
        writeValue(w, v->motionFrameDelta);
        writeValue(w, v->eulerStartTick);
        writeValue(w, v->eulerEndTick);
        writeValue(w, v->fallbackRenderParam);
        writeValue(w, v->positionStartTick);
        writeValue(w, v->positionEndTick);
        writeValue(w, v->preserved8e);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdHighShadowPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0xa8U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->activationTick);
        writeValue(w, v->completionTick);
        writeValue(w, v->shadowPosition);
        writeValue(w, v->anchorNodes);
        writeValue(w, v->anchorPositions);
        writeValue(w, v->shadowMode);
        writeValue(w, v->preserved46);
        writeValue(w, v->shadowScalar);
        writeValue(w, v->scaleFactors);
        writeValue(w, v->preserved58);
        writeValue(w, v->nodeEnableBits);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPulPackPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x3cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->pulseFlags);
        writeValue(w, v->preserved14);
        writeValue(w, v->outputChannelRaw);
        writeValue(w, v->sampleInterval);
        writeValue(w, v->prewarmSamples);
        writeValue(w, v->endSample);
        writeValue(w, v->activationTick);
        writeValue(w, v->pulseMode);
        writeValue(w, v->packedArgumentRaw);
        writeValue(w, v->preserved26);
        writeValue(w, v->curveDamping);
        writeValue(w, v->curveFrequency);
        writeValue(w, v->initialAmplitude);
        writeValue(w, v->initialVelocity);
        writeValue(w, v->timeStep);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdScreenEffPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x44U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->screenFlags);
        writeValue(w, v->activationTick);
        writeValue(w, v->completionTick);
        writeValue(w, v->preserved18);
        writeValue(w, v->depthChangeStart);
        writeValue(w, v->depthChangeEnd);
        writeValue(w, v->drawMode);
        writeValue(w, v->requestWordA);
        writeValue(w, v->requestWordB);
        writeValue(w, v->preserved26);
        writeValue(w, v->alphaFactor);
        writeValue(w, v->waveFrequency);
        writeValue(w, v->offsetX);
        writeValue(w, v->offsetY);
        writeValue(w, v->waveAmplitudeX);
        writeValue(w, v->waveAmplitudeY);
        writeValue(w, v->initialDepth);
        writeValue(w, v->depthDelta);
        writeValue(w, v->changedDepth);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdExtCharaPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x2cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->familyFlags);
        writeValue(w, v->activationOrAction);
        writeValue(w, v->completionOrSecondaryKey);
        writeValue(w, v->sinePhaseMultiplier);
        writeValue(w, v->initialRenderScalar);
        writeValue(w, v->initialMode);
        writeValue(w, v->modeChangeTick);
        writeValue(w, v->changedMode);
        writeValue(w, v->packedBitsShift11);
        writeValue(w, v->packedBitsShift8);
        writeValue(w, v->sineClampTick);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdSysCamera2Payload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x7cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->commonFlags);
        writeValue(w, v->preserved08);
        writeValue(w, v->familyFlags);
        writeValue(w, v->activationOrAction);
        writeValue(w, v->completionOrSecondaryKey);
        writeValue(w, v->interpolationDuration);
        writeValue(w, v->preserved1a);
        writeValue(w, v->modeUnionScalars);
        writeValue(w, v->ownerNodeOrdinal);
        writeValue(w, v->preserved66);
        writeValue(w, v->linkedNodeLocalOffset);
        writeValue(w, v->orbitAngularStep);
        writeValue(w, v->submode);
        writeValue(w, v->preserved7a);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdAllFadeOutPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x18U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->firstTransitionTick);
        writeValue(w, v->secondTransitionTick);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdSetPosFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x3cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->positionX);
        writeValue(w, v->positionY);
        writeValue(w, v->positionZ);
        writeValue(w, v->heightOrVerticalBase);
        writeValue(w, v->preserved20);
        writeValue(w, v->primaryEulerX);
        writeValue(w, v->primaryEulerY);
        writeValue(w, v->primaryEulerZ);
        writeValue(w, v->secondaryEulerX);
        writeValue(w, v->secondaryEulerY);
        writeValue(w, v->secondaryEulerZ);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdBoundFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x18U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->phaseIncrementFactor);
        writeValue(w, v->sineAmplitude);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdSetAng1FpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x3cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->secondaryEulerTarget0);
        writeValue(w, v->secondaryEulerTarget1);
        writeValue(w, v->secondaryEulerTarget2);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdSetAng2FpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x3cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->secondaryEulerDelta0);
        writeValue(w, v->secondaryEulerDelta1);
        writeValue(w, v->secondaryEulerDelta2);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdInitPosFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x3cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->basePosition0);
        writeValue(w, v->basePosition1);
        writeValue(w, v->basePosition2);
        writeValue(w, v->preserved1c);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPubAngFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x3cU);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->primaryEulerDelta0);
        writeValue(w, v->primaryEulerDelta1);
        writeValue(w, v->primaryEulerDelta2);
        writeValue(w, v->preserved30);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdAttackFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x24U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->horizontalScaleFactor);
        writeValue(w, v->phaseDuration);
        writeValue(w, v->motionOrPhaseThreshold);
        writeValue(w, v->attackMode);
        writeValue(w, v->preserved1a);
        writeValue(w, v->verticalOffset);
        writeValue(w, v->secondaryPhaseThreshold);
        writeValue(w, v->preserved22);
        return w.take_data();
    }
    return std::nullopt;
}
std::optional<StructuredPayloadInfo> infoStructured5(const StdEntryPayloadContent &content,
                                                     std::optional<StdReleaseProfile> profile)
{
    if (const auto *v = std::get_if<StdDuplimotionPayload>(&content))
    {
        return StructuredPayloadInfo{0x30052U, 0x1cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdPutModelMinusPayload>(&content))
    {
        return StructuredPayloadInfo{0x30053U, 0x90U, true, false, true};
    }
    if (const auto *v = std::get_if<StdHighShadowPayload>(&content))
    {
        return StructuredPayloadInfo{0x30054U, 0xa8U, true, false, true};
    }
    if (const auto *v = std::get_if<StdPulPackPayload>(&content))
    {
        return StructuredPayloadInfo{
            0x30055U, 0x3cU, true, true,
            validProfileField(v->packedArgumentRaw, profile, ProfileFieldPolicy::SignedByteOnDc)};
    }
    if (const auto *v = std::get_if<StdScreenEffPayload>(&content))
    {
        return StructuredPayloadInfo{0x30056U, 0x44U, true, false, true};
    }
    if (const auto *v = std::get_if<StdExtCharaPayload>(&content))
    {
        return StructuredPayloadInfo{
            0x30057U, 0x2cU, true, true,
            validProfileField(v->initialMode, profile, ProfileFieldPolicy::SignedByteOnDc) &&
                validProfileField(v->changedMode, profile, ProfileFieldPolicy::SignedByteOnDc)};
    }
    if (const auto *v = std::get_if<StdSysCamera2Payload>(&content))
    {
        return StructuredPayloadInfo{0x30058U, 0x7cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdAllFadeOutPayload>(&content))
    {
        return StructuredPayloadInfo{0x30059U, 0x18U, true, false, true};
    }
    if (const auto *v = std::get_if<StdSetPosFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50001U, 0x3cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdBoundFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50002U, 0x18U, true, false, true};
    }
    if (const auto *v = std::get_if<StdSetAng1FpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50003U, 0x3cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdSetAng2FpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50004U, 0x3cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdInitPosFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50005U, 0x3cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdPubAngFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50006U, 0x3cU, true, false, true};
    }
    if (const auto *v = std::get_if<StdAttackFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50007U, 0x24U, true, false, true};
    }
    return std::nullopt;
}
bool jsonStructured5(std::ostream &out, const StdEntryPayloadContent &content)
{
    if (const auto *v = std::get_if<StdDuplimotionPayload>(&content))
    {
        out << "{\"kind\":\"duplimotion\"";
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
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"preserved16\":";
        jsonValue(out, v->preserved16);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPutModelMinusPayload>(&content))
    {
        out << "{\"kind\":\"putModelMinus\"";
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
        out << ",\"fadeOutStartTick\":";
        jsonValue(out, v->fadeOutStartTick);
        out << ",\"fadeInStartTick\":";
        jsonValue(out, v->fadeInStartTick);
        out << ",\"fadeInTicks\":";
        jsonValue(out, v->fadeInTicks);
        out << ",\"fadeOutTicks\":";
        jsonValue(out, v->fadeOutTicks);
        out << ",\"anchorNodeRaw\":";
        jsonValue(out, v->anchorNodeRaw);
        out << ",\"initialPosition\":";
        jsonValue(out, v->initialPosition);
        out << ",\"initialEulerDegrees\":";
        jsonValue(out, v->initialEulerDegrees);
        out << ",\"positionDeltaPerTick\":";
        jsonValue(out, v->positionDeltaPerTick);
        out << ",\"eulerDeltaDegreesPerTick\":";
        jsonValue(out, v->eulerDeltaDegreesPerTick);
        out << ",\"scaleDeltaA\":";
        jsonValue(out, v->scaleDeltaA);
        out << ",\"scaleAStartTick\":";
        jsonValue(out, v->scaleAStartTick);
        out << ",\"scaleATicks\":";
        jsonValue(out, v->scaleATicks);
        out << ",\"initialScale\":";
        jsonValue(out, v->initialScale);
        out << ",\"scaleDeltaB\":";
        jsonValue(out, v->scaleDeltaB);
        out << ",\"scaleBStartTick\":";
        jsonValue(out, v->scaleBStartTick);
        out << ",\"scaleBTicks\":";
        jsonValue(out, v->scaleBTicks);
        out << ",\"textureStripSelectorA\":";
        jsonValue(out, v->textureStripSelectorA);
        out << ",\"textureStripSelectorB\":";
        jsonValue(out, v->textureStripSelectorB);
        out << ",\"motionFrameDelta\":";
        jsonValue(out, v->motionFrameDelta);
        out << ",\"eulerStartTick\":";
        jsonValue(out, v->eulerStartTick);
        out << ",\"eulerEndTick\":";
        jsonValue(out, v->eulerEndTick);
        out << ",\"fallbackRenderParam\":";
        jsonValue(out, v->fallbackRenderParam);
        out << ",\"positionStartTick\":";
        jsonValue(out, v->positionStartTick);
        out << ",\"positionEndTick\":";
        jsonValue(out, v->positionEndTick);
        out << ",\"preserved8e\":";
        jsonValue(out, v->preserved8e);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdHighShadowPayload>(&content))
    {
        out << "{\"kind\":\"highShadow\"";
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
        out << ",\"completionTick\":";
        jsonValue(out, v->completionTick);
        out << ",\"shadowPosition\":";
        jsonValue(out, v->shadowPosition);
        out << ",\"anchorNodes\":";
        jsonValue(out, v->anchorNodes);
        out << ",\"anchorPositions\":";
        jsonValue(out, v->anchorPositions);
        out << ",\"shadowMode\":";
        jsonValue(out, v->shadowMode);
        out << ",\"preserved46\":";
        jsonValue(out, v->preserved46);
        out << ",\"shadowScalar\":";
        jsonValue(out, v->shadowScalar);
        out << ",\"scaleFactors\":";
        jsonValue(out, v->scaleFactors);
        out << ",\"preserved58\":";
        jsonValue(out, v->preserved58);
        out << ",\"nodeEnableBits\":";
        jsonValue(out, v->nodeEnableBits);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPulPackPayload>(&content))
    {
        out << "{\"kind\":\"pulPack\"";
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
        out << ",\"pulseFlags\":";
        jsonValue(out, v->pulseFlags);
        out << ",\"preserved14\":";
        jsonValue(out, v->preserved14);
        out << ",\"outputChannelRaw\":";
        jsonValue(out, v->outputChannelRaw);
        out << ",\"sampleInterval\":";
        jsonValue(out, v->sampleInterval);
        out << ",\"prewarmSamples\":";
        jsonValue(out, v->prewarmSamples);
        out << ",\"endSample\":";
        jsonValue(out, v->endSample);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"pulseMode\":";
        jsonValue(out, v->pulseMode);
        out << ",\"packedArgumentRaw\":";
        jsonValue(out, v->packedArgumentRaw);
        out << ",\"preserved26\":";
        jsonValue(out, v->preserved26);
        out << ",\"curveDamping\":";
        jsonValue(out, v->curveDamping);
        out << ",\"curveFrequency\":";
        jsonValue(out, v->curveFrequency);
        out << ",\"initialAmplitude\":";
        jsonValue(out, v->initialAmplitude);
        out << ",\"initialVelocity\":";
        jsonValue(out, v->initialVelocity);
        out << ",\"timeStep\":";
        jsonValue(out, v->timeStep);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdScreenEffPayload>(&content))
    {
        out << "{\"kind\":\"screenEff\"";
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
        out << ",\"screenFlags\":";
        jsonValue(out, v->screenFlags);
        out << ",\"activationTick\":";
        jsonValue(out, v->activationTick);
        out << ",\"completionTick\":";
        jsonValue(out, v->completionTick);
        out << ",\"preserved18\":";
        jsonValue(out, v->preserved18);
        out << ",\"depthChangeStart\":";
        jsonValue(out, v->depthChangeStart);
        out << ",\"depthChangeEnd\":";
        jsonValue(out, v->depthChangeEnd);
        out << ",\"drawMode\":";
        jsonValue(out, v->drawMode);
        out << ",\"requestWordA\":";
        jsonValue(out, v->requestWordA);
        out << ",\"requestWordB\":";
        jsonValue(out, v->requestWordB);
        out << ",\"preserved26\":";
        jsonValue(out, v->preserved26);
        out << ",\"alphaFactor\":";
        jsonValue(out, v->alphaFactor);
        out << ",\"waveFrequency\":";
        jsonValue(out, v->waveFrequency);
        out << ",\"offsetX\":";
        jsonValue(out, v->offsetX);
        out << ",\"offsetY\":";
        jsonValue(out, v->offsetY);
        out << ",\"waveAmplitudeX\":";
        jsonValue(out, v->waveAmplitudeX);
        out << ",\"waveAmplitudeY\":";
        jsonValue(out, v->waveAmplitudeY);
        out << ",\"initialDepth\":";
        jsonValue(out, v->initialDepth);
        out << ",\"depthDelta\":";
        jsonValue(out, v->depthDelta);
        out << ",\"changedDepth\":";
        jsonValue(out, v->changedDepth);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdExtCharaPayload>(&content))
    {
        out << "{\"kind\":\"extChara\"";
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
        out << ",\"familyFlags\":";
        jsonValue(out, v->familyFlags);
        out << ",\"activationOrAction\":";
        jsonValue(out, v->activationOrAction);
        out << ",\"completionOrSecondaryKey\":";
        jsonValue(out, v->completionOrSecondaryKey);
        out << ",\"sinePhaseMultiplier\":";
        jsonValue(out, v->sinePhaseMultiplier);
        out << ",\"initialRenderScalar\":";
        jsonValue(out, v->initialRenderScalar);
        out << ",\"initialMode\":";
        jsonValue(out, v->initialMode);
        out << ",\"modeChangeTick\":";
        jsonValue(out, v->modeChangeTick);
        out << ",\"changedMode\":";
        jsonValue(out, v->changedMode);
        out << ",\"packedBitsShift11\":";
        jsonValue(out, v->packedBitsShift11);
        out << ",\"packedBitsShift8\":";
        jsonValue(out, v->packedBitsShift8);
        out << ",\"sineClampTick\":";
        jsonValue(out, v->sineClampTick);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdSysCamera2Payload>(&content))
    {
        out << "{\"kind\":\"sysCamera2\"";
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
        out << ",\"familyFlags\":";
        jsonValue(out, v->familyFlags);
        out << ",\"activationOrAction\":";
        jsonValue(out, v->activationOrAction);
        out << ",\"completionOrSecondaryKey\":";
        jsonValue(out, v->completionOrSecondaryKey);
        out << ",\"interpolationDuration\":";
        jsonValue(out, v->interpolationDuration);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"modeUnionScalars\":";
        jsonValue(out, v->modeUnionScalars);
        out << ",\"ownerNodeOrdinal\":";
        jsonValue(out, v->ownerNodeOrdinal);
        out << ",\"preserved66\":";
        jsonValue(out, v->preserved66);
        out << ",\"linkedNodeLocalOffset\":";
        jsonValue(out, v->linkedNodeLocalOffset);
        out << ",\"orbitAngularStep\":";
        jsonValue(out, v->orbitAngularStep);
        out << ",\"submode\":";
        jsonValue(out, v->submode);
        out << ",\"preserved7a\":";
        jsonValue(out, v->preserved7a);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdAllFadeOutPayload>(&content))
    {
        out << "{\"kind\":\"allFadeOut\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"firstTransitionTick\":";
        jsonValue(out, v->firstTransitionTick);
        out << ",\"secondTransitionTick\":";
        jsonValue(out, v->secondTransitionTick);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdSetPosFpPayload>(&content))
    {
        out << "{\"kind\":\"setPosFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"positionX\":";
        jsonValue(out, v->positionX);
        out << ",\"positionY\":";
        jsonValue(out, v->positionY);
        out << ",\"positionZ\":";
        jsonValue(out, v->positionZ);
        out << ",\"heightOrVerticalBase\":";
        jsonValue(out, v->heightOrVerticalBase);
        out << ",\"preserved20\":";
        jsonValue(out, v->preserved20);
        out << ",\"primaryEulerX\":";
        jsonValue(out, v->primaryEulerX);
        out << ",\"primaryEulerY\":";
        jsonValue(out, v->primaryEulerY);
        out << ",\"primaryEulerZ\":";
        jsonValue(out, v->primaryEulerZ);
        out << ",\"secondaryEulerX\":";
        jsonValue(out, v->secondaryEulerX);
        out << ",\"secondaryEulerY\":";
        jsonValue(out, v->secondaryEulerY);
        out << ",\"secondaryEulerZ\":";
        jsonValue(out, v->secondaryEulerZ);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdBoundFpPayload>(&content))
    {
        out << "{\"kind\":\"boundFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"phaseIncrementFactor\":";
        jsonValue(out, v->phaseIncrementFactor);
        out << ",\"sineAmplitude\":";
        jsonValue(out, v->sineAmplitude);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdSetAng1FpPayload>(&content))
    {
        out << "{\"kind\":\"setAng1Fp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"secondaryEulerTarget0\":";
        jsonValue(out, v->secondaryEulerTarget0);
        out << ",\"secondaryEulerTarget1\":";
        jsonValue(out, v->secondaryEulerTarget1);
        out << ",\"secondaryEulerTarget2\":";
        jsonValue(out, v->secondaryEulerTarget2);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdSetAng2FpPayload>(&content))
    {
        out << "{\"kind\":\"setAng2Fp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"secondaryEulerDelta0\":";
        jsonValue(out, v->secondaryEulerDelta0);
        out << ",\"secondaryEulerDelta1\":";
        jsonValue(out, v->secondaryEulerDelta1);
        out << ",\"secondaryEulerDelta2\":";
        jsonValue(out, v->secondaryEulerDelta2);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdInitPosFpPayload>(&content))
    {
        out << "{\"kind\":\"initPosFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"basePosition0\":";
        jsonValue(out, v->basePosition0);
        out << ",\"basePosition1\":";
        jsonValue(out, v->basePosition1);
        out << ",\"basePosition2\":";
        jsonValue(out, v->basePosition2);
        out << ",\"preserved1c\":";
        jsonValue(out, v->preserved1c);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPubAngFpPayload>(&content))
    {
        out << "{\"kind\":\"pubAngFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"primaryEulerDelta0\":";
        jsonValue(out, v->primaryEulerDelta0);
        out << ",\"primaryEulerDelta1\":";
        jsonValue(out, v->primaryEulerDelta1);
        out << ",\"primaryEulerDelta2\":";
        jsonValue(out, v->primaryEulerDelta2);
        out << ",\"preserved30\":";
        jsonValue(out, v->preserved30);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdAttackFpPayload>(&content))
    {
        out << "{\"kind\":\"attackFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"horizontalScaleFactor\":";
        jsonValue(out, v->horizontalScaleFactor);
        out << ",\"phaseDuration\":";
        jsonValue(out, v->phaseDuration);
        out << ",\"motionOrPhaseThreshold\":";
        jsonValue(out, v->motionOrPhaseThreshold);
        out << ",\"attackMode\":";
        jsonValue(out, v->attackMode);
        out << ",\"preserved1a\":";
        jsonValue(out, v->preserved1a);
        out << ",\"verticalOffset\":";
        jsonValue(out, v->verticalOffset);
        out << ",\"secondaryPhaseThreshold\":";
        jsonValue(out, v->secondaryPhaseThreshold);
        out << ",\"preserved22\":";
        jsonValue(out, v->preserved22);
        out << '}';
        return true;
    }
    return false;
}
} // namespace spice::stdfile::detail
