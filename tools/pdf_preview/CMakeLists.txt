if(NOT WIN32 OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8 OR
   CMAKE_SYSTEM_PROCESSOR MATCHES "^[Aa][Rr][Mm]" OR CMAKE_GENERATOR_PLATFORM MATCHES "ARM")
    message(FATAL_ERROR "The PDF preview currently supports Windows x64 only.")
endif()

include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()
set(BEAMERSHOW_PDFIUM_ARCHIVE "" CACHE FILEPATH "Local copy of the pinned pdfium-win-x64.tgz")
set(archive "${BEAMERSHOW_PDFIUM_ARCHIVE}")
if(NOT archive)
    set(archive "https://github.com/bblanchon/pdfium-binaries/releases/download/chromium/8244/pdfium-win-x64.tgz")
endif()
FetchContent_Declare(pdfium
    URL "${archive}"
    URL_HASH SHA256=10b05c6add7e0cdc5d675321b794215356c3ec48bff410c673d62a83538b798b
)
FetchContent_MakeAvailable(pdfium)
find_package(PDFium CONFIG REQUIRED PATHS "${pdfium_SOURCE_DIR}" NO_DEFAULT_PATH)

add_executable(BPreview WIN32
    main.cpp
    ${PROJECT_SOURCE_DIR}/beamershow/pdf/pdf_renderer.cpp
    ${PROJECT_SOURCE_DIR}/beamershow/windows/presentation_window.cpp
    ${PROJECT_SOURCE_DIR}/beamershow/resources/beamershow.rc
)
beamershow_configure_gui(BPreview)
target_link_libraries(BPreview PRIVATE pdfium)
set_target_properties(BPreview PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
add_custom_command(TARGET BPreview POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:pdfium>" "$<TARGET_FILE_DIR:BPreview>"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${pdfium_SOURCE_DIR}/LICENSE" "$<TARGET_FILE_DIR:BPreview>/PDFium-LICENSE.txt"
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${pdfium_SOURCE_DIR}/licenses" "$<TARGET_FILE_DIR:BPreview>/licenses"
    VERBATIM
)
