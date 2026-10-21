#pragma once

#include "MldDocumentValidator.h"

#include <cstdint>
#include <vector>

namespace spice::mld {

struct MldDocumentWriteResult {
    std::vector<std::uint8_t> bytes{};
    std::vector<MldDocumentDiagnostic> diagnostics{};
    std::vector<MldTexturePreparationReport> textures{};
    // Populated only for successfully emitted output. IDs refer to the input document.
    MldDeduplicationReport deduplication{};
    [[nodiscard]] bool ok() const noexcept;
};

class MldDocumentWriter {
public:
    [[nodiscard]] static MldDocumentWriteResult write(
        const MldDocument& document,
        const MldWriteTarget& target,
        const MldImportReceipt* receipt = nullptr);
};

} // namespace spice::mld
