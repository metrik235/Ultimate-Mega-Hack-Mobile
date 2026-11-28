cmake_minimum_required(VERSION 3.21)
project(UltimateMegaHackMobile VERSION 0.1.0)

# Generate the project with `geode new` using the installed Geode SDK,
# then keep the generated SDK/toolchain configuration. This file is a
# minimal project marker, not a substitute for the SDK-generated template.
if(NOT DEFINED GEODE_SDK)
    message(FATAL_ERROR "Geode SDK not configured. Create/configure this project with `geode new` and the Geode CLI.")
endif()

setup_geode_mod()
