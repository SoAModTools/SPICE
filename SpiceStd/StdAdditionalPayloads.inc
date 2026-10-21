// Source-layout contracts; no executable bytes or corpus records.
// Included by StdDocument.h inside spice::stdfile after the common payload types.
#pragma once

struct StdSelectorDurationEntry
{
    std::int16_t selectorValue{};
    std::int16_t durationTicks{};
    bool operator==(const StdSelectorDurationEntry &) const = default;
};

template <std::size_t Size> struct StdPreservedBytes
{
    std::array<std::uint8_t, Size> bytes{};
    bool operator==(const StdPreservedBytes &) const = default;
};

struct StdByteWithPreservedTail
{
    std::uint8_t value{};
    std::uint8_t preservedTail{};
    bool operator==(const StdByteWithPreservedTail &) const = default;
};

// The alternative describes the established source representation, not a locale
// carried in the semantic IR. Unqualified profiles retain the physical pair.
struct StdProfiledHalfword
{
    std::variant<StdPreservedBytes<2U>, StdByteWithPreservedTail, std::int16_t, std::uint16_t> value{};
    bool operator==(const StdProfiledHalfword &) const = default;
};

struct StdUpsmokePayload
{
    std::int16_t primaryActionKey{};               // +0x00, 0x2 bytes
    std::int16_t routeScope{};                     // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};             // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                   // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                    // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};           // +0x0c, 0x4 bytes
    std::uint32_t spriteFlags{};                   // +0x10, 0x4 bytes
    std::int16_t activationTick{};                 // +0x14, 0x2 bytes
    std::int16_t endTick{};                        // +0x16, 0x2 bytes
    std::int16_t fadeTicks{};                      // +0x18, 0x2 bytes
    std::int16_t anchorNodeRaw{};                  // +0x1a, 0x2 bytes
    std::array<StdFloat32, 3U> positionOrOffset{}; // +0x1c, 0xc bytes
    std::int16_t taskCount{};                      // +0x28, 0x2 bytes
    std::int16_t taskStaggerTicks{};               // +0x2a, 0x2 bytes
    StdFloat32 verticalAcceleration{};             // +0x2c, 0x4 bytes
    std::array<StdFloat32, 3U> velocityFactors{};  // +0x30, 0xc bytes
    StdFloat32 initialSize{};                      // +0x3c, 0x4 bytes
    StdFloat32 maximumSize{};                      // +0x40, 0x4 bytes
    StdFloat32 sizeDelta{};                        // +0x44, 0x4 bytes
    std::int16_t quadOrientation{};                // +0x48, 0x2 bytes
    std::int16_t initialAlpha{};                   // +0x4a, 0x2 bytes
    bool operator==(const StdUpsmokePayload &) const = default;
};

struct StdUpcirclePayload
{
    std::int16_t primaryActionKey{};               // +0x00, 0x2 bytes
    std::int16_t routeScope{};                     // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};             // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                   // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                    // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};           // +0x0c, 0x4 bytes
    std::uint32_t spriteFlags{};                   // +0x10, 0x4 bytes
    std::int16_t activationTick{};                 // +0x14, 0x2 bytes
    std::int16_t endTick{};                        // +0x16, 0x2 bytes
    std::int16_t fadeTicks{};                      // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};           // +0x1a, 0x2 bytes
    std::array<StdFloat32, 3U> positionOrOffset{}; // +0x1c, 0xc bytes
    std::int16_t taskCount{};                      // +0x28, 0x2 bytes
    std::int16_t taskStaggerTicks{};               // +0x2a, 0x2 bytes
    std::int16_t circlePointCount{};               // +0x2c, 0x2 bytes
    StdPreservedBytes<2U> preserved2e{};           // +0x2e, 0x2 bytes
    StdFloat32 verticalSpeed{};                    // +0x30, 0x4 bytes
    StdFloat32 angularDeltaDegrees{};              // +0x34, 0x4 bytes
    StdFloat32 verticalAcceleration{};             // +0x38, 0x4 bytes
    StdFloat32 quadSize{};                         // +0x3c, 0x4 bytes
    StdFloat32 circleRadius{};                     // +0x40, 0x4 bytes
    bool operator==(const StdUpcirclePayload &) const = default;
};

struct StdUpcircleexPayload
{
    std::int16_t primaryActionKey{};               // +0x00, 0x2 bytes
    std::int16_t routeScope{};                     // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};             // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                   // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                    // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};           // +0x0c, 0x4 bytes
    std::uint32_t spriteFlags{};                   // +0x10, 0x4 bytes
    std::int16_t activationTick{};                 // +0x14, 0x2 bytes
    std::int16_t endTick{};                        // +0x16, 0x2 bytes
    std::int16_t fadeTicks{};                      // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};           // +0x1a, 0x2 bytes
    std::array<StdFloat32, 3U> positionOrOffset{}; // +0x1c, 0xc bytes
    std::int16_t anchorNodeRaw{};                  // +0x28, 0x2 bytes
    std::int16_t taskCount{};                      // +0x2a, 0x2 bytes
    std::int16_t taskStaggerTicks{};               // +0x2c, 0x2 bytes
    std::int16_t circlePointCount{};               // +0x2e, 0x2 bytes
    StdFloat32 verticalSpeed{};                    // +0x30, 0x4 bytes
    StdFloat32 angularDeltaDegrees{};              // +0x34, 0x4 bytes
    StdFloat32 verticalAcceleration{};             // +0x38, 0x4 bytes
    StdFloat32 quadSize{};                         // +0x3c, 0x4 bytes
    StdFloat32 sizeDelta{};                        // +0x40, 0x4 bytes
    StdFloat32 circleRadius{};                     // +0x44, 0x4 bytes
    StdFloat32 radiusDelta{};                      // +0x48, 0x4 bytes
    std::array<StdFloat32, 3U> eulerDegrees{};     // +0x4c, 0xc bytes
    bool operator==(const StdUpcircleexPayload &) const = default;
};

struct StdPutmodelExPayload
{
    std::int16_t primaryActionKey{};                                   // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                         // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                 // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                       // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                                        // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                               // +0x0c, 0x4 bytes
    std::uint32_t modelFlags{};                                        // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                     // +0x14, 0x2 bytes
    std::int16_t fadeOutStart{};                                       // +0x16, 0x2 bytes
    std::int16_t fadeInStart{};                                        // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                                        // +0x1a, 0x2 bytes
    std::int16_t fadeOutTicks{};                                       // +0x1c, 0x2 bytes
    std::int16_t anchorNodeRaw{};                                      // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> initialPosition{};                      // +0x20, 0xc bytes
    std::array<StdFloat32, 3U> eulerDegrees{};                         // +0x2c, 0xc bytes
    std::array<StdSelectorDurationEntry, 64U> selectorDurationPairs{}; // +0x38, 0x100 bytes
    std::int16_t repeatFirst{};                                        // +0x138, 0x2 bytes
    std::int16_t repeatLast{};                                         // +0x13a, 0x2 bytes
    std::array<StdFloat32, 3U> positionDelta{};                        // +0x13c, 0xc bytes
    std::array<StdFloat32, 3U> eulerDeltaDegrees{};                    // +0x148, 0xc bytes
    std::array<StdFloat32, 3U> scaleDeltaA{};                          // +0x154, 0xc bytes
    std::int16_t scaleAStart{};                                        // +0x160, 0x2 bytes
    std::int16_t scaleATicks{};                                        // +0x162, 0x2 bytes
    std::array<StdFloat32, 3U> initialScale{};                         // +0x164, 0xc bytes
    std::array<StdFloat32, 3U> scaleDeltaB{};                          // +0x170, 0xc bytes
    std::int16_t scaleBStart{};                                        // +0x17c, 0x2 bytes
    std::int16_t scaleBTicks{};                                        // +0x17e, 0x2 bytes
    std::int16_t textureStripA{};                                      // +0x180, 0x2 bytes
    std::int16_t textureStripB{};                                      // +0x182, 0x2 bytes
    StdFloat32 motionFrameDelta{};                                     // +0x184, 0x4 bytes
    std::int16_t eulerStart{};                                         // +0x188, 0x2 bytes
    std::int16_t eulerEnd{};                                           // +0x18a, 0x2 bytes
    std::int16_t quadOrientation{};                                    // +0x18c, 0x2 bytes
    std::int16_t breakupTick{};                                        // +0x18e, 0x2 bytes
    std::array<StdFloat32, 3U> breakupVector{};                        // +0x190, 0xc bytes
    StdFloat32 breakupScalar{};                                        // +0x19c, 0x4 bytes
    std::int16_t breakupArgumentA{};                                   // +0x1a0, 0x2 bytes
    std::int16_t breakupArgumentB{};                                   // +0x1a2, 0x2 bytes
    std::int16_t positionStart{};                                      // +0x1a4, 0x2 bytes
    std::int16_t positionEnd{};                                        // +0x1a6, 0x2 bytes
    bool operator==(const StdPutmodelExPayload &) const = default;
};

struct StdPutitemPayload
{
    std::int16_t primaryActionKey{};             // +0x00, 0x2 bytes
    std::int16_t routeScope{};                   // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};           // +0x04, 0x2 bytes
    StdProfiledHalfword cleanupFlags{};          // +0x06, 0x2 bytes
    std::int32_t resourceKeyOrContextSelector{}; // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};         // +0x0c, 0x4 bytes
    std::uint32_t modelFlags{};                  // +0x10, 0x4 bytes
    std::uint16_t modelNodeOrdinal{};            // +0x14, 0x2 bytes
    StdPreservedBytes<2U> preserved16{};         // +0x16, 0x2 bytes
    std::array<StdFloat32, 3U> position{};       // +0x18, 0xc bytes
    std::array<StdFloat32, 3U> eulerDegrees{};   // +0x24, 0xc bytes
    bool operator==(const StdPutitemPayload &) const = default;
};

struct StdUpsmokeExPayload
{
    std::int16_t primaryActionKey{};                                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                      // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                                       // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                              // +0x0c, 0x4 bytes
    std::uint32_t smokeFlags{};                                       // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                    // +0x14, 0x2 bytes
    std::int16_t randomDelayDivisor{};                                // +0x16, 0x2 bytes
    std::int16_t endTick{};                                           // +0x18, 0x2 bytes
    std::int16_t fadeTicks{};                                         // +0x1a, 0x2 bytes
    std::int16_t copiesPerGroup{};                                    // +0x1c, 0x2 bytes
    std::int16_t staggerTicks{};                                      // +0x1e, 0x2 bytes
    StdFloat32 verticalAcceleration{};                                // +0x20, 0x4 bytes
    std::array<StdFloat32, 3U> velocity{};                            // +0x24, 0xc bytes
    std::array<StdFloat32, 3U> sizeControls{};                        // +0x30, 0xc bytes
    std::uint16_t quadOrientation{};                                  // +0x3c, 0x2 bytes
    std::array<StdSelectorDurationEntry, 64U> textureDurationPairs{}; // +0x3e, 0x100 bytes
    std::int16_t repeatFirst{};                                       // +0x13e, 0x2 bytes
    std::int16_t repeatLast{};                                        // +0x140, 0x2 bytes
    std::int16_t groupCount{};                                        // +0x142, 0x2 bytes
    StdFloat32 baseSpread{};                                          // +0x144, 0x4 bytes
    StdFloat32 baseHeight{};                                          // +0x148, 0x4 bytes
    StdFloat32 randomSpread{};                                        // +0x14c, 0x4 bytes
    StdFloat32 randomHeight{};                                        // +0x150, 0x4 bytes
    StdFloat32 radiusBoundA{};                                        // +0x154, 0x4 bytes
    StdFloat32 radiusBoundB{};                                        // +0x158, 0x4 bytes
    std::int16_t ignoredAlphaOnTracedPath{};                          // +0x15c, 0x2 bytes
    StdPreservedBytes<2U> preserved15e{};                             // +0x15e, 0x2 bytes
    std::array<StdFloat32, 3U> position{};                            // +0x160, 0xc bytes
    bool operator==(const StdUpsmokeExPayload &) const = default;
};

