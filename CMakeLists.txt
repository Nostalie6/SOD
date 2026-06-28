cmake_minimum_required(VERSION 3.16)

###############################################################################
# Application related definitions
###############################################################################
set(TARGET_NAME         best)
set(MAIN                best.c)

###############################################################################
# CMake pre initialization
###############################################################################

include($ENV{GAP_SDK_HOME}/utils/cmake/setup.cmake)

###############################################################################
# Application's kconfig options
###############################################################################

set(NNTOOL_SCRIPT ${CMAKE_SOURCE_DIR}/model/nntool_script)

###############################################################################
# NNTool Variables 
###############################################################################

autotiler_define_gen_names(${TARGET_NAME})

nntool_setup(${TARGET_NAME})
autotiler_setup(${TARGET_NAME})

###############################################################################
# Application dependencies
###############################################################################

set(CUSTOM_INC          custom_include)
include_directories(custom_include)
set(COMMON_INC          custom_include/common)
include_directories(custom_include/common)
set(DEVICE_INC          custom_include/device)
include_directories(custom_include/device)
set(CAMERA_INC          custom_include/device/camera_hm0360)
include_directories(custom_include/device/camera_hm0360)
set(UART_INC            custom_include/device/uart)
include_directories(custom_include/device/uart)
set(SD_INC            custom_include/device/sd_card)
include_directories(custom_include/device/sd_card)
set(YOLO_INC            custom_include/NN/YOLO)
include_directories(custom_include/NN/YOLO)

file(GLOB COMMON_SRC  "${COMMON_INC}/*.c")
file(GLOB DEVICE_SRC  "${DEVICE_INC}/*.c")
file(GLOB CAMERA_SRC  "${CAMERA_INC}/*.c")
file(GLOB UART_SRC    "${UART_INC}/*.c")
file(GLOB SD_SRC      "${SD_INC}/*.c")
file(GLOB YOLO_SRC    "${YOLO_INC}/*.c")

list(APPEND TARGET_SRCS ${MAIN}
                        ${CNN_LIB}
                        ${CONFIG_MODEL_BUILDDIR}/${KERNEL_C}
                        ${CONFIG_MODEL_BUILDDIR}/${CONFIG_NNTOOL_EXPRESSIONS_SRC}
                        ${COMMON_SRC}
                        ${DEVICE_SRC}
                        ${CAMERA_SRC}
                        ${UART_SRC}
                        ${SD_SRC}
                        ${YOLO_SRC}
)

list(APPEND TARGET_INCS -I.
                        -I${TILER_INC}
                        -I${TILER_EMU_INC}
                        -I$ENV{GAP_SDK_HOME}/libs/gap_lib/include
                        -I$ENV{GAP_SDK_HOME}/utils/power_meas_utils
                          ${CNN_LIB_INCLUDE}
                        -I${CMAKE_CURRENT_BINARY_DIR}/${CONFIG_MODEL_BUILDDIR}
                        -I${CMAKE_CURRENT_SOURCE_DIR}
                        -I${CUSTOM_INC}
                        -I${COMMON_INC}
                        -I${DEVICE_INC}
                        -I${CAMERA_INC}
                        -I${UART_INC}
                        -I${SD_INC}
                        -I${YOLO_INC}
)

list(APPEND TARGET_CFLAGS   -O3)

set(FREQ_CL 370)
set(FREQ_FC 370)
set(FREQ_PE 370)

message(STATUS "Clock speeds - Cluster ${FREQ_CL} FC ${FREQ_FC} Peripheral ${FREQ_PE}")
# math(EXPR FREQ_CL ${CONFIG_FREQUENCY_CLUSTER}/1000000 OUTPUT_FORMAT DECIMAL)
# math(EXPR FREQ_FC ${CONFIG_FREQUENCY_FC}/1000000 OUTPUT_FORMAT DECIMAL)
# math(EXPR FREQ_PE ${CONFIG_FREQUENCY_PERIPH}/1000000 OUTPUT_FORMAT DECIMAL)

list(APPEND TARGET_PREPROCESSOR -DPERF
                                -DAT_MODEL_PREFIX=${MODEL_PREFIX}
                                -DSTACK_SIZE=${CONFIG_CL_MASTER_CORE_STACK_SIZE}
                                -DSLAVE_STACK_SIZE=${CONFIG_CLUSTER_SLAVE_STACK_SIZE}
                                -DFREQ_CL=${FREQ_CL}
                                -DFREQ_FC=${FREQ_FC}
                                -DFREQ_PE=${FREQ_PE})

project(${TARGET_NAME} C ASM)
add_executable(${TARGET_NAME} ${TARGET_SRCS})

target_compile_options(${TARGET_NAME} PUBLIC   ${TARGET_CFLAGS}
                                               ${TARGET_INCS}
                                               ${TARGET_PREPROCESSOR})


###############################################################################
# CMake post initialization
###############################################################################
setupos(${TARGET_NAME})
