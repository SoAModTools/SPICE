spice_add_library(WMap
    WMapAreaFileWriter.cpp
    WMapAreaModel.cpp
    WMapAreaParser.cpp
)
target_link_libraries(SpiceWMap
    PRIVATE SPICE::Compression
)
