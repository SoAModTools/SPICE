#pragma once

#include "ModelDocument.h"
#include "Structs/Endian.h"
#include <array>
#include <span>
#include <string>
#include <string_view>

namespace spice::modeling {

struct NinjaTextureListRecord {
    std::string name;
    std::array<std::uint32_t, 2U> nativeWords{};
};

class NinjaTextureListCodec {
public:
    // Encodes one payload-relative tagged list plus POF0. Image encoding and
    // container-absolute pointer placement are the container owner's concern.
    [[nodiscard]] static ModelDocumentEncodeResult encode(
        std::span<const NinjaTextureListRecord> records, Structs::Endian targetEndian,
        std::string_view tag = "NJTL");
};

} // namespace spice::modeling
