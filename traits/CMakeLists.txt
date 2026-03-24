# 子工程名称（建议与目录名一致）
project(traits LANGUAGES CXX)

# 生成可执行文件
add_executable(${PROJECT_NAME} main.cpp)

set_target_properties(${PROJECT_NAME} PROPERTIES
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if (TARGET vld_interface)
  target_link_libraries(${PROJECT_NAME} PRIVATE vld_interface)
endif ()
