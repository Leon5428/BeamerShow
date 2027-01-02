cmake_minimum_required(VERSION 3.20)

project(BeamerShow VERSION 0.1.0 LANGUAGES CXX)

if(WIN32)
    enable_language(RC)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# The project uses static wxWidgets libraries on every supported platform.
set(wxWidgets_USE_STATIC ON)
set(wxWidgets_USE_UNICODE ON)
find_package(wxWidgets CONFIG QUIET COMPONENTS core base)
if(NOT wxWidgets_FOUND)
    find_package(wxWidgets REQUIRED COMPONENTS core base)
endif()

set(BEAMERSHOW_SOURCES
    beamershow/startup/app.cpp
    beamershow/startup/main.cpp
    beamershow/windows/main_window.cpp
    beamershow/windows/presentation_window.cpp
)

if(APPLE)
    enable_language(OBJCXX)
    list(APPEND BEAMERSHOW_SOURCES beamershow/platform/macos_window.mm)
    add_executable(beamershow MACOSX_BUNDLE ${BEAMERSHOW_SOURCES})
elseif(WIN32)
    add_executable(beamershow WIN32
        ${BEAMERSHOW_SOURCES}
        beamershow/resources/beamershow.rc
    )
else()
    add_executable(beamershow ${BEAMERSHOW_SOURCES})
endif()

if(NOT TARGET wxWidgets::wxWidgets)
    include(UsewxWidgets)
endif()

function(beamershow_configure_gui target)
    target_include_directories(${target} PRIVATE ${PROJECT_SOURCE_DIR})
    if(MSVC)
        target_compile_options(${target} PRIVATE /utf-8)
    elseif(MINGW)
        target_link_options(${target} PRIVATE -static -static-libgcc -static-libstdc++)
    endif()
    if(TARGET wxWidgets::wxWidgets)
        target_link_libraries(${target} PRIVATE wxWidgets::wxWidgets)
    else()
        target_link_libraries(${target} PRIVATE ${wxWidgets_LIBRARIES})
    endif()
endfunction()

beamershow_configure_gui(beamershow)

option(BEAMERSHOW_BUILD_PDF_PREVIEW "Build the standalone first-page preview" OFF)
if(BEAMERSHOW_BUILD_PDF_PREVIEW)
    add_subdirectory(tools/pdf_preview)
endif()

if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(GTK3 REQUIRED IMPORTED_TARGET gtk+-3.0)
    target_link_libraries(beamershow PRIVATE PkgConfig::GTK3)
endif()

set_target_properties(beamershow PROPERTIES OUTPUT_NAME "BeamerShow")

if(APPLE)
    set_target_properties(beamershow PROPERTIES
        MACOSX_BUNDLE_GUI_IDENTIFIER "org.beamershow.app"
        MACOSX_BUNDLE_BUNDLE_NAME "BeamerShow"
    )
endif()