struct StdPolybordPayload
{
    std::int16_t primaryActionKey{};                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                      // +0x06, 0x2 bytes
    std::int32_t optionalResourceKey{};               // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};              // +0x0c, 0x4 bytes
    std::uint32_t trailFlags{};                       // +0x10, 0x4 bytes
    std::int16_t activationTick{};                    // +0x14, 0x2 bytes
    std::int16_t fadeStart{};                         // +0x16, 0x2 bytes
    std::int16_t fadeTicks{};                         // +0x18, 0x2 bytes
    std::int16_t historyPointCount{};                 // +0x1a, 0x2 bytes
    std::int16_t historySamplePeriod{};               // +0x1c, 0x2 bytes
    std::uint16_t anchorNode{};                       // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> firstEndpoint{};       // +0x20, 0xc bytes
    std::array<StdFloat32, 3U> secondEndpoint{};      // +0x2c, 0xc bytes
    std::array<StdFloat32, 3U> optionalCapPosition{}; // +0x38, 0xc bytes
    std::array<std::uint8_t, 4U> colorBytes{};        // +0x44, 0x4 bytes
    StdPreservedBytes<8U> preserved48{};              // +0x48, 0x8 bytes
    bool operator==(const StdPolybordPayload &) const = default;
};

struct StdStageFadePayload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{}; // +0x08, 0x8 bytes
    std::uint16_t firstStart{};          // +0x10, 0x2 bytes
    std::uint16_t firstDuration{};       // +0x12, 0x2 bytes
    std::uint16_t secondStart{};         // +0x14, 0x2 bytes
    std::uint16_t secondDuration{};      // +0x16, 0x2 bytes
    std::uint16_t thirdStart{};          // +0x18, 0x2 bytes
    std::uint16_t thirdDuration{};       // +0x1a, 0x2 bytes
    std::uint16_t fourthStart{};         // +0x1c, 0x2 bytes
    std::uint16_t fourthDuration{};      // +0x1e, 0x2 bytes
    std::uint16_t stageFadeFlags{};      // +0x20, 0x2 bytes
    StdPreservedBytes<6U> preserved22{}; // +0x22, 0x6 bytes
    bool operator==(const StdStageFadePayload &) const = default;
};

struct StdWeaponContPayload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{}; // +0x08, 0x8 bytes
    std::int16_t emissionStart{};        // +0x10, 0x2 bytes
    std::int16_t emissionEnd{};          // +0x12, 0x2 bytes
    std::int16_t emissionPeriod{};       // +0x14, 0x2 bytes
    std::int16_t childFadeTicks{};       // +0x16, 0x2 bytes
    std::int16_t motionBoundaryA{};      // +0x18, 0x2 bytes
    std::int16_t motionBoundaryB{};      // +0x1a, 0x2 bytes
    std::int16_t firstFadeStart{};       // +0x1c, 0x2 bytes
    std::int16_t firstFadeTicks{};       // +0x1e, 0x2 bytes
    std::int16_t secondFadeStart{};      // +0x20, 0x2 bytes
    std::int16_t secondFadeTicks{};      // +0x22, 0x2 bytes
    std::uint16_t weaponSelector{};      // +0x24, 0x2 bytes
    StdPreservedBytes<2U> preserved26{}; // +0x26, 0x2 bytes
    bool operator==(const StdWeaponContPayload &) const = default;
};

struct StdFadeModelPayload
{
    std::int16_t primaryActionKey{};                // +0x00, 0x2 bytes
    std::int16_t routeScope{};                      // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};              // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                    // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                     // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};            // +0x0c, 0x4 bytes
    std::uint32_t modelFlags{};                     // +0x10, 0x4 bytes
    std::int16_t activationTick{};                  // +0x14, 0x2 bytes
    std::int16_t fadeOutStart{};                    // +0x16, 0x2 bytes
    std::int16_t fadeInStart{};                     // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                     // +0x1a, 0x2 bytes
    std::int16_t fadeOutTicks{};                    // +0x1c, 0x2 bytes
    std::int16_t anchorNodeRaw{};                   // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> initialPosition{};   // +0x20, 0xc bytes
    std::array<StdFloat32, 3U> eulerDegrees{};      // +0x2c, 0xc bytes
    std::array<StdFloat32, 3U> positionDelta{};     // +0x38, 0xc bytes
    std::array<StdFloat32, 3U> eulerDeltaDegrees{}; // +0x44, 0xc bytes
    std::array<StdFloat32, 3U> scaleDeltaA{};       // +0x50, 0xc bytes
    std::int16_t scaleAStart{};                     // +0x5c, 0x2 bytes
    std::int16_t scaleATicks{};                     // +0x5e, 0x2 bytes
    std::array<StdFloat32, 3U> initialScale{};      // +0x60, 0xc bytes
    std::array<StdFloat32, 3U> scaleDeltaB{};       // +0x6c, 0xc bytes
    std::int16_t scaleBStart{};                     // +0x78, 0x2 bytes
    std::int16_t scaleBTicks{};                     // +0x7a, 0x2 bytes
    std::int16_t textureStripA{};                   // +0x7c, 0x2 bytes
    std::int16_t textureStripB{};                   // +0x7e, 0x2 bytes
    StdFloat32 motionFrameDelta{};                  // +0x80, 0x4 bytes
    std::int16_t eulerStart{};                      // +0x84, 0x2 bytes
    std::int16_t eulerEnd{};                        // +0x86, 0x2 bytes
    std::int16_t positionStart{};                   // +0x88, 0x2 bytes
    std::int16_t positionEnd{};                     // +0x8a, 0x2 bytes
    std::int16_t childEmissionPeriod{};             // +0x8c, 0x2 bytes
    std::int16_t childFadeTicks{};                  // +0x8e, 0x2 bytes
    bool operator==(const StdFadeModelPayload &) const = default;
};

struct StdTargetModelPayload
{
    std::int16_t primaryActionKey{};                     // +0x00, 0x2 bytes
    std::int16_t routeScope{};                           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                         // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                          // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                 // +0x0c, 0x4 bytes
    std::uint32_t modelFlags{};                          // +0x10, 0x4 bytes
    std::int16_t emissionStartTick{};                    // +0x14, 0x2 bytes
    std::int16_t emissionEndTick{};                      // +0x16, 0x2 bytes
    std::int16_t childFadeOutStart{};                    // +0x18, 0x2 bytes
    std::int16_t childFadeInTicks{};                     // +0x1a, 0x2 bytes
    std::int16_t childFadeOutTicks{};                    // +0x1c, 0x2 bytes
    std::int16_t anchorNodeRaw{};                        // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> anchorOffset{};           // +0x20, 0xc bytes
    StdPreservedBytes<12U> preserved2c{};                // +0x2c, 0xc bytes
    StdFloat32 targetDirectionSpeed{};                   // +0x38, 0x4 bytes
    std::array<StdFloat32, 3U> childEulerDeltaDegrees{}; // +0x3c, 0xc bytes
    std::array<StdFloat32, 3U> childScaleDelta{};        // +0x48, 0xc bytes
    std::int16_t childScaleStart{};                      // +0x54, 0x2 bytes
    std::int16_t childScaleTicks{};                      // +0x56, 0x2 bytes
    std::array<StdFloat32, 3U> childInitialScale{};      // +0x58, 0xc bytes
    std::int16_t firstChildTextureA{};                   // +0x64, 0x2 bytes
    std::int16_t firstChildTextureB{};                   // +0x66, 0x2 bytes
    StdFloat32 childMotionDelta{};                       // +0x68, 0x4 bytes
    std::int16_t childEulerStart{};                      // +0x6c, 0x2 bytes
    std::int16_t childEulerEnd{};                        // +0x6e, 0x2 bytes
    std::int16_t childPositionStart{};                   // +0x70, 0x2 bytes
    std::int16_t childPositionEnd{};                     // +0x72, 0x2 bytes
    std::int16_t emissionPeriod{};                       // +0x74, 0x2 bytes
    std::int16_t childEmissionPeriod{};                  // +0x76, 0x2 bytes
    std::int16_t childFadeTicks{};                       // +0x78, 0x2 bytes
    StdPreservedBytes<2U> preserved7a{};                 // +0x7a, 0x2 bytes
    bool operator==(const StdTargetModelPayload &) const = default;
};

struct StdTargetSprPayload
{
    std::int16_t primaryActionKey{};                                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                      // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                                       // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                              // +0x0c, 0x4 bytes
    std::uint32_t spriteFlags{};                                      // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                    // +0x14, 0x2 bytes
    std::int16_t emissionEnd{};                                       // +0x16, 0x2 bytes
    std::int16_t childFadeOutDelay{};                                 // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                                       // +0x1a, 0x2 bytes
    std::int16_t fadeOutTicks{};                                      // +0x1c, 0x2 bytes
    std::uint16_t anchorNode{};                                       // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> emitterPosition{};                     // +0x20, 0xc bytes
    StdFloat32 targetSpeed{};                                         // +0x2c, 0x4 bytes
    StdFloat32 sizeDelta{};                                           // +0x30, 0x4 bytes
    std::int16_t sizeStart{};                                         // +0x34, 0x2 bytes
    StdPreservedBytes<2U> preserved36{};                              // +0x36, 0x2 bytes
    StdFloat32 maximumSize{};                                         // +0x38, 0x4 bytes
    StdFloat32 initialSize{};                                         // +0x3c, 0x4 bytes
    std::int16_t movementStart{};                                     // +0x40, 0x2 bytes
    std::int16_t movementEnd{};                                       // +0x42, 0x2 bytes
    std::int16_t emissionPeriod{};                                    // +0x44, 0x2 bytes
    std::array<StdSelectorDurationEntry, 64U> textureDurationPairs{}; // +0x46, 0x100 bytes
    std::int16_t repeatFirst{};                                       // +0x146, 0x2 bytes
    std::int16_t repeatLast{};                                        // +0x148, 0x2 bytes
    StdPreservedBytes<2U> preserved14a{};                             // +0x14a, 0x2 bytes
    bool operator==(const StdTargetSprPayload &) const = default;
};

struct StdCharaColorPayload
{
    std::int16_t primaryActionKey{};           // +0x00, 0x2 bytes
    std::int16_t routeScope{};                 // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};         // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};               // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};       // +0x08, 0x8 bytes
    std::array<std::uint8_t, 4U> colorBytes{}; // +0x10, 0x4 bytes
    StdFloat32 initialColorScalar{};           // +0x14, 0x4 bytes
    StdFloat32 maximumColorScalar{};           // +0x18, 0x4 bytes
    StdFloat32 firstScalarDelta{};             // +0x1c, 0x4 bytes
    StdFloat32 secondScalarDelta{};            // +0x20, 0x4 bytes
    std::int16_t firstStartTick{};             // +0x24, 0x2 bytes
    std::int16_t firstEndTick{};               // +0x26, 0x2 bytes
    std::int16_t secondStartTick{};            // +0x28, 0x2 bytes
    std::int16_t secondEndTick{};              // +0x2a, 0x2 bytes
    bool operator==(const StdCharaColorPayload &) const = default;
};

