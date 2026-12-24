# Turbo Vision sources.

file(GLOB_RECURSE TVSOURCE "${CMAKE_CURRENT_LIST_DIR}/*/*.cpp")
list(REMOVE_ITEM TVSOURCE "${CMAKE_CURRENT_LIST_DIR}/tvision/geninc.cpp")

add_library(${PROJECT_NAME} STATIC ${TVSOURCE})
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

if (TV_BUILD_SHARED)
    add_library(tvision_shared SHARED ${TVSOURCE})
    add_library(${PROJECT_NAME}::tvision_shared ALIAS tvision_shared)
endif()

# Dependencies (looked up once, then applied to every library target)

if (NOT WIN32)
    # ncursesw
    find_library(NCURSESW ncursesw)
    if (NOT NCURSESW AND APPLE)
        # macOS has no ncursesw by default
        find_library(NCURSESW ncurses)
    endif()
    if (NOT NCURSESW)
        tv_message(FATAL_ERROR "Library 'ncursesw' not found")
    else()
        tv_message(STATUS "Found 'ncursesw': ${NCURSESW}")
    endif()
    # Some distributions place ncurses.h under a separate directory.
    find_path(NCURSESW_INCLUDE "ncursesw/ncurses.h")
    if (NCURSESW_INCLUDE)
        set(NCURSESW_INCLUDE_DIR "${NCURSESW_INCLUDE}/ncursesw")
    else()
        find_path(NCURSESW_INCLUDE "ncurses.h")
        if (NCURSESW_INCLUDE)
            set(NCURSESW_INCLUDE_DIR "${NCURSESW_INCLUDE}")
        else()
            tv_message(FATAL_ERROR "'ncursesw' development headers not found")
        endif()
    endif()

    # tinfow, dependency of ncurses. Often provided as 'tinfo', but we also need
    # to link the 'w' version when both are available.
    find_library(TINFOW tinfow)
    if (NOT TINFOW)
        find_library(TINFOW tinfo)
    endif()
    if (TINFOW)
        tv_message(STATUS "Found 'tinfow': ${TINFOW}")
    endif()

    # gpm
    if (TV_BUILD_USING_GPM)
        find_library(GPM gpm)
        if (NOT GPM)
            tv_message(WARNING "'gpm' library requested but not found")
        else()
            tv_message(STATUS "Found 'gpm': ${GPM}")
            find_path(GPM_INCLUDE "gpm.h")
            if (NOT GPM_INCLUDE)
                tv_message(FATAL_ERROR "'gpm' development headers not found")
            endif()
        endif()
    endif()
endif()

include(TestBigEndian)

TEST_BIG_ENDIAN(IS_BIG_ENDIAN)

if (IS_BIG_ENDIAN)
    tv_message(STATUS "Big endian system detected")
endif()

