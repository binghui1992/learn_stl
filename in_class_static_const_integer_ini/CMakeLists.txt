# 子工程名称（建议与目录名一致）
project(in_class_static_const_integer_ini LANGUAGES CXX)

# 生成可执行文件
add_executable(in_class_static_const_integer_ini main.cpp)

set_target_properties(in_class_static_const_integer_ini PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

target_include_directories(in_class_static_const_integer_ini PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
