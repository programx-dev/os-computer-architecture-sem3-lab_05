cmake_minimum_required(VERSION 3.20)

project(lab_05_variant_26 C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_RPATH_USE_ORIGIN ON)

add_compile_options(-Wall -Wextra -Werror -pedantic)

# Enable each target as its source file is added.
file(GLOB sources RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" CONFIGURE_DEPENDS "src/*.c")

foreach(number IN ITEMS 1 2)
    if("src/impl_${number}.c" IN_LIST sources)
        add_library(impl${number} SHARED src/impl_${number}.c)
    elseif("src/impl${number}.c" IN_LIST sources)
        add_library(impl${number} SHARED src/impl${number}.c)
    endif()
    if(TARGET impl${number})
        get_target_property(source impl${number} SOURCES)
        add_executable(impl${number}_standalone EXCLUDE_FROM_ALL ${source})
    endif()
endforeach()

if("src/linked.c" IN_LIST sources AND TARGET impl1)
    add_executable(linked src/linked.c src/command_io.c)
    target_link_libraries(linked PRIVATE impl1)
endif()

if("src/runtime.c" IN_LIST sources AND TARGET impl1 AND TARGET impl2)
    add_executable(runtime src/runtime.c src/command_io.c)
    target_compile_options(runtime PRIVATE -Wno-error=pedantic)
    target_link_libraries(runtime PRIVATE ${CMAKE_DL_LIBS})
    add_dependencies(runtime impl1 impl2)
endif()
