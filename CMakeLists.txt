# The following five lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
# "Trim" the build. Include the minimal set of components, main, and anything it depends on.
idf_build_set_property(MINIMAL_BUILD ON)
project(fast-dali)

add_custom_target(merged_bin ALL
    # Создаём merged binary
    COMMAND ${CMAKE_COMMAND} -E echo "Creating merged binary..."
    COMMAND ${PYTHON} -m esptool --chip ${IDF_TARGET} merge-bin
        --flash-mode ${CONFIG_ESPTOOLPY_FLASHMODE}
        --flash-size ${CONFIG_ESPTOOLPY_FLASHSIZE}
        --flash-freq ${CONFIG_ESPTOOLPY_FLASHFREQ}
        -o ${CMAKE_BINARY_DIR}/merged-fast-dali.bin
        0x0 ${CMAKE_BINARY_DIR}/bootloader/bootloader.bin
        0x8000 ${CMAKE_BINARY_DIR}/partition_table/partition-table.bin
        0x10000 ${CMAKE_BINARY_DIR}/${CMAKE_PROJECT_NAME}.bin
    DEPENDS app bootloader partition_table
    COMMENT "Merging all binaries into single image"
    # Копируем в tools/
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_BINARY_DIR}/merged-fast-dali.bin
        ${CMAKE_SOURCE_DIR}/tools/merged-${CMAKE_PROJECT_NAME}.bin
    
    COMMENT "Merging binaries and copying to tools/"
    VERBATIM
)