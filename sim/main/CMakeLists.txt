# Builds the sim with the car's real drive.c and battery.c, so the sim always tests the current code.
idf_component_register(SRCS "sim_main.c" "../../firmware/main/drive.c" "../../firmware/main/battery.c"
                       INCLUDE_DIRS "." "../../firmware/main")
