#pragma once

#include "MldDocumentImporter.h"
#include "MldTexturePreparation.h"
#include "MldDeduplication.h"

#include <map>
#include <vector>

namespace spice::mld {

enum class MldContainerLayout { Automatic, Rebuild };
enum class MldNativeWriteMode { MatchTarget, Preserve };

struct MldWriteTarget {
    MldPlatform platform{ MldPlatform::GameCube };
    MldWrapper wrapper{ MldWrapper::Aklz };
    // Automatic preserves compatible source layouts; structural edits rebuild.
    MldContainerLayout layout{ MldContainerLayout::Automatic };
    // MatchTarget converts bounded Ninja units. Preserve explicitly retains their
    // source encoding and does not claim cross-platform native conversion.
    MldNativeWriteMode nativeMode{ MldNativeWriteMode::MatchTarget };
    MldTexturePreparationOptions textureOptions{};
    std::map<MldTextureId, MldTexturePreparationOptions> textureOverrides{};
    MldDeduplicationOptions deduplication{};
};

enum class MldWriteReadiness { Invalid, Ready };

struct MldDocumentValidationResult {
    MldWriteReadiness readiness{ MldWriteReadiness::Invalid };
    std::vector<MldDocumentDiagnostic> diagnostics{};
    [[nodiscard]] bool ok() const noexcept { return readiness == MldWriteReadiness::Ready; }
};

class MldDocumentValidator {
public:
    [[nodiscard]] static MldDocumentValidationResult validate(
        const MldDocument& document,
        const MldWriteTarget& target,
        const MldImportReceipt* receipt = nullptr);
};

} // namespace spice::mld
