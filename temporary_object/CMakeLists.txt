# 子工程名称（建议与目录名一致）
project(temporary_object LANGUAGES CXX)

# 生成可执行文件
add_executable(temporary_object main.cpp)

set_target_properties(temporary_object PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

