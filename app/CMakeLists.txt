cmake_minimum_required(VERSION 3.13.0)

if (NOT DEFINED BOARD)
    set(BOARD board_2026)
endif ()

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

project(app LANGUAGES C CXX)

target_include_directories(app PRIVATE include)
target_sources(app PRIVATE src/main.cpp src/motors/WheelMotor.cpp src/sensors/Codewheel.cpp)

option(BUILD_DOCS "Build documentation with Doxygen" OFF)

if (BUILD_DOCS)
    find_package(Doxygen REQUIRED)

    include(FetchContent)
    FetchContent_Declare(
            doxygen-awesome-css
            URL https://github.com/jothepro/doxygen-awesome-css/archive/refs/heads/main.zip
    )
    FetchContent_MakeAvailable(doxygen-awesome-css)

    # Save the location the files were cloned into
    # This allows us to get the path to doxygen-awesome.css
    FetchContent_GetProperties(doxygen-awesome-css SOURCE_DIR AWESOME_CSS_DIR)

    # Generate the Doxyfile
    get_filename_component(DOXYGEN_PROJECT_ROOT "${CMAKE_CURRENT_LIST_DIR}/.." REALPATH)
    set(DOXYGEN_OUTPUT_DIRECTORY "${DOXYGEN_PROJECT_ROOT}/doc")
    set(DOXYGEN_HTML_OUTPUT "${DOXYGEN_OUTPUT_DIRECTORY}/html")
    set(DOXYGEN_EXCLUDE_PATHS
        "${DOXYGEN_PROJECT_ROOT}/doc/theme"
        "${DOXYGEN_HTML_OUTPUT}"
        "${CMAKE_BINARY_DIR}"
        "${DOXYGEN_PROJECT_ROOT}/build"
    )
    set(DOXYGEN_EXCLUDE "")
    foreach (DOXYGEN_EXCLUDE_PATH IN LISTS DOXYGEN_EXCLUDE_PATHS)
        string(APPEND DOXYGEN_EXCLUDE " \"${DOXYGEN_EXCLUDE_PATH}\"")
    endforeach ()

    configure_file(
        "${DOXYGEN_PROJECT_ROOT}/Doxyfile.in"
        "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile"
        @ONLY
    )

    add_custom_target(docs
        COMMAND "${DOXYGEN_EXECUTABLE}" "${CMAKE_CURRENT_BINARY_DIR}/Doxyfile"
        WORKING_DIRECTORY "${DOXYGEN_PROJECT_ROOT}"
        COMMENT "Generating documentation with Doxygen"
        VERBATIM
    )
endif ()