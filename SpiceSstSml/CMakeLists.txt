spice_add_library(SstSml
    SstCommandCatalog.cpp
    SmlBlenderIrCombiner.cpp
    SmlParser.cpp
    SstParser.cpp
    SstSmlExport.cpp
    SstSmlDocumentImporter.cpp
    SstSmlDocument.cpp
    SstSmlDocumentMaterialization.cpp
    SstSmlDocumentAnalysis.cpp
    SstSmlDocumentValidator.cpp
    SstSmlSha256.cpp
)
target_link_libraries(SpiceSstSml
    PUBLIC SPICE::Root SPICE::MLD
    PRIVATE SPICE::Compression
)
