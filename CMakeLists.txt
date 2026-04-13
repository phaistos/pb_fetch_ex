cmake_minimum_required(VERSION 3.18...3.30)
project(pb_absl_test LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
  protobuf
  GIT_REPOSITORY https://github.com/protocolbuffers/protobuf.git
  GIT_TAG        v28.0
  GIT_SHALLOW    TRUE
)

set(protobuf_BUILD_TESTS OFF CACHE BOOL "Disable protobuf tests" FORCE)
set(protobuf_BUILD_EXAMPLES OFF CACHE BOOL "Disable examples" FORCE)
set(protobuf_BUILD_SHARED_LIBS OFF CACHE BOOL "Build static libraries" FORCE)

FetchContent_MakeAvailable(protobuf)

#set(Protobuf_PROTOC_EXECUTABLE $<TARGET_FILE:protoc> CACHE FILEPATH "Path to protoc from FetchContent" FORCE)
include(${protobuf_SOURCE_DIR}/cmake/protobuf-generate.cmake)
find_package(Protobuf CONFIG)

add_library(my_protos)

protobuf_generate(
  TARGET my_protos
  PROTOS ${CMAKE_CURRENT_SOURCE_DIR}/example.proto
  LANGUAGE cpp
)

add_executable(pb_absl_test main.cpp ${CMAKE_CURRENT_BINARY_DIR}/example.pb.cc)
target_include_directories(pb_absl_test PRIVATE include ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(pb_absl_test PRIVATE protobuf::libprotobuf)