function(tv_configure_library target)
    target_compile_features(${target} PUBLIC cxx_std_14)

    target_include_directories(${target} PUBLIC
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:include>"
    )

    tv_add_private_includes(${target})
    tv_set_warnings(${target})

    if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
        target_compile_options(${target} PUBLIC
            /permissive-
            /Zc:__cplusplus
            /Zc:externConstexpr
            /Zc:inline
        )
        if (TV_REDUCE_APP_SIZE) # Implies CMake >= 3.13.0
            target_compile_options(${target} PRIVATE
                /Gy
            )
            target_link_options(${target} PUBLIC
                /OPT:REF
            )
        endif()
    else()
        if (TV_REDUCE_APP_SIZE) # Implies CMake >= 3.13.0
            target_compile_options(${target} PRIVATE
                -fdata-sections -ffunction-sections
            )
            target_link_options(${target} PUBLIC
                -Wl,--gc-sections
            )
        endif()
    endif()

    foreach (cfg ${CMAKE_CONFIGURATION_TYPES})
        # Ensure all configurations produce different library names,
        # so that they can be installed together.
        string(TOUPPER ${cfg} cfg_up)
        string(TOLOWER ${cfg} cfg_low)
        if (NOT (cfg_up STREQUAL "RELEASE"))
            set_target_properties(${target} PROPERTIES ${cfg_up}_POSTFIX -${cfg_low})
        endif()
    endforeach()

    if (TV_USE_STATIC_RTL) # Implies MSVC
        target_compile_options(${target} PUBLIC
            /MT$<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:d>
        )
    endif()

    if (WIN32)
        target_compile_definitions(${target} PUBLIC
            _CRT_NONSTDC_NO_WARNINGS
            _CRT_SECURE_NO_WARNINGS
        )
        target_compile_definitions(${target} PRIVATE
            # We need Windows Vista symbols during compilation (GetCurrentConsoleFontEx, etc.),
            # even though the program may be able to run in older versions.
            _WIN32_WINNT=0x0600
        )
    endif()

    target_compile_definitions(${target} PRIVATE
        # Do not include unnecessary STL headers to speed up compilation.
        TVISION_NO_STL
    )

    if (IS_BIG_ENDIAN)
        target_compile_definitions(${target} PUBLIC
            TV_BIG_ENDIAN
        )
    endif()

    if (NOT WIN32)
        target_include_directories(${target} PRIVATE "${NCURSESW_INCLUDE_DIR}")

        target_compile_definitions(${target} PRIVATE HAVE_NCURSES)
        target_link_libraries(${target} PUBLIC ${NCURSESW})

        if (TINFOW)
            target_link_libraries(${target} PUBLIC ${TINFOW})
        endif()

        if (TV_BUILD_USING_GPM AND GPM)
            target_include_directories(${target} PRIVATE "${GPM_INCLUDE}")
            target_compile_definitions(${target} PRIVATE HAVE_GPM)
            target_link_libraries(${target} PUBLIC ${GPM})
        endif()
    endif()

    tv_set_output_dir(${target})

    if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.16.0" AND TV_OPTIMIZE_BUILD)
        # Enable precompiled headers. Static and shared builds cannot share a PCH
        # because the shared library is compiled with export macros.
        target_precompile_headers(${target} PRIVATE "${PROJECT_SOURCE_DIR}/include/pch.h")

        if (TV_LIBRARY_UNITY_BUILD)
            set_target_properties(${target} PROPERTIES UNITY_BUILD ON)
        endif()
    endif()
endfunction()

if (CMAKE_VERSION VERSION_GREATER_EQUAL "3.16.0" AND TV_OPTIMIZE_BUILD AND TV_LIBRARY_UNITY_BUILD)
    # Files with non-trivial global variables must not be included in Unity Build.
    file(GLOB_RECURSE TVSOURCE_NOUNITY "${CMAKE_CURRENT_LIST_DIR}/tvision/s*.cpp")
    list(APPEND TVSOURCE_NOUNITY "${CMAKE_CURRENT_LIST_DIR}/tvision/new.cpp")
    list(REMOVE_ITEM TVSOURCE_NOUNITY
        "${CMAKE_CURRENT_LIST_DIR}/tvision/snprintf.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tvision/stddlg.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tvision/strmstat.cpp"
        "${CMAKE_CURRENT_LIST_DIR}/tvision/syserr.cpp"
    )
    set_property(SOURCE ${TVSOURCE_NOUNITY} PROPERTY SKIP_UNITY_BUILD_INCLUSION ON)
endif()

tv_configure_library(${PROJECT_NAME})

if (TV_BUILD_SHARED)
    tv_configure_library(tvision_shared)
    set_target_properties(tvision_shared PROPERTIES
        OUTPUT_NAME tvision
        POSITION_INDEPENDENT_CODE ON
    )
    if (WIN32)
        # Keep the DLL/import library names distinct from the static tvision.lib.
        set_target_properties(tvision_shared PROPERTIES OUTPUT_NAME tvision_shared)
        set_target_properties(tvision_shared PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)
        target_compile_definitions(tvision_shared PRIVATE TVISION_EXPORTS)
        target_compile_definitions(tvision_shared PUBLIC TVISION_SHARED)
    endif()
endif()

# allow CMAKE_INSTALL_PREFIX to decide final install position
#
# static lib
#
install(TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}-config
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    COMPONENT library
)

if (TV_BUILD_SHARED)
    install(TARGETS tvision_shared
        EXPORT ${PROJECT_NAME}-config
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        COMPONENT library
    )
endif()

# package configuration

install(EXPORT ${PROJECT_NAME}-config
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}
    NAMESPACE ${PROJECT_NAME}::
    FILE ${PROJECT_NAME}-config.cmake
    COMPONENT library
)

# includes
# ./include/tvision and children copied to destination/include/tvision etc...
#
install(DIRECTORY "${PROJECT_SOURCE_DIR}/include/tvision" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
