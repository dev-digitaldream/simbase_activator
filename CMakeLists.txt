cmake_minimum_required(VERSION 3.15)
project(SimbaseActivator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options de compilation pour taille minimale
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    if(MSVC)
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} /O1 /GL")
        set(CMAKE_EXE_LINKER_FLAGS_RELEASE "${CMAKE_EXE_LINKER_FLAGS_RELEASE} /LTCG /OPT:REF /OPT:ICF")
    else()
        set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Os -flto")
    endif()
endif()

# Trouver FLTK
find_package(FLTK REQUIRED)

# Trouver libcurl
find_package(CURL REQUIRED)

# Trouver nlohmann_json (pour JSON parsing)
find_package(nlohmann_json 3.2.0 QUIET)

# Sources
set(SOURCES
    src/main.cpp
    src/gui/main_window.cpp
    src/core/csv_parser.cpp
    src/core/api_client.cpp
    src/core/processor.cpp
)

# Headers
set(HEADERS
    src/gui/main_window.h
    src/core/csv_parser.h
    src/core/api_client.h
    src/core/processor.h
)

# Exécutable
add_executable(simbase_activator ${SOURCES} ${HEADERS})

# Inclure les headers
target_include_directories(simbase_activator PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${FLTK_INCLUDE_DIR}
    ${CURL_INCLUDE_DIRS}
)

# Lier les bibliothèques
target_link_libraries(simbase_activator PRIVATE
    ${FLTK_LIBRARIES}
    CURL::libcurl
)

# Si nlohmann_json n'est pas trouvé, utiliser la version header-only
if(nlohmann_json_FOUND)
    target_link_libraries(simbase_activator PRIVATE nlohmann_json::nlohmann_json)
else()
    target_include_directories(simbase_activator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/third_party)
endif()

# Configuration Windows
if(WIN32)
    target_link_libraries(simbase_activator PRIVATE ws2_32 winmm ole32 uuid comctl32)
    # Pas de console en mode release
    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        set_target_properties(simbase_activator PROPERTIES WIN32_EXECUTABLE TRUE)
    endif()
endif()

# Configuration macOS
if(APPLE)
    set_target_properties(simbase_activator PROPERTIES
        MACOSX_BUNDLE TRUE
        MACOSX_BUNDLE_INFO_PLIST ${CMAKE_CURRENT_SOURCE_DIR}/Info.plist
        MACOSX_BUNDLE_BUNDLE_NAME "Simbase Activator"
        MACOSX_BUNDLE_GUI_IDENTIFIER "com.simbase.activator"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0"
    )
endif()

# Installation
install(TARGETS simbase_activator DESTINATION bin)