struct StdPolywallPayload
{
    std::int16_t primaryActionKey{};                             // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                   // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                           // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                 // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                                  // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                         // +0x0c, 0x4 bytes
    std::uint32_t wallFlags{};                                   // +0x10, 0x4 bytes
    std::int16_t activationTick{};                               // +0x14, 0x2 bytes
    std::int16_t fadeOutStart{};                                 // +0x16, 0x2 bytes
    std::int16_t fadeInStart{};                                  // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                                  // +0x1a, 0x2 bytes
    std::int16_t fadeOutTicks{};                                 // +0x1c, 0x2 bytes
    StdPreservedBytes<2U> preserved1e{};                         // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> initialScale{};                   // +0x20, 0xc bytes
    std::array<StdFloat32, 3U> scaleDelta{};                     // +0x2c, 0xc bytes
    std::int16_t scaleStart{};                                   // +0x38, 0x2 bytes
    std::int16_t scaleTicks{};                                   // +0x3a, 0x2 bytes
    std::array<std::array<StdFloat32, 3U>, 4U> quadVertices{};   // +0x3c, 0x30 bytes
    std::array<std::array<std::uint8_t, 4U>, 4U> vertexColors{}; // +0x6c, 0x10 bytes
    std::int16_t textureDeltaU{};                                // +0x7c, 0x2 bytes
    std::int16_t textureDeltaV{};                                // +0x7e, 0x2 bytes
    std::uint32_t rendererBits{};                                // +0x80, 0x4 bytes
    bool operator==(const StdPolywallPayload &) const = default;
};

struct StdTexchangePayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};          // +0x06, 0x2 bytes
    std::int32_t resourceKey{};           // +0x08, 0x4 bytes
    StdPreservedBytes<32U> preserved0c{}; // +0x0c, 0x20 bytes
    bool operator==(const StdTexchangePayload &) const = default;
};

struct StdPutCopyModelPayload
{
    std::int16_t primaryActionKey{};                // +0x00, 0x2 bytes
    std::int16_t routeScope{};                      // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};              // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                    // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};            // +0x08, 0x8 bytes
    std::uint32_t copyFlags{};                      // +0x10, 0x4 bytes
    std::int16_t emissionStartTick{};               // +0x14, 0x2 bytes
    std::int16_t emissionEndTick{};                 // +0x16, 0x2 bytes
    std::int16_t fadeTicks{};                       // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};            // +0x1a, 0x2 bytes
    std::array<std::uint8_t, 4U> colorBytes{};      // +0x1c, 0x4 bytes
    std::array<StdFloat32, 3U> scaleMultipliers{};  // +0x20, 0xc bytes
    std::array<std::uint32_t, 8U> nodeEnableBits{}; // +0x2c, 0x20 bytes
    StdPreservedBytes<2U> preserved4c{};            // +0x4c, 0x2 bytes
    std::int16_t emissionPeriod{};                  // +0x4e, 0x2 bytes
    StdFloat32 renderEffectOperand{};               // +0x50, 0x4 bytes
    std::int16_t holdTicks{};                       // +0x54, 0x2 bytes
    StdPreservedBytes<2U> preserved56{};            // +0x56, 0x2 bytes
    bool operator==(const StdPutCopyModelPayload &) const = default;
};

struct StdSmokePayload
{
    std::int16_t primaryActionKey{};                                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                      // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                                       // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                              // +0x0c, 0x4 bytes
    std::uint32_t smokeFlags{};                                       // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                    // +0x14, 0x2 bytes
    std::int16_t endTick{};                                           // +0x16, 0x2 bytes
    std::int16_t fadeTicks{};                                         // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};                              // +0x1a, 0x2 bytes
    std::array<StdFloat32, 3U> position{};                            // +0x1c, 0xc bytes
    std::int16_t anchorNode{};                                        // +0x28, 0x2 bytes
    std::int16_t taskCount{};                                         // +0x2a, 0x2 bytes
    std::int16_t staggerTicks{};                                      // +0x2c, 0x2 bytes
    std::int16_t circlePointCount{};                                  // +0x2e, 0x2 bytes
    StdFloat32 verticalSpeed{};                                       // +0x30, 0x4 bytes
    StdFloat32 angularDelta{};                                        // +0x34, 0x4 bytes
    StdFloat32 verticalAcceleration{};                                // +0x38, 0x4 bytes
    StdFloat32 initialSize{};                                         // +0x3c, 0x4 bytes
    StdFloat32 sizeDelta{};                                           // +0x40, 0x4 bytes
    StdFloat32 circleRadius{};                                        // +0x44, 0x4 bytes
    StdFloat32 radiusDelta{};                                         // +0x48, 0x4 bytes
    std::array<StdFloat32, 3U> eulerDegrees{};                        // +0x4c, 0xc bytes
    std::array<StdSelectorDurationEntry, 64U> textureDurationPairs{}; // +0x58, 0x100 bytes
    std::int16_t repeatFirst{};                                       // +0x158, 0x2 bytes
    std::int16_t repeatLast{};                                        // +0x15a, 0x2 bytes
    bool operator==(const StdSmokePayload &) const = default;
};

struct StdTexscreenPayload
{
    std::int16_t primaryActionKey{};                                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                      // +0x06, 0x2 bytes
    std::int32_t optionalResourceKey{};                               // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                              // +0x0c, 0x4 bytes
    std::uint32_t screenFlags{};                                      // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                    // +0x14, 0x2 bytes
    std::int16_t fadeOutStart{};                                      // +0x16, 0x2 bytes
    std::int16_t fadeInStart{};                                       // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                                       // +0x1a, 0x2 bytes
    std::int16_t fadeOutTicks{};                                      // +0x1c, 0x2 bytes
    std::array<StdSelectorDurationEntry, 64U> textureDurationPairs{}; // +0x1e, 0x100 bytes
    std::int16_t repeatFirst{};                                       // +0x11e, 0x2 bytes
    std::int16_t repeatLast{};                                        // +0x120, 0x2 bytes
    std::array<std::uint8_t, 3U> colorBytesBGR{};                     // +0x122, 0x3 bytes
    StdPreservedBytes<3U> preserved125{};                             // +0x125, 0x3 bytes
    bool operator==(const StdTexscreenPayload &) const = default;
};

struct StdThunderPayload
{
    std::int16_t primaryActionKey{};                                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                      // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                                       // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                              // +0x0c, 0x4 bytes
    std::uint32_t thunderFlags{};                                     // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                    // +0x14, 0x2 bytes
    std::int16_t fadeOutStart{};                                      // +0x16, 0x2 bytes
    std::int16_t fadeInStart{};                                       // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                                       // +0x1a, 0x2 bytes
    std::int16_t fadeOutTicks{};                                      // +0x1c, 0x2 bytes
    std::array<StdSelectorDurationEntry, 64U> textureDurationPairs{}; // +0x1e, 0x100 bytes
    std::int16_t repeatFirst{};                                       // +0x11e, 0x2 bytes
    std::int16_t repeatLast{};                                        // +0x120, 0x2 bytes
    std::uint16_t anchorNode{};                                       // +0x122, 0x2 bytes
    StdPreservedBytes<4U> preserved124{};                             // +0x124, 0x4 bytes
    std::array<StdFloat32, 3U> firstEndpoint{};                       // +0x128, 0xc bytes
    std::array<StdFloat32, 3U> secondEndpoint{};                      // +0x134, 0xc bytes
    StdFloat32 curveAmplitude{};                                      // +0x140, 0x4 bytes
    StdPreservedBytes<2U> preserved144{};                             // +0x144, 0x2 bytes
    std::int16_t segmentPointCount{};                                 // +0x146, 0x2 bytes
    std::uint16_t segmentPhaseDegrees{};                              // +0x148, 0x2 bytes
    StdPreservedBytes<2U> preserved14a{};                             // +0x14a, 0x2 bytes
    StdFloat32 waveAmplitude{};                                       // +0x14c, 0x4 bytes
    std::uint32_t segmentFlags{};                                     // +0x150, 0x4 bytes
    StdPreservedBytes<4U> preserved154{};                             // +0x154, 0x4 bytes
    StdFloat32 drawScalarA{};                                         // +0x158, 0x4 bytes
    StdFloat32 drawScalarB{};                                         // +0x15c, 0x4 bytes
    std::array<StdFloat32, 3U> endpointDelta{};                       // +0x160, 0xc bytes
    std::int16_t movementStart{};                                     // +0x16c, 0x2 bytes
    std::int16_t movementEnd{};                                       // +0x16e, 0x2 bytes
    std::int16_t phaseDeltaDegrees{};                                 // +0x170, 0x2 bytes
    StdPreservedBytes<2U> preserved172{};                             // +0x172, 0x2 bytes
    bool operator==(const StdThunderPayload &) const = default;
};

struct StdStageLightPayload
{
    std::int16_t primaryActionKey{};           // +0x00, 0x2 bytes
    std::int16_t routeScope{};                 // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};         // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};               // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{};      // +0x08, 0xc bytes
    std::int16_t activationTick{};             // +0x14, 0x2 bytes
    std::int16_t returnStart{};                // +0x16, 0x2 bytes
    std::int16_t firstRampTicks{};             // +0x18, 0x2 bytes
    std::int16_t returnRampTicks{};            // +0x1a, 0x2 bytes
    std::int16_t runtimeLightSlot{};           // +0x1c, 0x2 bytes
    StdPreservedBytes<2U> preserved1e{};       // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> lightVectorA{}; // +0x20, 0xc bytes
    std::array<StdFloat32, 3U> lightVectorB{}; // +0x2c, 0xc bytes
    std::int16_t waveStart{};                  // +0x38, 0x2 bytes
    std::int16_t waveEnd{};                    // +0x3a, 0x2 bytes
    StdFloat32 waveAmplitude{};                // +0x3c, 0x4 bytes
    std::int16_t waveFrequencyDegrees{};       // +0x40, 0x2 bytes
    std::int16_t initialWavePhaseDegrees{};    // +0x42, 0x2 bytes
    std::int16_t rowPulsePeriod{};             // +0x44, 0x2 bytes
    StdPreservedBytes<42U> preserved46{};      // +0x46, 0x2a bytes
    bool operator==(const StdStageLightPayload &) const = default;
};

struct StdMotionCameraPayload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    std::int32_t resourceKey{};          // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{}; // +0x0c, 0x4 bytes
    std::uint32_t cameraFlags{};         // +0x10, 0x4 bytes
    std::int16_t activationTick{};       // +0x14, 0x2 bytes
    std::int16_t completionTick{};       // +0x16, 0x2 bytes
    std::int16_t anchorMode{};           // +0x18, 0x2 bytes
    std::int16_t motionPairCount{};      // +0x1a, 0x2 bytes
    bool operator==(const StdMotionCameraPayload &) const = default;
};

