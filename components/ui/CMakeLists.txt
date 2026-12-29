idf_component_register(SRCS
                            "components/ui_comp_hook.c"
                            "screens/ui_Screen1.c"
                            "screens/ui_Screen2.c"
                            "screens/ui_Screen3.c"
                            "ui.c"
                            "ui_helpers.c"
                       INCLUDE_DIRS "."
                       REQUIRES lvgl)