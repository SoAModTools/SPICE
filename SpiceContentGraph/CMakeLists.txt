spice_add_library(ContentGraph
    ContentGraph.cpp
    ContentGraphCorpusBuilder.cpp
    ContentGraphIds.cpp
    ContentGraphJsonExporter.cpp
    ContentGraphTypes.cpp
    MldGraphBuilder.cpp
    SctGraphBuilder.cpp
)
target_link_libraries(SpiceContentGraph
    PUBLIC SPICE::MLD SPICE::SCT
    PRIVATE SPICE::Root
)
if(MSVC)
    target_compile_options(SpiceContentGraph PRIVATE /FS)
endif()