struct StdCharaFadePayload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{}; // +0x08, 0x8 bytes
    std::int16_t firstRampStart{};       // +0x10, 0x2 bytes
    std::int16_t firstRampTicks{};       // +0x12, 0x2 bytes
    std::int16_t secondRampStart{};      // +0x14, 0x2 bytes
    std::int16_t secondRampTicks{};      // +0x16, 0x2 bytes
    std::int16_t targetSelectionMode{};  // +0x18, 0x2 bytes
    std::int16_t selectionArgumentA{};   // +0x1a, 0x2 bytes
    std::int16_t selectionArgumentB{};   // +0x1c, 0x2 bytes
    std::uint16_t fadeFlags{};           // +0x1e, 0x2 bytes
    bool operator==(const StdCharaFadePayload &) const = default;
};

struct StdRanbuHaichiPayload
{
    std::int16_t primaryActionKey{};             // +0x00, 0x2 bytes
    std::int16_t routeScope{};                   // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};           // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                 // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};         // +0x08, 0x8 bytes
    std::int16_t applyTick{};                    // +0x10, 0x2 bytes
    std::int16_t restoreTick{};                  // +0x12, 0x2 bytes
    std::array<StdFloat32, 3U> ownerPosition{};  // +0x14, 0xc bytes
    StdFloat32 ownerYawDegrees{};                // +0x20, 0x4 bytes
    std::array<StdFloat32, 3U> targetPosition{}; // +0x24, 0xc bytes
    StdFloat32 targetYawDegrees{};               // +0x30, 0x4 bytes
    bool operator==(const StdRanbuHaichiPayload &) const = default;
};

struct StdStageColorPayload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{}; // +0x08, 0x8 bytes
    std::int16_t firstRampStart{};       // +0x10, 0x2 bytes
    std::int16_t firstRampTicks{};       // +0x12, 0x2 bytes
    std::int16_t secondRampStart{};      // +0x14, 0x2 bytes
    std::int16_t secondRampTicks{};      // +0x16, 0x2 bytes
    StdFloat32 targetScalar{};           // +0x18, 0x4 bytes
    bool operator==(const StdStageColorPayload &) const = default;
};

struct StdAllhitPayload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{}; // +0x08, 0x8 bytes
    std::int16_t activationTick{};       // +0x10, 0x2 bytes
    StdPreservedBytes<2U> preserved12{}; // +0x12, 0x2 bytes
    std::uint32_t hitControlBits{};      // +0x14, 0x4 bytes
    StdFloat32 radiusDeltaPerTick{};     // +0x18, 0x4 bytes
    bool operator==(const StdAllhitPayload &) const = default;
};

struct StdDraqmaHandPayload
{
    std::int16_t primaryActionKey{};               // +0x00, 0x2 bytes
    std::int16_t routeScope{};                     // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};             // +0x04, 0x2 bytes
    StdProfiledHalfword cleanupFlags{};            // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};           // +0x08, 0x8 bytes
    std::uint32_t renderFlags{};                   // +0x10, 0x4 bytes
    std::int16_t activationTick{};                 // +0x14, 0x2 bytes
    std::int16_t anchorNode{};                     // +0x16, 0x2 bytes
    StdPreservedBytes<4U> preserved18{};           // +0x18, 0x4 bytes
    std::array<StdFloat32, 3U> initialPosition{};  // +0x1c, 0xc bytes
    std::array<StdFloat32, 3U> eulerDegrees{};     // +0x28, 0xc bytes
    std::array<StdFloat32, 3U> positionStep{};     // +0x34, 0xc bytes
    std::array<StdFloat32, 3U> eulerStepDegrees{}; // +0x40, 0xc bytes
    std::int16_t eulerStart{};                     // +0x4c, 0x2 bytes
    std::int16_t eulerEnd{};                       // +0x4e, 0x2 bytes
    std::int16_t returnThresholdTick{};            // +0x50, 0x2 bytes
    std::int16_t ownerFlagMode{};                  // +0x52, 0x2 bytes
    std::int16_t childEmissionPeriod{};            // +0x54, 0x2 bytes
    std::int16_t childFadeTicks{};                 // +0x56, 0x2 bytes
    bool operator==(const StdDraqmaHandPayload &) const = default;
};

struct StdCharaBreakPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    std::uint32_t breakFlags{};           // +0x10, 0x4 bytes
    std::int16_t fadeStartTick{};         // +0x14, 0x2 bytes
    std::int16_t fadeEndTick{};           // +0x16, 0x2 bytes
    StdPreservedBytes<18U> preserved18{}; // +0x18, 0x12 bytes
    std::int16_t cleanupTick{};           // +0x2a, 0x2 bytes
    StdPreservedBytes<8U> preserved2c{};  // +0x2c, 0x8 bytes
    bool operator==(const StdCharaBreakPayload &) const = default;
};

struct StdCharashadowPayload
{
    std::int16_t primaryActionKey{};                        // +0x00, 0x2 bytes
    std::int16_t routeScope{};                              // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                      // +0x04, 0x2 bytes
    StdPreservedBytes<2U> preserved06{};                    // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                             // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                    // +0x0c, 0x4 bytes
    std::uint32_t anchorFlags{};                            // +0x10, 0x4 bytes
    std::array<std::int16_t, 3U> anchorNodes{};             // +0x14, 0x6 bytes
    StdPreservedBytes<2U> preserved1a{};                    // +0x1a, 0x2 bytes
    std::array<std::array<StdFloat32, 3U>, 3U> positions{}; // +0x1c, 0x24 bytes
    std::int16_t shadowMode{};                              // +0x40, 0x2 bytes
    StdPreservedBytes<2U> preserved42{};                    // +0x42, 0x2 bytes
    StdFloat32 initialScalar{};                             // +0x44, 0x4 bytes
    std::array<StdFloat32, 3U> scaleOrLengthFactors{};      // +0x48, 0xc bytes
    bool operator==(const StdCharashadowPayload &) const = default;
};

struct StdRangehitPayload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{}; // +0x08, 0x8 bytes
    std::uint32_t hitFlags{};            // +0x10, 0x4 bytes
    std::int16_t firstTriggerTick{};     // +0x14, 0x2 bytes
    std::int16_t hitTick{};              // +0x16, 0x2 bytes
    std::int16_t effectArgumentA{};      // +0x18, 0x2 bytes
    std::int16_t effectArgumentB{};      // +0x1a, 0x2 bytes
    StdPreservedBytes<4U> preserved1c{}; // +0x1c, 0x4 bytes
    std::int16_t gridWidthRaw{};         // +0x20, 0x2 bytes
    std::int16_t gridDepthRaw{};         // +0x22, 0x2 bytes
    StdPreservedBytes<4U> preserved24{}; // +0x24, 0x4 bytes
    bool operator==(const StdRangehitPayload &) const = default;
};

struct StdPauseRangePayload
{
    std::int16_t primaryActionKey{};                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                      // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{};             // +0x08, 0xc bytes
    std::int16_t targetActionId{};                    // +0x14, 0x2 bytes
    std::int16_t randomDelayDivisor{};                // +0x16, 0x2 bytes
    std::int16_t baseTriggerTick{};                   // +0x18, 0x2 bytes
    std::int16_t gridWidthRaw{};                      // +0x1a, 0x2 bytes
    std::int16_t gridDepthRaw{};                      // +0x1c, 0x2 bytes
    StdPreservedBytes<2U> preserved1e{};              // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> selectionGridOrigin{}; // +0x20, 0xc bytes
    bool operator==(const StdPauseRangePayload &) const = default;
};

struct StdCharaPressPayload
{
    std::int16_t primaryActionKey{};                 // +0x00, 0x2 bytes
    std::int16_t routeScope{};                       // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};               // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                     // +0x06, 0x2 bytes
    StdPreservedBytes<16U> preserved08{};            // +0x08, 0x10 bytes
    std::int16_t scaleStart{};                       // +0x18, 0x2 bytes
    std::int16_t scaleRampTicks{};                   // +0x1a, 0x2 bytes
    std::int16_t curveStart{};                       // +0x1c, 0x2 bytes
    std::int16_t targetBitSetTick{};                 // +0x1e, 0x2 bytes
    std::int16_t targetBitClearTick{};               // +0x20, 0x2 bytes
    StdPreservedBytes<2U> preserved22{};             // +0x22, 0x2 bytes
    std::array<StdFloat32, 3U> targetScaleFactors{}; // +0x24, 0xc bytes
    StdFloat32 curveDamping{};                       // +0x30, 0x4 bytes
    StdFloat32 curveFrequency{};                     // +0x34, 0x4 bytes
    StdFloat32 curveDisplacement{};                  // +0x38, 0x4 bytes
    StdPreservedBytes<8U> preserved3c{};             // +0x3c, 0x8 bytes
    bool operator==(const StdCharaPressPayload &) const = default;
};

struct StdModelBindPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};          // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};  // +0x08, 0x8 bytes
    std::uint32_t anchorFlags{};          // +0x10, 0x4 bytes
    StdPreservedBytes<4U> preserved14{};  // +0x14, 0x4 bytes
    std::int16_t bindStartTick{};         // +0x18, 0x2 bytes
    std::int16_t bindEndTick{};           // +0x1a, 0x2 bytes
    std::int16_t anchorNodeRaw{};         // +0x1c, 0x2 bytes
    StdPreservedBytes<14U> preserved1e{}; // +0x1e, 0xe bytes
    bool operator==(const StdModelBindPayload &) const = default;
};

struct StdUpsmokeSpPayload
{
    std::int16_t primaryActionKey{};                                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                      // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                                       // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                              // +0x0c, 0x4 bytes
    std::uint32_t smokeFlags{};                                       // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                    // +0x14, 0x2 bytes
    std::int16_t randomDelayDivisor{};                                // +0x16, 0x2 bytes
    std::int16_t endTick{};                                           // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                                       // +0x1a, 0x2 bytes
    std::int16_t fadeTicks{};                                         // +0x1c, 0x2 bytes
    std::int16_t copiesPerGroup{};                                    // +0x1e, 0x2 bytes
    std::int16_t staggerTicks{};                                      // +0x20, 0x2 bytes
    StdPreservedBytes<2U> preserved22{};                              // +0x22, 0x2 bytes
    StdFloat32 verticalAcceleration{};                                // +0x24, 0x4 bytes
    std::array<StdFloat32, 3U> velocity{};                            // +0x28, 0xc bytes
    std::array<StdFloat32, 3U> sizeControls{};                        // +0x34, 0xc bytes
    std::uint16_t quadOrientation{};                                  // +0x40, 0x2 bytes
    std::array<StdSelectorDurationEntry, 64U> textureDurationPairs{}; // +0x42, 0x100 bytes
    std::int16_t repeatFirst{};                                       // +0x142, 0x2 bytes
    std::int16_t repeatLast{};                                        // +0x144, 0x2 bytes
    std::int16_t groupCount{};                                        // +0x146, 0x2 bytes
    StdFloat32 baseSpread{};                                          // +0x148, 0x4 bytes
    StdFloat32 baseHeight{};                                          // +0x14c, 0x4 bytes
    StdFloat32 randomSpread{};                                        // +0x150, 0x4 bytes
    StdFloat32 randomHeight{};                                        // +0x154, 0x4 bytes
    StdFloat32 radiusBoundA{};                                        // +0x158, 0x4 bytes
    StdFloat32 radiusBoundB{};                                        // +0x15c, 0x4 bytes
    std::int16_t initialAlpha{};                                      // +0x160, 0x2 bytes
    StdPreservedBytes<2U> preserved162{};                             // +0x162, 0x2 bytes
    std::array<StdFloat32, 3U> position{};                            // +0x164, 0xc bytes
    StdFloat32 verticalWaveAmplitude{};                               // +0x170, 0x4 bytes
    StdFloat32 verticalWaveFrequency{};                               // +0x174, 0x4 bytes
    bool operator==(const StdUpsmokeSpPayload &) const = default;
};

