cmake_minimum_required(VERSION 3.16)
project(mpl_firmware C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_library(mpl
    src/rtp.c
    src/generator.c
    src/receiver.c
    src/jitter.c
    src/mixer.c
)
target_include_directories(mpl PUBLIC include)
target_link_libraries(mpl PUBLIC m)

add_executable(mpl-sender tools/mpl_sender.c)
target_link_libraries(mpl-sender PRIVATE mpl)

add_executable(mpl-receiver tools/mpl_receiver.c)
target_link_libraries(mpl-receiver PRIVATE mpl)

add_executable(mpl-tests tests/test_mpl.c)
target_link_libraries(mpl-tests PRIVATE mpl)

enable_testing()
add_test(NAME mpl-tests COMMAND mpl-tests)
