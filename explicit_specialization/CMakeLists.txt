# 子工程名称（建议与目录名一致）
project(explicit_specialization LANGUAGES CXX)

# 生成可执行文件
add_executable(explicit_specialization main.cpp)

set_target_properties(explicit_specialization PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

