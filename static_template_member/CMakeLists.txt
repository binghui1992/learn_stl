# 子工程名称（建议与目录名一致）
project(static_template_member LANGUAGES CXX)

# 生成可执行文件
add_executable(static_template_member main.cpp)

set_target_properties(static_template_member PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

