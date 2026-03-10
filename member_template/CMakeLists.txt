# 子工程名称（建议与目录名一致）
project(member_template LANGUAGES CXX)

# 生成可执行文件
add_executable(member_template main.cpp)

set_target_properties(member_template PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

