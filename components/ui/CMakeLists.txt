file(GLOB_RECURSE UI_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/*.c)

idf_component_register(
    SRCS ${UI_SOURCES}
    INCLUDE_DIRS "." "screens" "components"
    PRIV_INCLUDE_DIRS "../../main"
    REQUIRES lvgl__lvgl
)
