spice_add_library(Modeling
    NinjaEndianConverter.cpp
    NinjaTextureListCodec.cpp
    ModelDocument.cpp
    MotionDocument.cpp
    SpiceModeling.cpp
)
# Modeling headers also include paths relative to this library's root.
target_include_directories(SpiceModeling PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(SpiceModeling
    PUBLIC SPICE::Root
)
