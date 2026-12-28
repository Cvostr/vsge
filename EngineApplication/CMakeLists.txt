cmake_minimum_required (VERSION 3.14)

project ("EngineApplication")


set(CMAKE_CXX_STANDARD 17)

include_directories("./" REQUIRED)
include_directories(../Engine REQUIRED)
include_directories("../vendor/headers/bullet" REQUIRED)
include_directories("../vendor/headers/" REQUIRED)
include_directories("../vendor/headers/mpi" REQUIRED)

set(SRC_FILES 
                main.cpp
                Layers/MainLayer.cpp
                Layers/Graphics/VulkanLayer.cpp
                Misc/ArgsParser.cpp
                Misc/ManifestParser.cpp)

set(HEADER_FILES 
              )

add_executable (EngineApplication ${SRC_FILES} ${HEADER_FILES})

target_link_libraries(EngineApplication Engine)	


IF (WIN32)
set(STATIC_LIBS_DIR  ${CMAKE_SOURCE_DIR}/vendor/static-x64/win)
#Static Libs linkage
file(COPY ${STATIC_LIBS_DIR}/openal/OpenAL32.dll DESTINATION ${CMAKE_BINARY_DIR}/EngineApplication)
file(COPY ${STATIC_LIBS_DIR}/SDL2/SDL2.dll DESTINATION ${CMAKE_BINARY_DIR}/EngineApplication)

target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/SDL2/SDL2.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/SDL2/SDL2main.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/vulkan/vulkan-1.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/freetype/freetype.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/openal/OpenAL32.lib)

if (CMAKE_BUILD_TYPE MATCHES Release OR CMAKE_BUILD_TYPE MATCHES RelWithDebInfo)
#bullet
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/BulletCollision.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/BulletDynamics.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/BulletSoftBody.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/LinearMath.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/mpi/mpi.lib)
ENDIF()

if (CMAKE_BUILD_TYPE MATCHES Debug)
#bullet
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/BulletCollision_Debug.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/BulletDynamics_Debug.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/BulletSoftBody_Debug.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/LinearMath_Debug.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/mpi/mpid.lib)
ENDIF()

#Win32 libs
target_link_libraries(EngineApplication Winmm.lib)
target_link_libraries(EngineApplication Setupapi.lib)
target_link_libraries(EngineApplication Version.lib)
target_link_libraries(EngineApplication Imm32.lib)
target_link_libraries(EngineApplication Bcrypt.lib)
target_link_libraries(EngineApplication ws2_32.lib)

target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/mono/libmono-static-sgen.lib)

ENDIF()

target_link_libraries(EngineApplication Engine)

IF(UNIX)
set(STATIC_LIBS_DIR  ${CMAKE_SOURCE_DIR}/vendor/static-x64/linux)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/openal/libopenal.a)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/SDL2/libSDL2.a)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/SDL2/libSDL2main.a)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/vulkan/vulkan-1.lib)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/freetype/libfreetype.a)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/assimp/libassimp.a)

#bullet3 libs should be in this correct order
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/libBulletSoftBody.a)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/libBulletDynamics.a)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/libBulletCollision.a)
target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/bullet/libLinearMath.a)

target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/mpi/libmpi.a)

target_link_libraries(EngineApplication sndio)
target_link_libraries(EngineApplication ${CMAKE_DL_LIBS})
target_link_libraries(EngineApplication pthread)
#Freetype2 dependency
target_link_libraries(EngineApplication harfbuzz)

target_link_libraries(EngineApplication ${STATIC_LIBS_DIR}/mono/libmonosgen-2.0.a)
target_link_libraries(EngineApplication z)

ENDIF()