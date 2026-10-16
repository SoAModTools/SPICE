#pragma once

#include "MldDiagnostics.h"
#include "../../SpiceRoot/Binary/Endian.h"

#include <optional>
#include <string>
#include <vector>

namespace spice::mld::model {

enum class MldNativeChunkRole { Model, Motion, TextureList };

struct MldNativeChunkSource {
    MldNativeChunkRole role{};
    std::string tag{};
    MldByteRange block{}; // Tagged header and payload; excludes the following POF0.
    MldByteRange payload{}; // Base for this chunk's serialized relative pointers.
    spice::root::Endian endian{ spice::root::Endian::Little };
    std::optional<MldByteRange> pof0{};
};

// Source evidence used by MLD import/packaging, not semantic or display state.
// Every range is absolute within the decoded MLD member. A backing view is an
// upper bound inferred from independent resources, not an owned allocation.
struct MldNativeAssetSource {
    MldByteRange backing{};
    std::optional<MldByteRange> wrapper{};
    std::optional<MldByteRange> declaredAllocation{};
    std::optional<MldByteRange> owned{};
    std::vector<MldNativeChunkSource> chunks{};
    std::optional<std::uint32_t> textureListAddress{};
    // Uninterpreted bytes inside an explicitly bounded wrapper/unit. Bytes
    // outside owned belong to the document's separate opaque members instead.
    std::vector<MldByteRange> opaqueAttachments{};
    std::vector<std::string> diagnostics{};
};

} // namespace spice::mld::model