struct StdScreenshotPayload
{
    std::int16_t primaryActionKey{};           // +0x00, 0x2 bytes
    std::int16_t routeScope{};                 // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};         // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};               // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};       // +0x0c, 0x4 bytes
    std::uint32_t motionFlags{};               // +0x10, 0x4 bytes
    std::int16_t captureTick{};                // +0x14, 0x2 bytes
    std::int16_t fadeStart{};                  // +0x16, 0x2 bytes
    StdPreservedBytes<2U> preserved18{};       // +0x18, 0x2 bytes
    std::int16_t fadeTicks{};                  // +0x1a, 0x2 bytes
    std::int16_t captureReleaseTick{};         // +0x1c, 0x2 bytes
    StdPreservedBytes<2U> preserved1e{};       // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> eulerDegrees{}; // +0x20, 0xc bytes
    StdFloat32 initialMotionFrame{};           // +0x2c, 0x4 bytes
    bool operator==(const StdScreenshotPayload &) const = default;
};

struct StdConeColisionPayload
{
    std::int16_t primaryActionKey{};         // +0x00, 0x2 bytes
    std::int16_t routeScope{};               // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};       // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};             // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};     // +0x08, 0x8 bytes
    std::uint32_t anchorFlags{};             // +0x10, 0x4 bytes
    std::int16_t activationTick{};           // +0x14, 0x2 bytes
    std::int16_t movementEndTick{};          // +0x16, 0x2 bytes
    std::uint16_t anchorNode{};              // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};     // +0x1a, 0x2 bytes
    std::array<StdFloat32, 3U> coneOrigin{}; // +0x1c, 0xc bytes
    StdFloat32 edgeSpeed{};                  // +0x28, 0x4 bytes
    std::uint32_t hitFlags{};                // +0x2c, 0x4 bytes
    StdFloat32 spreadAngle{};                // +0x30, 0x4 bytes
    bool operator==(const StdConeColisionPayload &) const = default;
};

struct StdParticleSprPayload
{
    std::int16_t primaryActionKey{};       // +0x00, 0x2 bytes
    std::int16_t routeScope{};             // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};     // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};           // +0x06, 0x2 bytes
    std::int32_t resourceKey{};            // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};   // +0x0c, 0x4 bytes
    std::uint32_t particleFlags{};         // +0x10, 0x4 bytes
    std::int16_t activationTick{};         // +0x14, 0x2 bytes
    std::int16_t endTick{};                // +0x16, 0x2 bytes
    std::int16_t fadeOutTicks{};           // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};            // +0x1a, 0x2 bytes
    StdFloat32 initialSize{};              // +0x1c, 0x4 bytes
    StdFloat32 maximumSize{};              // +0x20, 0x4 bytes
    StdFloat32 sizeDelta{};                // +0x24, 0x4 bytes
    std::uint16_t anchorNode{};            // +0x28, 0x2 bytes
    StdPreservedBytes<260U> preserved2a{}; // +0x2a, 0x104 bytes
    std::int16_t particleCount{};          // +0x12e, 0x2 bytes
    StdFloat32 randomRadius{};             // +0x130, 0x4 bytes
    StdFloat32 baseHeight{};               // +0x134, 0x4 bytes
    StdFloat32 randomHeight{};             // +0x138, 0x4 bytes
    StdPreservedBytes<8U> preserved13c{};  // +0x13c, 0x8 bytes
    std::int16_t initialAlpha{};           // +0x144, 0x2 bytes
    StdPreservedBytes<2U> preserved146{};  // +0x146, 0x2 bytes
    StdFloat32 baseX{};                    // +0x148, 0x4 bytes
    StdPreservedBytes<4U> preserved14c{};  // +0x14c, 0x4 bytes
    StdFloat32 baseZ{};                    // +0x150, 0x4 bytes
    StdFloat32 waveAmplitude{};            // +0x154, 0x4 bytes
    StdFloat32 waveFrequency{};            // +0x158, 0x4 bytes
    bool operator==(const StdParticleSprPayload &) const = default;
};

struct StdZoomScreenPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<50U> preserved06{}; // +0x06, 0x32 bytes
    bool operator==(const StdZoomScreenPayload &) const = default;
};

struct StdDebugFramePayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<18U> preserved06{}; // +0x06, 0x12 bytes
    bool operator==(const StdDebugFramePayload &) const = default;
};

struct StdRangeFadePayload
{
    std::int16_t primaryActionKey{};       // +0x00, 0x2 bytes
    std::int16_t routeScope{};             // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};     // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};           // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};   // +0x08, 0x8 bytes
    std::uint32_t selectionFlags{};        // +0x10, 0x4 bytes
    std::int16_t firstRampStart{};         // +0x14, 0x2 bytes
    std::int16_t firstRampTicks{};         // +0x16, 0x2 bytes
    std::int16_t secondRampStart{};        // +0x18, 0x2 bytes
    std::int16_t secondRampTicks{};        // +0x1a, 0x2 bytes
    std::int16_t rangeSelectionMode{};     // +0x1c, 0x2 bytes
    std::int16_t rangeSelectionArgument{}; // +0x1e, 0x2 bytes
    StdPreservedBytes<8U> preserved20{};   // +0x20, 0x8 bytes
    bool operator==(const StdRangeFadePayload &) const = default;
};

struct StdOffsetMovePayload
{
    std::int16_t primaryActionKey{};               // +0x00, 0x2 bytes
    std::int16_t routeScope{};                     // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};             // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                   // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{};          // +0x08, 0xc bytes
    std::int16_t applyTick{};                      // +0x14, 0x2 bytes
    std::int16_t restoreTick{};                    // +0x16, 0x2 bytes
    std::array<StdFloat32, 3U> relativePosition{}; // +0x18, 0xc bytes
    StdPreservedBytes<12U> preserved24{};          // +0x24, 0xc bytes
    bool operator==(const StdOffsetMovePayload &) const = default;
};

struct StdTexscreenexPayload
{
    std::int16_t primaryActionKey{};                                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                      // +0x06, 0x2 bytes
    std::int32_t optionalResourceKey{};                               // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                              // +0x0c, 0x4 bytes
    std::uint32_t screenFlags{};                                      // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                    // +0x14, 0x2 bytes
    std::int16_t fadeOutStart{};                                      // +0x16, 0x2 bytes
    std::int16_t fadeInStart{};                                       // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                                       // +0x1a, 0x2 bytes
    std::int16_t fadeOutTicks{};                                      // +0x1c, 0x2 bytes
    std::array<StdSelectorDurationEntry, 64U> textureDurationPairs{}; // +0x1e, 0x100 bytes
    std::int16_t repeatFirst{};                                       // +0x11e, 0x2 bytes
    std::int16_t repeatLast{};                                        // +0x120, 0x2 bytes
    std::int16_t textureDeltaU{};                                     // +0x122, 0x2 bytes
    std::int16_t textureDeltaV{};                                     // +0x124, 0x2 bytes
    std::array<std::uint8_t, 3U> colorBytesBGR{};                     // +0x126, 0x3 bytes
    StdPreservedBytes<3U> preserved129{};                             // +0x129, 0x3 bytes
    bool operator==(const StdTexscreenexPayload &) const = default;
};

struct StdMagicHaichiPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};          // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{}; // +0x08, 0xc bytes
    std::uint32_t placementFlags{};       // +0x14, 0x4 bytes
    std::int16_t applyTick{};             // +0x18, 0x2 bytes
    std::int16_t restoreTick{};           // +0x1a, 0x2 bytes
    StdFloat32 placementRadius{};         // +0x1c, 0x4 bytes
    StdFloat32 initialAngleDegrees{};     // +0x20, 0x4 bytes
    std::int8_t angularDivisor{};         // +0x24, 0x1 bytes
    StdPreservedBytes<3U> preserved25{};  // +0x25, 0x3 bytes
    bool operator==(const StdMagicHaichiPayload &) const = default;
};

struct StdDragonmovePayload
{
    std::int16_t primaryActionKey{};                                 // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                       // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                               // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{};                            // +0x06, 0xa bytes
    std::int16_t placementMode{};                                    // +0x10, 0x2 bytes
    std::uint16_t placementCount{};                                  // +0x12, 0x2 bytes
    std::array<std::array<StdFloat32, 3U>, 4U> placementPositions{}; // +0x14, 0x30 bytes
    std::array<StdFloat32, 4U> placementAngles{};                    // +0x44, 0x10 bytes
    bool operator==(const StdDragonmovePayload &) const = default;
};

struct StdCameraEffectPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};          // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{}; // +0x08, 0xc bytes
    std::uint32_t offsetAxisFlags{};      // +0x14, 0x4 bytes
    std::int16_t activationTick{};        // +0x18, 0x2 bytes
    std::int16_t completionTick{};        // +0x1a, 0x2 bytes
    StdFloat32 curveDamping{};            // +0x1c, 0x4 bytes
    StdFloat32 curveFrequency{};          // +0x20, 0x4 bytes
    StdFloat32 initialDisplacement{};     // +0x24, 0x4 bytes
    StdPreservedBytes<8U> preserved28{};  // +0x28, 0x8 bytes
    bool operator==(const StdCameraEffectPayload &) const = default;
};

struct StdMotionBindPayload
{
    std::int16_t primaryActionKey{};            // +0x00, 0x2 bytes
    std::int16_t routeScope{};                  // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};          // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                 // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};        // +0x0c, 0x4 bytes
    std::uint32_t motionFlags{};                // +0x10, 0x4 bytes
    StdPreservedBytes<4U> preserved14{};        // +0x14, 0x4 bytes
    std::array<StdFloat32, 3U> boundPosition{}; // +0x18, 0xc bytes
    StdFloat32 motionFrameDelta{};              // +0x24, 0x4 bytes
    std::int16_t bindStartTick{};               // +0x28, 0x2 bytes
    std::int16_t bindEndTick{};                 // +0x2a, 0x2 bytes
    bool operator==(const StdMotionBindPayload &) const = default;
};

struct StdMotionPause2Payload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    std::int32_t resourceKey{};          // +0x08, 0x4 bytes
    StdPreservedBytes<8U> preserved0c{}; // +0x0c, 0x8 bytes
    std::int16_t pauseStartTick{};       // +0x14, 0x2 bytes
    std::int16_t pauseEndTick{};         // +0x16, 0x2 bytes
    bool operator==(const StdMotionPause2Payload &) const = default;
};

