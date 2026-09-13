idf_component_register(SRCS "ui_bridge.c" "display_init.c" "time_manager.c" "save_data.c" "sensors.c" "protocols.c" "main.c"
                    INCLUDE_DIRS "."
                    PRIV_INCLUDE_DIRS "../components"
                    WHOLE_ARCHIVE)
