# CMakeList.txt : CMake project for geojson2poly, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("geojson2poly")

find_package(jsoncpp CONFIG REQUIRED)
find_package(fmt CONFIG REQUIRED)

# Add source to this project's executable.
set(GEOJSON2POLY_SOURCES
    "geojson2poly.cpp"    
    "CWork.cpp"
    "CArgs.cpp"
)

set (GEOJSON2POLY_HEADERS
    "geojson2poly.h"
    "CWork.h"
    "CArgs.h")


# Add source to this project's executable.
add_executable (geojson2poly ${GEOJSON2POLY_SOURCES} ${GEOJSON2POLY_HEADERS})
target_link_libraries(geojson2poly PRIVATE JsonCpp::JsonCpp fmt::fmt)


if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET geojson2poly PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
