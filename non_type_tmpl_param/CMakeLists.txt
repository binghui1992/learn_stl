# 子工程名称（建议与目录名一致）
project(non_type_tmpl_param LANGUAGES CXX)

# 生成可执行文件
add_executable(non_type_tmpl_param main.cpp)

set_target_properties(non_type_tmpl_param PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

