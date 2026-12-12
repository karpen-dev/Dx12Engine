cmake_minimum_required(VERSION 3.16)
project(Dx12Editor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(DX12_ENGINE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Dx12Engine" CACHE PATH "Path to Dx12Engine source")

if(NOT TARGET Dx12EngineCore)
	add_subdirectory("${DX12_ENGINE_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}/Dx12Engine")
endif()

include("${CMAKE_CURRENT_SOURCE_DIR}/../cmake/Dx12Editor.cmake")
dx12_add_editor()
