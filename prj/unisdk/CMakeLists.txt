set(BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../")
set(SRC_DIR "${BASE_DIR}/src")

include_directories(${SRC_DIR})

link_directories(${BASE_DIR}/external/lib)

target_sources(${TARGET_NAME} PRIVATE
    ${BASE_DIR}/prj/unisdk/tlk_ble_host_sal.c
)

telink_add_module_library(telink_unisdk_ble_host)

target_include_directories(${TARGET_NAME} PRIVATE
    ${BASE_DIR}/prj/unisdk
    ${SRC_DIR}
    ${SRC_DIR}/stack/ble
)
