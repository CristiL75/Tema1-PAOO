cmake_minimum_required(VERSION 3.5)
project(FinancialPortfolio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_SOURCE_DIR}/include)

# Option to enable a demonstration of a BAD (shallow) copy constructor.
# This is OFF by default. If enabled it will compile a shallow-copy version
# of Portfolio's copy-constructor to illustrate the double-delete problem.
option(DEMO_BAD_COPY "Enable demo of bad shallow copy that leads to double delete" OFF)
if(DEMO_BAD_COPY)
    add_compile_definitions(DEMO_BAD_COPY)
endif()

file(GLOB SRC_FILES ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(FinancialPortfolio ${SRC_FILES})

# Put the executable in the build/ directory (CMAKE_BINARY_DIR is the build folder when running cmake from build)
set_target_properties(FinancialPortfolio PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
