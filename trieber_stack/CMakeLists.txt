cmake_minimum_required(VERSION 3.10)

project(LockFreeStackExample LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SOURCES
    main.cpp
)

add_executable(main ${SOURCES})

target_link_libraries(main PRIVATE pthread atomic)
