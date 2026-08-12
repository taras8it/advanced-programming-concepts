add_library(libLogger STATIC)

add_subdirectory(src)

target_include_directories(libLogger PUBLIC inc)

set_target_properties(libLogger PROPERTIES
        LANGUAGE CXX
        LINKER_LANGUAGE CXX
        CXX_STANDARD 20
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
        )

target_compile_options(libLogger PRIVATE
        # maximum warnings for msvc
        $<$<CXX_COMPILER_ID:MSVC>: /W4>
        # debug optimisation for msvc in debug
        $<$<CXX_COMPILER_ID:MSVC>:$<$<CONFIG:Debug>:/RTC1 /Od /Zi>>
        # O2 optimisation for msvc in release
        $<$<CXX_COMPILER_ID:MSVC>:$<$<CONFIG:Release>:/O2>>
        )

target_compile_options(libLogger PRIVATE
        # set warnings for clang & gcc
        $<$<BOOL:${CXX_GNU_LIKE}>:-Wall -Wextra -Wpedantic -Werror -fno-omit-frame-pointer>
        # debug optimisation for clang & gcc in debug
        $<$<BOOL:${CXX_GNU_LIKE}>:$<$<CONFIG:Debug>:-Og -g>>
        # O3 optimisation for clang & gcc in release
        $<$<BOOL:${CXX_GNU_LIKE}>:$<$<CONFIG:Release>:-O3>>
        )

