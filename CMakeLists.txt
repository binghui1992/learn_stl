cmake_minimum_required(VERSION 3.16)
project(cpp_learn_stl
        LANGUAGES CXX
        VERSION 1.0)

# 统一C++标准（所有子工程共用）
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ========== 精准区分平台 ==========
if(WIN32)
  # Windows：UTF-8 + DbgHelp库
  add_compile_options(/utf-8)
  link_libraries(DbgHelp.lib)
endif()

# ==============================
# 全局开启最高警告 + 警告视为错误（所有子项目都生效）
# ==============================
if(MSVC)
  add_compile_options(/W4 /WX /utf-8)
else()
  add_compile_options(-Wall -Wextra -Wpedantic -Werror)
endif()

option(USE_VLD "Enable Visual Leak Detector" ON)
if (MSVC AND USE_VLD)
    set(VLD_ROOT "" CACHE PATH "Path to Visual Leak Detector")

    if (VLD_ROOT)
        add_library(vld INTERFACE)

        target_include_directories(vld INTERFACE
            "${VLD_ROOT}/include"
        )

        if (CMAKE_SIZEOF_VOID_P EQUAL 8)
            set(VLD_LIB_DIR "${VLD_ROOT}/lib/Win64")
        else()
            set(VLD_LIB_DIR "${VLD_ROOT}/lib/Win32")
        endif()

        find_library(VLD_LIBRARY
            NAMES vld
            HINTS "${VLD_LIB_DIR}"
            NO_DEFAULT_PATH
        )

        if (VLD_LIBRARY)
            target_link_libraries(vld INTERFACE
                $<$<CONFIG:Debug>:${VLD_LIBRARY}>
            )
        else()
            message(WARNING "VLD library not found in ${VLD_LIB_DIR}")
        endif()

        target_compile_definitions(vld INTERFACE
            USE_VLD
        )
    endif()
endif()

# ========== 添加所有子工程 ==========
add_subdirectory(static_template_member)
add_subdirectory(partial_specialization)
add_subdirectory(member_template)
add_subdirectory(limited_default_templates)
add_subdirectory(non_type_tmpl_param)
add_subdirectory(explicit_specialization)
add_subdirectory(temporary_object)
add_subdirectory(custom_allocator)
add_subdirectory(in_class_static_const_integer_ini)
add_subdirectory(opt_overload_inc_dec_deref)
add_subdirectory(custom_list)
add_subdirectory(traits)