struct StdScreenBullerPayload
{
    std::int16_t primaryActionKey{};           // +0x00, 0x2 bytes
    std::int16_t routeScope{};                 // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};         // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};               // +0x06, 0x2 bytes
    std::int32_t optionalResourceKey{};        // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};       // +0x0c, 0x4 bytes
    std::uint32_t screenFlags{};               // +0x10, 0x4 bytes
    StdPreservedBytes<4U> preserved14{};       // +0x14, 0x4 bytes
    std::int16_t captureTick{};                // +0x18, 0x2 bytes
    std::int16_t alphaRampStart{};             // +0x1a, 0x2 bytes
    StdPreservedBytes<2U> preserved1c{};       // +0x1c, 0x2 bytes
    std::int16_t captureReleaseTick{};         // +0x1e, 0x2 bytes
    StdFloat32 screenScaleDeltaX{};            // +0x20, 0x4 bytes
    StdFloat32 screenScaleDeltaY{};            // +0x24, 0x4 bytes
    StdFloat32 alphaDelta{};                   // +0x28, 0x4 bytes
    StdFloat32 initialAlpha{};                 // +0x2c, 0x4 bytes
    std::array<StdFloat32, 3U> eulerDegrees{}; // +0x30, 0xc bytes
    bool operator==(const StdScreenBullerPayload &) const = default;
};

struct StdTexcopymodelPayload
{
    std::int16_t primaryActionKey{};                // +0x00, 0x2 bytes
    std::int16_t routeScope{};                      // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};              // +0x04, 0x2 bytes
    StdPreservedBytes<2U> preserved06{};            // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                     // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};            // +0x0c, 0x4 bytes
    std::uint32_t copyFlags{};                      // +0x10, 0x4 bytes
    std::int16_t activationTick{};                  // +0x14, 0x2 bytes
    StdPreservedBytes<6U> preserved16{};            // +0x16, 0x6 bytes
    std::uint8_t targetScalarByte{};                // +0x1c, 0x1 bytes
    StdPreservedBytes<15U> preserved1d{};           // +0x1d, 0xf bytes
    std::array<std::uint32_t, 8U> nodeEnableBits{}; // +0x2c, 0x20 bytes
    StdPreservedBytes<2U> preserved4c{};            // +0x4c, 0x2 bytes
    std::int16_t rampTicks{};                       // +0x4e, 0x2 bytes
    StdPreservedBytes<8U> preserved50{};            // +0x50, 0x8 bytes
    bool operator==(const StdTexcopymodelPayload &) const = default;
};

struct StdEnvtexfadePayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<14U> preserved06{}; // +0x06, 0xe bytes
    std::int16_t activationTick{};        // +0x14, 0x2 bytes
    StdPreservedBytes<2U> preserved16{};  // +0x16, 0x2 bytes
    std::int16_t rampTicks{};             // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};  // +0x1a, 0x2 bytes
    std::uint8_t targetAlpha{};           // +0x1c, 0x1 bytes
    StdPreservedBytes<3U> preserved1d{};  // +0x1d, 0x3 bytes
    bool operator==(const StdEnvtexfadePayload &) const = default;
};

struct StdMotionBindPlusPayload
{
    std::int16_t primaryActionKey{};            // +0x00, 0x2 bytes
    std::int16_t routeScope{};                  // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};          // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                 // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};        // +0x0c, 0x4 bytes
    std::uint32_t motionFlags{};                // +0x10, 0x4 bytes
    StdPreservedBytes<4U> preserved14{};        // +0x14, 0x4 bytes
    std::uint16_t combatantSlotRaw{};           // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};        // +0x1a, 0x2 bytes
    std::array<StdFloat32, 3U> boundPosition{}; // +0x1c, 0xc bytes
    std::array<StdFloat32, 3U> eulerDegrees{};  // +0x28, 0xc bytes
    StdFloat32 motionFrameDelta{};              // +0x34, 0x4 bytes
    std::int16_t bindStartTick{};               // +0x38, 0x2 bytes
    std::int16_t bindEndTick{};                 // +0x3a, 0x2 bytes
    bool operator==(const StdMotionBindPlusPayload &) const = default;
};

struct StdCharaUvPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};          // +0x06, 0x2 bytes
    StdPreservedBytes<16U> preserved08{}; // +0x08, 0x10 bytes
    std::int16_t modelNodeOrdinal{};      // +0x18, 0x2 bytes
    std::int16_t textureStripSelectorA{}; // +0x1a, 0x2 bytes
    std::int16_t textureStripSelectorB{}; // +0x1c, 0x2 bytes
    StdPreservedBytes<2U> preserved1e{};  // +0x1e, 0x2 bytes
    bool operator==(const StdCharaUvPayload &) const = default;
};

struct StdPutmodelSpPayload
{
    std::int16_t primaryActionKey{};                                   // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                         // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                 // +0x04, 0x2 bytes
    StdPreservedBytes<2U> preserved06{};                               // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                                        // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                               // +0x0c, 0x4 bytes
    std::uint32_t modelFlags{};                                        // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                     // +0x14, 0x2 bytes
    std::int16_t fadeOutStart{};                                       // +0x16, 0x2 bytes
    std::int16_t fadeInStart{};                                        // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                                        // +0x1a, 0x2 bytes
    std::int16_t fadeOutTicks{};                                       // +0x1c, 0x2 bytes
    std::int16_t anchorNodeRaw{};                                      // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> initialPosition{};                      // +0x20, 0xc bytes
    std::array<StdFloat32, 3U> eulerDegrees{};                         // +0x2c, 0xc bytes
    std::array<StdSelectorDurationEntry, 64U> selectorDurationPairs{}; // +0x38, 0x100 bytes
    std::int16_t repeatFirst{};                                        // +0x138, 0x2 bytes
    std::int16_t repeatLast{};                                         // +0x13a, 0x2 bytes
    std::array<StdFloat32, 3U> positionDelta{};                        // +0x13c, 0xc bytes
    std::array<StdFloat32, 3U> eulerDeltaDegrees{};                    // +0x148, 0xc bytes
    std::array<StdFloat32, 3U> scaleDeltaA{};                          // +0x154, 0xc bytes
    std::int16_t scaleAStart{};                                        // +0x160, 0x2 bytes
    std::int16_t scaleATicks{};                                        // +0x162, 0x2 bytes
    std::array<StdFloat32, 3U> initialScale{};                         // +0x164, 0xc bytes
    std::array<StdFloat32, 3U> scaleDeltaB{};                          // +0x170, 0xc bytes
    std::int16_t scaleBStart{};                                        // +0x17c, 0x2 bytes
    std::int16_t scaleBTicks{};                                        // +0x17e, 0x2 bytes
    std::int16_t textureStripA{};                                      // +0x180, 0x2 bytes
    std::int16_t textureStripB{};                                      // +0x182, 0x2 bytes
    StdFloat32 motionFrameDelta{};                                     // +0x184, 0x4 bytes
    std::int16_t eulerStart{};                                         // +0x188, 0x2 bytes
    std::int16_t eulerEnd{};                                           // +0x18a, 0x2 bytes
    std::int16_t quadOrientation{};                                    // +0x18c, 0x2 bytes
    std::int16_t positionStart{};                                      // +0x18e, 0x2 bytes
    std::int16_t positionEnd{};                                        // +0x190, 0x2 bytes
    StdPreservedBytes<2U> preserved192{};                              // +0x192, 0x2 bytes
    bool operator==(const StdPutmodelSpPayload &) const = default;
};

struct StdCallCharaPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};          // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{}; // +0x08, 0xc bytes
    std::int16_t activationTick{};        // +0x14, 0x2 bytes
    std::int16_t modelVariant{};          // +0x16, 0x2 bytes
    std::int16_t characterModelId{};      // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};  // +0x1a, 0x2 bytes
    bool operator==(const StdCallCharaPayload &) const = default;
};

struct StdUpsmokeDxPayload
{
    std::int16_t primaryActionKey{};                                  // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                        // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                                // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                      // +0x06, 0x2 bytes
    std::int32_t resourceKey{};                                       // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                              // +0x0c, 0x4 bytes
    std::uint32_t smokeFlags{};                                       // +0x10, 0x4 bytes
    std::int16_t activationTick{};                                    // +0x14, 0x2 bytes
    std::int16_t randomDelayDivisor{};                                // +0x16, 0x2 bytes
    std::int16_t endTick{};                                           // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                                       // +0x1a, 0x2 bytes
    std::int16_t fadeTicks{};                                         // +0x1c, 0x2 bytes
    std::int16_t copiesPerGroup{};                                    // +0x1e, 0x2 bytes
    std::int16_t staggerTicks{};                                      // +0x20, 0x2 bytes
    StdPreservedBytes<2U> preserved22{};                              // +0x22, 0x2 bytes
    StdFloat32 verticalAcceleration{};                                // +0x24, 0x4 bytes
    std::array<StdFloat32, 3U> velocity{};                            // +0x28, 0xc bytes
    std::array<StdFloat32, 3U> sizeControls{};                        // +0x34, 0xc bytes
    StdProfiledHalfword quadOrientation{};                            // +0x40, 0x2 bytes
    std::array<StdSelectorDurationEntry, 64U> textureDurationPairs{}; // +0x42, 0x100 bytes
    std::int16_t repeatFirst{};                                       // +0x142, 0x2 bytes
    std::int16_t repeatLast{};                                        // +0x144, 0x2 bytes
    std::int16_t groupCount{};                                        // +0x146, 0x2 bytes
    StdFloat32 baseSpread{};                                          // +0x148, 0x4 bytes
    StdFloat32 baseHeight{};                                          // +0x14c, 0x4 bytes
    StdFloat32 randomSpread{};                                        // +0x150, 0x4 bytes
    StdFloat32 randomHeight{};                                        // +0x154, 0x4 bytes
    StdFloat32 radiusBoundA{};                                        // +0x158, 0x4 bytes
    StdFloat32 radiusBoundB{};                                        // +0x15c, 0x4 bytes
    std::int16_t initialAlpha{};                                      // +0x160, 0x2 bytes
    StdPreservedBytes<2U> preserved162{};                             // +0x162, 0x2 bytes
    std::array<StdFloat32, 3U> position{};                            // +0x164, 0xc bytes
    StdFloat32 verticalWaveAmplitude{};                               // +0x170, 0x4 bytes
    StdFloat32 verticalWaveFrequency{};                               // +0x174, 0x4 bytes
    std::array<StdFloat32, 3U> eulerDegrees{};                        // +0x178, 0xc bytes
    std::uint16_t anchorNode{};                                       // +0x184, 0x2 bytes
    StdPreservedBytes<2U> preserved186{};                             // +0x186, 0x2 bytes
    bool operator==(const StdUpsmokeDxPayload &) const = default;
};

struct StdGattaiHaichiPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};          // +0x06, 0x2 bytes
    StdPreservedBytes<76U> preserved08{}; // +0x08, 0x4c bytes
    std::int16_t targetActionId{};        // +0x54, 0x2 bytes
    StdPreservedBytes<6U> preserved56{};  // +0x56, 0x6 bytes
    std::int16_t secondaryActionKey5c{};  // +0x5c, 0x2 bytes
    StdPreservedBytes<6U> preserved5e{};  // +0x5e, 0x6 bytes
    std::int16_t applyTick{};             // +0x64, 0x2 bytes
    std::int16_t restoreTick{};           // +0x66, 0x2 bytes
    bool operator==(const StdGattaiHaichiPayload &) const = default;
};

struct StdPartsSwitchPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};          // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{}; // +0x08, 0xc bytes
    std::int16_t disableTick{};           // +0x14, 0x2 bytes
    std::int16_t restoreTick{};           // +0x16, 0x2 bytes
    std::int16_t modelNodeOrdinal{};      // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};  // +0x1a, 0x2 bytes
    bool operator==(const StdPartsSwitchPayload &) const = default;
};

