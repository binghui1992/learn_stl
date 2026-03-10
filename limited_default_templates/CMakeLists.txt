# 子工程名称（建议与目录名一致）
project(limited_default_templates LANGUAGES CXX)

# 生成可执行文件
add_executable(limited_default_templates main.cpp)

set_target_properties(limited_default_templates PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

