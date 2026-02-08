cmake_minimum_required(VERSION 3.16)
project(untitled10)

set(CMAKE_CXX_STANDARD 20)

include_directories(${CMAKE_SOURCE_DIR}/include)

add_executable(untitled10
    main.cpp
    src/random_stream_gen.cpp
    src/hash_func_gen.cpp
    src/hyper_log_log.cpp
)

add_executable(hyperloglog_experiment
    src/experiment.cpp
    src/random_stream_gen.cpp
    src/hash_func_gen.cpp
    src/hyper_log_log.cpp
    src/hyper_log_log_improved.cpp
)
