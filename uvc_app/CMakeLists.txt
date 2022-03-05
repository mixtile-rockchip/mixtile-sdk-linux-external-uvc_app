cmake_minimum_required(VERSION 2.8.0 FATAL_ERROR)
set(CMAKE_CXX_STANDARD 11)
add_definitions(-DDBUG)
add_definitions(-g)
PROJECT(rk_mpi_uvc)
include(FindPkgConfig)

include_directories(uvc)
include_directories(uvc/cJSON)
include_directories(${PROJECT_SOURCE_DIR}/include)

set(LIB_SOURCE
    uvc/uvc-gadget.c
    uvc/uvc_video.cpp
    uvc/yuv.c
    uvc/uvc_control.cpp
    uvc/uvc_process.cpp
    uvc/uvc_mpi_config.c
    uvc/uvc_mpi_venc.cpp
    uvc/uvc_mpi_vi.cpp
    uvc/uvc_mpi_vpss.cpp
    uvc/uevent.c
    uvc/drm.c
    uvc/uvc_configfs.c
    uvc/camera_control.cpp
    uvc/camera_pu_control.cpp
    uvc/cJSON/cJSON.c
)

set(SOURCE
    main.c
    ${LIB_SOURCE}
)

set(RK_MPI_UVC_DEPENDENT_LIBS
    pthread
    drm
    rt
    rga
)

set(RK_MPI_UVC_INC
    ${CMAKE_CURRENT_SOURCE_DIR}/uvc/
)

add_definitions(-fno-rtti)
SET(RK_MPI_UVC_DEPENDENT_LIBS
    ${RK_MPI_UVC_DEPENDENT_LIBS}
    rockit
)

ADD_EXECUTABLE(rk_mpi_uvc ${SOURCE})
target_link_libraries(rk_mpi_uvc ${RK_MPI_UVC_DEPENDENT_LIBS})

install(DIRECTORY ./uvc DESTINATION include
        FILES_MATCHING PATTERN "*.h")

install(TARGETS rk_mpi_uvc DESTINATION bin)
install(FILES uvc_mpi_cfg.conf DESTINATION share)
install(DIRECTORY . DESTINATION bin
        FILES_MATCHING PATTERN "*.sh"
        PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE
        GROUP_READ GROUP_WRITE GROUP_EXECUTE
        WORLD_READ WORLD_WRITE WORLD_EXECUTE)
