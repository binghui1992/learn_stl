# 子工程名称（建议与目录名一致）
project(custom_allocator LANGUAGES CXX)

# 生成可执行文件
add_executable(custom_allocator main.cpp)

set_target_properties(custom_allocator PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

target_include_directories(custom_allocator PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
