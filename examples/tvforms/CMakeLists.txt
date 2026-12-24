list(APPEND TVAPPS genparts genphone)

file(GLOB_RECURSE tvforms-src "${CMAKE_CURRENT_LIST_DIR}/*.cpp")
set(genform-src ${tvforms-src})
list(REMOVE_ITEM genform-src "${CMAKE_CURRENT_LIST_DIR}/tvforms.cpp")
list(REMOVE_ITEM tvforms-src "${CMAKE_CURRENT_LIST_DIR}/genform.cpp")

add_executable(genparts ${genform-src})
add_executable(genphone ${genform-src})

tv_link_tvision(genparts)
tv_link_tvision(genphone)

target_compile_definitions(genparts PRIVATE PARTS)
target_compile_definitions(genphone PRIVATE PHONENUM)

if (NOT CMAKE_CROSSCOMPILING)
    add_custom_command(TARGET genparts POST_BUILD COMMAND genparts WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
    add_custom_command(TARGET genphone POST_BUILD COMMAND genphone WORKING_DIRECTORY ${CMAKE_BINARY_DIR})
endif()

add_executable(tvforms ${tvforms-src})
tv_link_tvision(tvforms)

foreach(t tvforms genparts genphone)
    tv_app_common(${t})
endforeach()
