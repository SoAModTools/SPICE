#include "StdStructuredCodecSupport.h"

namespace spice::stdfile::detail
{
std::optional<StdEntryPayloadContent> parseStructured6(std::uint32_t key, const spice::root::EndianReader &r,
                                                       std::size_t offset, std::optional<StdReleaseProfile> profile)
{
    switch (key)
    {
    case 0x50008U: {
        StdDropFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.dropDuration, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.initialMotionArgument, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.landingMotionArgument, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved16, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50009U: {
        StdFloatFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.riseDuration, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved12, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x5000aU: {
        StdWaitFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x5000bU: {
        StdDamageFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.descentTicks, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.totalCycleTicks, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x5000cU: {
        StdMotPlayFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.motionMode, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.frameOrMotionArgument, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.motionArgumentC, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved16, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x5000dU: {
        StdInitDirFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x5000eU: {
        StdMovingFarAtcFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseTick_10, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseTick_12, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseTick_14, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseTick_16, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseTick_18, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseTick_1a, r, offset + 0x1aU, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseTick_1c, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseTick_1e, r, offset + 0x1eU, profile, ProfileFieldPolicy::Common);
        readValue(v.phaseTick_20, r, offset + 0x20U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved22, r, offset + 0x22U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x5000fU: {
        StdFadeFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.cleanupFlagsOrPreservedWord, r, offset + 0x6U, profile, ProfileFieldPolicy::FpCleanup);
        readValue(v.preserved08, r, offset + 0x8U, profile, ProfileFieldPolicy::Common);
        readValue(v.fadeDirectionMode, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.holdTicks, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.rampTicks, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved16, r, offset + 0x16U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50010U: {
        StdPartsBreakFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.modelNodeOrdinal, r, offset + 0x10U, profile, ProfileFieldPolicy::Common);
        readValue(v.delayTicks, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.radialSpeedX, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        readValue(v.radialSpeedY, r, offset + 0x18U, profile, ProfileFieldPolicy::Common);
        readValue(v.radialSpeedZ, r, offset + 0x1cU, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50011U: {
        StdDiePatternFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        readValue(v.delayTicks, r, offset + 0x12U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved14, r, offset + 0x14U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    case 0x50012U: {
        StdNomdamageFpPayload v;
        readValue(v.primaryActionKey, r, offset + 0x0U, profile, ProfileFieldPolicy::Common);
        readValue(v.routeScope, r, offset + 0x2U, profile, ProfileFieldPolicy::Common);
        readValue(v.secondaryActionKey, r, offset + 0x4U, profile, ProfileFieldPolicy::Common);
        readValue(v.preserved06, r, offset + 0x6U, profile, ProfileFieldPolicy::Common);
        return v;
    }
    default:
        return std::nullopt;
    }
}
std::optional<std::vector<std::uint8_t>> encodeStructured6(const StdEntryPayloadContent &content,
                                                           spice::root::Endian endian)
{
    if (const auto *v = std::get_if<StdDropFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x18U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->dropDuration);
        writeValue(w, v->initialMotionArgument);
        writeValue(w, v->landingMotionArgument);
        writeValue(w, v->preserved16);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdFloatFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x14U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->riseDuration);
        writeValue(w, v->preserved12);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdWaitFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x10U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdDamageFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x14U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->descentTicks);
        writeValue(w, v->totalCycleTicks);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdMotPlayFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x18U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->motionMode);
        writeValue(w, v->frameOrMotionArgument);
        writeValue(w, v->motionArgumentC);
        writeValue(w, v->preserved16);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdInitDirFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x10U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdMovingFarAtcFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x24U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->phaseTick_10);
        writeValue(w, v->phaseTick_12);
        writeValue(w, v->phaseTick_14);
        writeValue(w, v->phaseTick_16);
        writeValue(w, v->phaseTick_18);
        writeValue(w, v->phaseTick_1a);
        writeValue(w, v->phaseTick_1c);
        writeValue(w, v->phaseTick_1e);
        writeValue(w, v->phaseTick_20);
        writeValue(w, v->preserved22);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdFadeFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x18U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->cleanupFlagsOrPreservedWord);
        writeValue(w, v->preserved08);
        writeValue(w, v->fadeDirectionMode);
        writeValue(w, v->holdTicks);
        writeValue(w, v->rampTicks);
        writeValue(w, v->preserved16);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdPartsBreakFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x20U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->modelNodeOrdinal);
        writeValue(w, v->delayTicks);
        writeValue(w, v->radialSpeedX);
        writeValue(w, v->radialSpeedY);
        writeValue(w, v->radialSpeedZ);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdDiePatternFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x20U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        writeValue(w, v->delayTicks);
        writeValue(w, v->preserved14);
        return w.take_data();
    }
    if (const auto *v = std::get_if<StdNomdamageFpPayload>(&content))
    {
        spice::root::EndianWriter w(endian);
        w.reserve(0x10U);
        writeValue(w, v->primaryActionKey);
        writeValue(w, v->routeScope);
        writeValue(w, v->secondaryActionKey);
        writeValue(w, v->preserved06);
        return w.take_data();
    }
    return std::nullopt;
}
std::optional<StructuredPayloadInfo> infoStructured6(const StdEntryPayloadContent &content,
                                                     std::optional<StdReleaseProfile> profile)
{
    if (const auto *v = std::get_if<StdDropFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50008U, 0x18U, true, false, true};
    }
    if (const auto *v = std::get_if<StdFloatFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50009U, 0x14U, true, false, true};
    }
    if (const auto *v = std::get_if<StdWaitFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x5000aU, 0x10U, true, false, true};
    }
    if (const auto *v = std::get_if<StdDamageFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x5000bU, 0x14U, true, false, true};
    }
    if (const auto *v = std::get_if<StdMotPlayFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x5000cU, 0x18U, true, false, true};
    }
    if (const auto *v = std::get_if<StdInitDirFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x5000dU, 0x10U, true, false, true};
    }
    if (const auto *v = std::get_if<StdMovingFarAtcFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x5000eU, 0x24U, true, false, true};
    }
    if (const auto *v = std::get_if<StdFadeFpPayload>(&content))
    {
        return StructuredPayloadInfo{
            0x5000fU, 0x18U, true, true,
            validProfileField(v->cleanupFlagsOrPreservedWord, profile, ProfileFieldPolicy::FpCleanup)};
    }
    if (const auto *v = std::get_if<StdPartsBreakFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50010U, 0x20U, true, false, true};
    }
    if (const auto *v = std::get_if<StdDiePatternFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50011U, 0x20U, true, false, true};
    }
    if (const auto *v = std::get_if<StdNomdamageFpPayload>(&content))
    {
        return StructuredPayloadInfo{0x50012U, 0x10U, true, false, true};
    }
    return std::nullopt;
}
bool jsonStructured6(std::ostream &out, const StdEntryPayloadContent &content)
{
    if (const auto *v = std::get_if<StdDropFpPayload>(&content))
    {
        out << "{\"kind\":\"dropFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"dropDuration\":";
        jsonValue(out, v->dropDuration);
        out << ",\"initialMotionArgument\":";
        jsonValue(out, v->initialMotionArgument);
        out << ",\"landingMotionArgument\":";
        jsonValue(out, v->landingMotionArgument);
        out << ",\"preserved16\":";
        jsonValue(out, v->preserved16);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdFloatFpPayload>(&content))
    {
        out << "{\"kind\":\"floatFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"riseDuration\":";
        jsonValue(out, v->riseDuration);
        out << ",\"preserved12\":";
        jsonValue(out, v->preserved12);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdWaitFpPayload>(&content))
    {
        out << "{\"kind\":\"waitFp\"";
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
    if (const auto *v = std::get_if<StdDamageFpPayload>(&content))
    {
        out << "{\"kind\":\"damageFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"descentTicks\":";
        jsonValue(out, v->descentTicks);
        out << ",\"totalCycleTicks\":";
        jsonValue(out, v->totalCycleTicks);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdMotPlayFpPayload>(&content))
    {
        out << "{\"kind\":\"motPlayFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"motionMode\":";
        jsonValue(out, v->motionMode);
        out << ",\"frameOrMotionArgument\":";
        jsonValue(out, v->frameOrMotionArgument);
        out << ",\"motionArgumentC\":";
        jsonValue(out, v->motionArgumentC);
        out << ",\"preserved16\":";
        jsonValue(out, v->preserved16);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdInitDirFpPayload>(&content))
    {
        out << "{\"kind\":\"initDirFp\"";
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
    if (const auto *v = std::get_if<StdMovingFarAtcFpPayload>(&content))
    {
        out << "{\"kind\":\"movingFarAtcFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"phaseTick_10\":";
        jsonValue(out, v->phaseTick_10);
        out << ",\"phaseTick_12\":";
        jsonValue(out, v->phaseTick_12);
        out << ",\"phaseTick_14\":";
        jsonValue(out, v->phaseTick_14);
        out << ",\"phaseTick_16\":";
        jsonValue(out, v->phaseTick_16);
        out << ",\"phaseTick_18\":";
        jsonValue(out, v->phaseTick_18);
        out << ",\"phaseTick_1a\":";
        jsonValue(out, v->phaseTick_1a);
        out << ",\"phaseTick_1c\":";
        jsonValue(out, v->phaseTick_1c);
        out << ",\"phaseTick_1e\":";
        jsonValue(out, v->phaseTick_1e);
        out << ",\"phaseTick_20\":";
        jsonValue(out, v->phaseTick_20);
        out << ",\"preserved22\":";
        jsonValue(out, v->preserved22);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdFadeFpPayload>(&content))
    {
        out << "{\"kind\":\"fadeFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"cleanupFlagsOrPreservedWord\":";
        jsonValue(out, v->cleanupFlagsOrPreservedWord);
        out << ",\"preserved08\":";
        jsonValue(out, v->preserved08);
        out << ",\"fadeDirectionMode\":";
        jsonValue(out, v->fadeDirectionMode);
        out << ",\"holdTicks\":";
        jsonValue(out, v->holdTicks);
        out << ",\"rampTicks\":";
        jsonValue(out, v->rampTicks);
        out << ",\"preserved16\":";
        jsonValue(out, v->preserved16);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdPartsBreakFpPayload>(&content))
    {
        out << "{\"kind\":\"partsBreakFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"modelNodeOrdinal\":";
        jsonValue(out, v->modelNodeOrdinal);
        out << ",\"delayTicks\":";
        jsonValue(out, v->delayTicks);
        out << ",\"radialSpeedX\":";
        jsonValue(out, v->radialSpeedX);
        out << ",\"radialSpeedY\":";
        jsonValue(out, v->radialSpeedY);
        out << ",\"radialSpeedZ\":";
        jsonValue(out, v->radialSpeedZ);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdDiePatternFpPayload>(&content))
    {
        out << "{\"kind\":\"diePatternFp\"";
        out << ",\"primaryActionKey\":";
        jsonValue(out, v->primaryActionKey);
        out << ",\"routeScope\":";
        jsonValue(out, v->routeScope);
        out << ",\"secondaryActionKey\":";
        jsonValue(out, v->secondaryActionKey);
        out << ",\"preserved06\":";
        jsonValue(out, v->preserved06);
        out << ",\"delayTicks\":";
        jsonValue(out, v->delayTicks);
        out << ",\"preserved14\":";
        jsonValue(out, v->preserved14);
        out << '}';
        return true;
    }
    if (const auto *v = std::get_if<StdNomdamageFpPayload>(&content))
    {
        out << "{\"kind\":\"nomdamageFp\"";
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
    return false;
}
} // namespace spice::stdfile::detail