struct StdCrewWazaPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<14U> preserved06{}; // +0x06, 0xe bytes
    std::int16_t activationDelay{};       // +0x14, 0x2 bytes
    StdPreservedBytes<34U> preserved16{}; // +0x16, 0x22 bytes
    bool operator==(const StdCrewWazaPayload &) const = default;
};

struct StdMagicHaichi2Payload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};          // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{}; // +0x08, 0xc bytes
    std::uint32_t placementFlags{};       // +0x14, 0x4 bytes
    std::int16_t applyTick{};             // +0x18, 0x2 bytes
    std::int16_t restoreTick{};           // +0x1a, 0x2 bytes
    StdFloat32 placementRadius{};         // +0x1c, 0x4 bytes
    StdFloat32 initialAngleDegrees{};     // +0x20, 0x4 bytes
    StdPreservedBytes<4U> preserved24{};  // +0x24, 0x4 bytes
    bool operator==(const StdMagicHaichi2Payload &) const = default;
};

struct StdSetPauseExPayload
{
    std::int16_t primaryActionKey{};                     // +0x00, 0x2 bytes
    std::int16_t routeScope{};                           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                         // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{};                // +0x08, 0xc bytes
    std::array<std::int16_t, 10U> targetActionIds{};     // +0x14, 0x14 bytes
    std::array<std::int16_t, 10U> secondaryActionKeys{}; // +0x28, 0x14 bytes
    std::array<std::int16_t, 10U> triggerTicks{};        // +0x3c, 0x14 bytes
    bool operator==(const StdSetPauseExPayload &) const = default;
};

struct StdStageLight2Payload
{
    std::int16_t primaryActionKey{};                            // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                  // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                          // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                // +0x06, 0x2 bytes
    StdPreservedBytes<12U> preserved08{};                       // +0x08, 0xc bytes
    std::int16_t activationTick{};                              // +0x14, 0x2 bytes
    std::array<std::int16_t, 3U> transitionTicks{};             // +0x16, 0x6 bytes
    std::int16_t initialRampTicks{};                            // +0x1c, 0x2 bytes
    std::array<std::int16_t, 3U> transitionRampTicks{};         // +0x1e, 0x6 bytes
    std::int16_t runtimeLightSlot{};                            // +0x24, 0x2 bytes
    StdPreservedBytes<2U> preserved26{};                        // +0x26, 0x2 bytes
    std::array<std::array<StdFloat32, 3U>, 3U> lightVectorsA{}; // +0x28, 0x24 bytes
    std::array<std::array<StdFloat32, 3U>, 3U> lightVectorsB{}; // +0x4c, 0x24 bytes
    std::array<std::int16_t, 3U> waveStartTicks{};              // +0x70, 0x6 bytes
    std::array<std::int16_t, 3U> waveEndTicks{};                // +0x76, 0x6 bytes
    std::array<StdFloat32, 3U> waveAmplitudes{};                // +0x7c, 0xc bytes
    std::array<std::int16_t, 3U> waveFrequencyDegrees{};        // +0x88, 0x6 bytes
    std::array<std::int16_t, 3U> initialWavePhaseDegrees{};     // +0x8e, 0x6 bytes
    std::array<std::int16_t, 3U> rowPulsePeriods{};             // +0x94, 0x6 bytes
    std::int16_t phaseCount{};                                  // +0x9a, 0x2 bytes
    bool operator==(const StdStageLight2Payload &) const = default;
};

struct StdDuplimotionPayload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    std::int32_t resourceKey{};          // +0x08, 0x4 bytes
    StdPreservedBytes<8U> preserved0c{}; // +0x0c, 0x8 bytes
    std::int16_t activationTick{};       // +0x14, 0x2 bytes
    StdPreservedBytes<6U> preserved16{}; // +0x16, 0x6 bytes
    bool operator==(const StdDuplimotionPayload &) const = default;
};

struct StdPutModelMinusPayload
{
    std::int16_t primaryActionKey{};                       // +0x00, 0x2 bytes
    std::int16_t routeScope{};                             // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                     // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                           // +0x06, 0x2 bytes
    std::uint32_t resourceKey{};                           // +0x08, 0x4 bytes
    StdPreservedBytes<4U> preserved0c{};                   // +0x0c, 0x4 bytes
    std::uint32_t modelFlags{};                            // +0x10, 0x4 bytes
    std::int16_t activationTick{};                         // +0x14, 0x2 bytes
    std::int16_t fadeOutStartTick{};                       // +0x16, 0x2 bytes
    std::int16_t fadeInStartTick{};                        // +0x18, 0x2 bytes
    std::int16_t fadeInTicks{};                            // +0x1a, 0x2 bytes
    std::int16_t fadeOutTicks{};                           // +0x1c, 0x2 bytes
    std::int16_t anchorNodeRaw{};                          // +0x1e, 0x2 bytes
    std::array<StdFloat32, 3U> initialPosition{};          // +0x20, 0xc bytes
    std::array<StdFloat32, 3U> initialEulerDegrees{};      // +0x2c, 0xc bytes
    std::array<StdFloat32, 3U> positionDeltaPerTick{};     // +0x38, 0xc bytes
    std::array<StdFloat32, 3U> eulerDeltaDegreesPerTick{}; // +0x44, 0xc bytes
    std::array<StdFloat32, 3U> scaleDeltaA{};              // +0x50, 0xc bytes
    std::int16_t scaleAStartTick{};                        // +0x5c, 0x2 bytes
    std::int16_t scaleATicks{};                            // +0x5e, 0x2 bytes
    std::array<StdFloat32, 3U> initialScale{};             // +0x60, 0xc bytes
    std::array<StdFloat32, 3U> scaleDeltaB{};              // +0x6c, 0xc bytes
    std::int16_t scaleBStartTick{};                        // +0x78, 0x2 bytes
    std::int16_t scaleBTicks{};                            // +0x7a, 0x2 bytes
    std::int16_t textureStripSelectorA{};                  // +0x7c, 0x2 bytes
    std::int16_t textureStripSelectorB{};                  // +0x7e, 0x2 bytes
    StdFloat32 motionFrameDelta{};                         // +0x80, 0x4 bytes
    std::int16_t eulerStartTick{};                         // +0x84, 0x2 bytes
    std::int16_t eulerEndTick{};                           // +0x86, 0x2 bytes
    std::int16_t fallbackRenderParam{};                    // +0x88, 0x2 bytes
    std::int16_t positionStartTick{};                      // +0x8a, 0x2 bytes
    std::int16_t positionEndTick{};                        // +0x8c, 0x2 bytes
    StdPreservedBytes<2U> preserved8e{};                   // +0x8e, 0x2 bytes
    bool operator==(const StdPutModelMinusPayload &) const = default;
};

struct StdHighShadowPayload
{
    std::int16_t primaryActionKey{};                              // +0x00, 0x2 bytes
    std::int16_t routeScope{};                                    // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                            // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                                  // +0x06, 0x2 bytes
    StdPreservedBytes<16U> preserved08{};                         // +0x08, 0x10 bytes
    std::int16_t activationTick{};                                // +0x18, 0x2 bytes
    std::int16_t completionTick{};                                // +0x1a, 0x2 bytes
    std::array<StdFloat32, 3U> shadowPosition{};                  // +0x1c, 0xc bytes
    std::array<std::int16_t, 2U> anchorNodes{};                   // +0x28, 0x4 bytes
    std::array<std::array<StdFloat32, 3U>, 2U> anchorPositions{}; // +0x2c, 0x18 bytes
    std::int16_t shadowMode{};                                    // +0x44, 0x2 bytes
    StdPreservedBytes<2U> preserved46{};                          // +0x46, 0x2 bytes
    StdFloat32 shadowScalar{};                                    // +0x48, 0x4 bytes
    std::array<StdFloat32, 3U> scaleFactors{};                    // +0x4c, 0xc bytes
    StdPreservedBytes<20U> preserved58{};                         // +0x58, 0x14 bytes
    std::array<std::uint32_t, 15U> nodeEnableBits{};              // +0x6c, 0x3c bytes
    bool operator==(const StdHighShadowPayload &) const = default;
};

struct StdPulPackPayload
{
    std::int16_t primaryActionKey{};         // +0x00, 0x2 bytes
    std::int16_t routeScope{};               // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};       // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};             // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};     // +0x08, 0x8 bytes
    std::uint32_t pulseFlags{};              // +0x10, 0x4 bytes
    StdPreservedBytes<4U> preserved14{};     // +0x14, 0x4 bytes
    std::int16_t outputChannelRaw{};         // +0x18, 0x2 bytes
    std::int16_t sampleInterval{};           // +0x1a, 0x2 bytes
    std::int16_t prewarmSamples{};           // +0x1c, 0x2 bytes
    std::int16_t endSample{};                // +0x1e, 0x2 bytes
    std::int16_t activationTick{};           // +0x20, 0x2 bytes
    std::int16_t pulseMode{};                // +0x22, 0x2 bytes
    StdProfiledHalfword packedArgumentRaw{}; // +0x24, 0x2 bytes
    StdPreservedBytes<2U> preserved26{};     // +0x26, 0x2 bytes
    StdFloat32 curveDamping{};               // +0x28, 0x4 bytes
    StdFloat32 curveFrequency{};             // +0x2c, 0x4 bytes
    StdFloat32 initialAmplitude{};           // +0x30, 0x4 bytes
    StdFloat32 initialVelocity{};            // +0x34, 0x4 bytes
    StdFloat32 timeStep{};                   // +0x38, 0x4 bytes
    bool operator==(const StdPulPackPayload &) const = default;
};

struct StdScreenEffPayload
{
    std::int16_t primaryActionKey{};     // +0x00, 0x2 bytes
    std::int16_t routeScope{};           // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};   // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};         // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{}; // +0x08, 0x8 bytes
    std::uint32_t screenFlags{};         // +0x10, 0x4 bytes
    std::int16_t activationTick{};       // +0x14, 0x2 bytes
    std::int16_t completionTick{};       // +0x16, 0x2 bytes
    StdPreservedBytes<4U> preserved18{}; // +0x18, 0x4 bytes
    std::int16_t depthChangeStart{};     // +0x1c, 0x2 bytes
    std::int16_t depthChangeEnd{};       // +0x1e, 0x2 bytes
    std::int16_t drawMode{};             // +0x20, 0x2 bytes
    std::int16_t requestWordA{};         // +0x22, 0x2 bytes
    std::int16_t requestWordB{};         // +0x24, 0x2 bytes
    StdPreservedBytes<2U> preserved26{}; // +0x26, 0x2 bytes
    StdFloat32 alphaFactor{};            // +0x28, 0x4 bytes
    StdFloat32 waveFrequency{};          // +0x2c, 0x4 bytes
    std::int16_t offsetX{};              // +0x30, 0x2 bytes
    std::int16_t offsetY{};              // +0x32, 0x2 bytes
    std::int16_t waveAmplitudeX{};       // +0x34, 0x2 bytes
    std::int16_t waveAmplitudeY{};       // +0x36, 0x2 bytes
    StdFloat32 initialDepth{};           // +0x38, 0x4 bytes
    StdFloat32 depthDelta{};             // +0x3c, 0x4 bytes
    StdFloat32 changedDepth{};           // +0x40, 0x4 bytes
    bool operator==(const StdScreenEffPayload &) const = default;
};

