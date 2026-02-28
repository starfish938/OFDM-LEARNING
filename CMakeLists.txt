cmake_minimum_required(VERSION 3.10)
project(OFDM)


set(FFTW_LIBRARIES "C:/Users/Magewell/Desktop/EE/OFDM/lib") 
set(FFTW_INCLUDE_DIR "C:/Users/Magewell/Desktop/EE/OFDM/lib")
set(SOURCES src/main.cpp src/transmitter.cpp src/channel.cpp src/receiver.cpp src/sensing.cpp)

# 添加可执行文件
add_executable(siso ${SOURCES})

# 链接 FFTW
target_link_libraries(siso ${FFTW_LIBRARIES}/libfftw3-3.dll.a)
target_include_directories(siso PRIVATE ${FFTW_INCLUDE_DIRS})
target_compile_options(siso PRIVATE ${FFTW_CFLAGS_OTHER})

add_custom_command(TARGET siso POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${FFTW_LIBRARIES}/libfftw3-3.dll"
        $<TARGET_FILE_DIR:siso>
)