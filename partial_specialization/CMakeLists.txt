# 子工程名称（建议与目录名一致）
project(partial_specialization LANGUAGES CXX)

# 生成可执行文件
add_executable(partial_specialization main.cpp)

set_target_properties(partial_specialization PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