struct StdExtCharaPayload
{
    std::int16_t primaryActionKey{};         // +0x00, 0x2 bytes
    std::int16_t routeScope{};               // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};       // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};             // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};     // +0x08, 0x8 bytes
    std::uint32_t familyFlags{};             // +0x10, 0x4 bytes
    std::int16_t activationOrAction{};       // +0x14, 0x2 bytes
    std::int16_t completionOrSecondaryKey{}; // +0x16, 0x2 bytes
    StdFloat32 sinePhaseMultiplier{};        // +0x18, 0x4 bytes
    StdFloat32 initialRenderScalar{};        // +0x1c, 0x4 bytes
    StdProfiledHalfword initialMode{};       // +0x20, 0x2 bytes
    std::int16_t modeChangeTick{};           // +0x22, 0x2 bytes
    StdProfiledHalfword changedMode{};       // +0x24, 0x2 bytes
    std::int16_t packedBitsShift11{};        // +0x26, 0x2 bytes
    std::int16_t packedBitsShift8{};         // +0x28, 0x2 bytes
    std::int16_t sineClampTick{};            // +0x2a, 0x2 bytes
    bool operator==(const StdExtCharaPayload &) const = default;
};

struct StdSysCamera2Payload
{
    std::int16_t primaryActionKey{};                    // +0x00, 0x2 bytes
    std::int16_t routeScope{};                          // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                  // +0x04, 0x2 bytes
    std::uint16_t commonFlags{};                        // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};                // +0x08, 0x8 bytes
    std::uint32_t familyFlags{};                        // +0x10, 0x4 bytes
    std::int16_t activationOrAction{};                  // +0x14, 0x2 bytes
    std::int16_t completionOrSecondaryKey{};            // +0x16, 0x2 bytes
    std::int16_t interpolationDuration{};               // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};                // +0x1a, 0x2 bytes
    std::array<StdFloat32, 18U> modeUnionScalars{};     // +0x1c, 0x48 bytes
    std::int16_t ownerNodeOrdinal{};                    // +0x64, 0x2 bytes
    StdPreservedBytes<2U> preserved66{};                // +0x66, 0x2 bytes
    std::array<StdFloat32, 3U> linkedNodeLocalOffset{}; // +0x68, 0xc bytes
    StdFloat32 orbitAngularStep{};                      // +0x74, 0x4 bytes
    std::int16_t submode{};                             // +0x78, 0x2 bytes
    StdPreservedBytes<2U> preserved7a{};                // +0x7a, 0x2 bytes
    bool operator==(const StdSysCamera2Payload &) const = default;
};

struct StdAllFadeOutPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<14U> preserved06{}; // +0x06, 0xe bytes
    std::int16_t firstTransitionTick{};   // +0x14, 0x2 bytes
    std::int16_t secondTransitionTick{};  // +0x16, 0x2 bytes
    bool operator==(const StdAllFadeOutPayload &) const = default;
};

struct StdSetPosFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    StdFloat32 positionX{};               // +0x10, 0x4 bytes
    StdFloat32 positionY{};               // +0x14, 0x4 bytes
    StdFloat32 positionZ{};               // +0x18, 0x4 bytes
    StdFloat32 heightOrVerticalBase{};    // +0x1c, 0x4 bytes
    StdPreservedBytes<4U> preserved20{};  // +0x20, 0x4 bytes
    StdFloat32 primaryEulerX{};           // +0x24, 0x4 bytes
    StdFloat32 primaryEulerY{};           // +0x28, 0x4 bytes
    StdFloat32 primaryEulerZ{};           // +0x2c, 0x4 bytes
    StdFloat32 secondaryEulerX{};         // +0x30, 0x4 bytes
    StdFloat32 secondaryEulerY{};         // +0x34, 0x4 bytes
    StdFloat32 secondaryEulerZ{};         // +0x38, 0x4 bytes
    bool operator==(const StdSetPosFpPayload &) const = default;
};

struct StdBoundFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    StdFloat32 phaseIncrementFactor{};    // +0x10, 0x4 bytes
    StdFloat32 sineAmplitude{};           // +0x14, 0x4 bytes
    bool operator==(const StdBoundFpPayload &) const = default;
};

struct StdSetAng1FpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<42U> preserved06{}; // +0x06, 0x2a bytes
    StdFloat32 secondaryEulerTarget0{};   // +0x30, 0x4 bytes
    StdFloat32 secondaryEulerTarget1{};   // +0x34, 0x4 bytes
    StdFloat32 secondaryEulerTarget2{};   // +0x38, 0x4 bytes
    bool operator==(const StdSetAng1FpPayload &) const = default;
};

struct StdSetAng2FpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<42U> preserved06{}; // +0x06, 0x2a bytes
    StdFloat32 secondaryEulerDelta0{};    // +0x30, 0x4 bytes
    StdFloat32 secondaryEulerDelta1{};    // +0x34, 0x4 bytes
    StdFloat32 secondaryEulerDelta2{};    // +0x38, 0x4 bytes
    bool operator==(const StdSetAng2FpPayload &) const = default;
};

struct StdInitPosFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    StdFloat32 basePosition0{};           // +0x10, 0x4 bytes
    StdFloat32 basePosition1{};           // +0x14, 0x4 bytes
    StdFloat32 basePosition2{};           // +0x18, 0x4 bytes
    StdPreservedBytes<32U> preserved1c{}; // +0x1c, 0x20 bytes
    bool operator==(const StdInitPosFpPayload &) const = default;
};

struct StdPubAngFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<30U> preserved06{}; // +0x06, 0x1e bytes
    StdFloat32 primaryEulerDelta0{};      // +0x24, 0x4 bytes
    StdFloat32 primaryEulerDelta1{};      // +0x28, 0x4 bytes
    StdFloat32 primaryEulerDelta2{};      // +0x2c, 0x4 bytes
    StdPreservedBytes<12U> preserved30{}; // +0x30, 0xc bytes
    bool operator==(const StdPubAngFpPayload &) const = default;
};

struct StdAttackFpPayload
{
    std::int16_t primaryActionKey{};        // +0x00, 0x2 bytes
    std::int16_t routeScope{};              // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};      // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{};   // +0x06, 0xa bytes
    StdFloat32 horizontalScaleFactor{};     // +0x10, 0x4 bytes
    std::int16_t phaseDuration{};           // +0x14, 0x2 bytes
    std::int16_t motionOrPhaseThreshold{};  // +0x16, 0x2 bytes
    std::int16_t attackMode{};              // +0x18, 0x2 bytes
    StdPreservedBytes<2U> preserved1a{};    // +0x1a, 0x2 bytes
    StdFloat32 verticalOffset{};            // +0x1c, 0x4 bytes
    std::int16_t secondaryPhaseThreshold{}; // +0x20, 0x2 bytes
    StdPreservedBytes<2U> preserved22{};    // +0x22, 0x2 bytes
    bool operator==(const StdAttackFpPayload &) const = default;
};

struct StdDropFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    std::int16_t dropDuration{};          // +0x10, 0x2 bytes
    std::int16_t initialMotionArgument{}; // +0x12, 0x2 bytes
    std::int16_t landingMotionArgument{}; // +0x14, 0x2 bytes
    StdPreservedBytes<2U> preserved16{};  // +0x16, 0x2 bytes
    bool operator==(const StdDropFpPayload &) const = default;
};

struct StdFloatFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    std::int16_t riseDuration{};          // +0x10, 0x2 bytes
    StdPreservedBytes<2U> preserved12{};  // +0x12, 0x2 bytes
    bool operator==(const StdFloatFpPayload &) const = default;
};

struct StdWaitFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    bool operator==(const StdWaitFpPayload &) const = default;
};

struct StdDamageFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    std::int16_t descentTicks{};          // +0x10, 0x2 bytes
    std::int16_t totalCycleTicks{};       // +0x12, 0x2 bytes
    bool operator==(const StdDamageFpPayload &) const = default;
};

struct StdMotPlayFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    std::int16_t motionMode{};            // +0x10, 0x2 bytes
    std::int16_t frameOrMotionArgument{}; // +0x12, 0x2 bytes
    std::int16_t motionArgumentC{};       // +0x14, 0x2 bytes
    StdPreservedBytes<2U> preserved16{};  // +0x16, 0x2 bytes
    bool operator==(const StdMotPlayFpPayload &) const = default;
};

struct StdInitDirFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    bool operator==(const StdInitDirFpPayload &) const = default;
};

struct StdMovingFarAtcFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    std::int16_t phaseTick_10{};          // +0x10, 0x2 bytes
    std::int16_t phaseTick_12{};          // +0x12, 0x2 bytes
    std::int16_t phaseTick_14{};          // +0x14, 0x2 bytes
    std::int16_t phaseTick_16{};          // +0x16, 0x2 bytes
    std::int16_t phaseTick_18{};          // +0x18, 0x2 bytes
    std::int16_t phaseTick_1a{};          // +0x1a, 0x2 bytes
    std::int16_t phaseTick_1c{};          // +0x1c, 0x2 bytes
    std::int16_t phaseTick_1e{};          // +0x1e, 0x2 bytes
    std::int16_t phaseTick_20{};          // +0x20, 0x2 bytes
    StdPreservedBytes<2U> preserved22{};  // +0x22, 0x2 bytes
    bool operator==(const StdMovingFarAtcFpPayload &) const = default;
};

struct StdFadeFpPayload
{
    std::int16_t primaryActionKey{};                   // +0x00, 0x2 bytes
    std::int16_t routeScope{};                         // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};                 // +0x04, 0x2 bytes
    StdProfiledHalfword cleanupFlagsOrPreservedWord{}; // +0x06, 0x2 bytes
    StdPreservedBytes<8U> preserved08{};               // +0x08, 0x8 bytes
    std::int16_t fadeDirectionMode{};                  // +0x10, 0x2 bytes
    std::int16_t holdTicks{};                          // +0x12, 0x2 bytes
    std::int16_t rampTicks{};                          // +0x14, 0x2 bytes
    StdPreservedBytes<2U> preserved16{};               // +0x16, 0x2 bytes
    bool operator==(const StdFadeFpPayload &) const = default;
};

struct StdPartsBreakFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    std::int16_t modelNodeOrdinal{};      // +0x10, 0x2 bytes
    std::int16_t delayTicks{};            // +0x12, 0x2 bytes
    StdFloat32 radialSpeedX{};            // +0x14, 0x4 bytes
    StdFloat32 radialSpeedY{};            // +0x18, 0x4 bytes
    StdFloat32 radialSpeedZ{};            // +0x1c, 0x4 bytes
    bool operator==(const StdPartsBreakFpPayload &) const = default;
};

struct StdDiePatternFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<12U> preserved06{}; // +0x06, 0xc bytes
    std::int16_t delayTicks{};            // +0x12, 0x2 bytes
    StdPreservedBytes<12U> preserved14{}; // +0x14, 0xc bytes
    bool operator==(const StdDiePatternFpPayload &) const = default;
};

struct StdNomdamageFpPayload
{
    std::int16_t primaryActionKey{};      // +0x00, 0x2 bytes
    std::int16_t routeScope{};            // +0x02, 0x2 bytes
    std::int16_t secondaryActionKey{};    // +0x04, 0x2 bytes
    StdPreservedBytes<10U> preserved06{}; // +0x06, 0xa bytes
    bool operator==(const StdNomdamageFpPayload &) const = default;
};
