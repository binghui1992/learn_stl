# 子工程名称（建议与目录名一致）
project(opt_overload_inc_dec_deref LANGUAGES CXX)

# 生成可执行文件
add_executable(opt_overload_inc_dec_deref main.cpp)

set_target_properties(opt_overload_inc_dec_deref PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

target_include_directories(opt_overload_inc_dec_deref PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

