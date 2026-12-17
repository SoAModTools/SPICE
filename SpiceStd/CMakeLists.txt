spice_add_library(Std
    SpiceStd.cpp
    Internal/StdStructuredCodecs.cpp
    Internal/StdStructuredCodecs1.cpp
    Internal/StdStructuredCodecs2.cpp
    Internal/StdStructuredCodecs3.cpp
    Internal/StdStructuredCodecs4.cpp
    Internal/StdStructuredCodecs5.cpp
    Internal/StdStructuredCodecs6.cpp
    StdDocument.cpp
    StdDocumentImporter.cpp
    StdType53Projection.cpp
    StdDocumentValidator.cpp
    StdDocumentWriter.cpp
    StdJsonExporter.cpp
    StdSha256.cpp
    StdUsage.cpp
)
target_link_libraries(SpiceStd
    PUBLIC SPICE::Root
    PRIVATE SPICE::Compression
)
if(MSVC)
    target_compile_options(SpiceStd PRIVATE /bigobj)
endif()

if(SPICE_BUILD_SCANNERS)
    add_executable(SpiceStdCorpusScan
        StdCorpusScanMain.cpp
    )
    spice_configure_target(SpiceStdCorpusScan)
    target_link_libraries(SpiceStdCorpusScan
        PRIVATE SPICE::Std
    )
endif()
