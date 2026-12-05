cmake_minimum_required(VERSION 3.16)
project(Project2 LANGUAGES C CXX)

# =====================================================================
#  DMET502 Project 2 - CMake build (works with MinGW g++ and MSVC)
#
#   MSVC (Visual Studio) : uses the prebuilt GLFW + Assimp in external/
#                          (copied from the course template).
#   MinGW / other        : builds GLFW 3.4 + Assimp 6.0.5 from source, from
#                          external/glfw-src and external/assimp-src (downloaded
#                          if missing). The first build takes a few minutes.
#
#   Quick start:  cmake --preset mingw   then   cmake --build --preset mingw
#   (Project2.sln is an alternative for Visual Studio users.)
#   New .cpp/.h files under src/ are picked up automatically.
# =====================================================================

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # build/<preset>/compile_commands.json: VS Code IntelliSense reads it
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

if(MSVC)
  set(P2_DEFAULT_PREBUILT ON)
else()
  set(P2_DEFAULT_PREBUILT OFF)
endif()
option(P2_USE_PREBUILT_LIBS "Use the prebuilt MSVC x64 GLFW/Assimp in external/" ${P2_DEFAULT_PREBUILT})

if(MINGW)
  add_compile_options(-Wa,-mbig-obj)  # Assimp has very large object files
  add_link_options(-static)           # self-contained exe: no MinGW DLLs needed next to it
endif()

# ------------------------------------------------------------ dependencies
if(P2_USE_PREBUILT_LIBS)
  if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR "The prebuilt libraries are MSVC x64 only. Configure with -DP2_USE_PREBUILT_LIBS=OFF")
  endif()
  add_library(p2_glfw STATIC IMPORTED)
  set_target_properties(p2_glfw PROPERTIES
    IMPORTED_LOCATION "${CMAKE_SOURCE_DIR}/external/glfw/lib/glfw3.lib"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_SOURCE_DIR}/external/glfw/include")
  add_library(p2_assimp SHARED IMPORTED)
  set_target_properties(p2_assimp PROPERTIES
    IMPORTED_IMPLIB "${CMAKE_SOURCE_DIR}/external/assimp/lib/assimp-vc143-mt.lib"
    IMPORTED_LOCATION "${CMAKE_SOURCE_DIR}/external/assimp/bin/assimp-vc143-mt.dll"
    INTERFACE_INCLUDE_DIRECTORIES "${CMAKE_SOURCE_DIR}/external/assimp/include")
  set(P2_GLFW_TARGET p2_glfw)
  set(P2_ASSIMP_TARGET p2_assimp)
else()
  include(FetchContent)
  if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
  endif()
  set(FETCHCONTENT_QUIET OFF)

  # Local copies in external/ are used when present (no download at all).
  # external/assimp-src is Assimp's code only; the official archive also holds
  # ~200 MB of test models, which makes the download very slow.
  if(EXISTS "${CMAKE_SOURCE_DIR}/external/glfw-src/CMakeLists.txt")
    set(FETCHCONTENT_SOURCE_DIR_GLFW "${CMAKE_SOURCE_DIR}/external/glfw-src")
  endif()
  if(EXISTS "${CMAKE_SOURCE_DIR}/external/assimp-src/code/CMakeLists.txt")
    set(FETCHCONTENT_SOURCE_DIR_ASSIMP "${CMAKE_SOURCE_DIR}/external/assimp-src")
  else()
    message(STATUS "external/assimp-src not found: downloading the full Assimp archive (large, see README)")
  endif()

  # GLFW
  set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
  set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
  set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(glfw URL https://github.com/glfw/glfw/archive/refs/tags/3.4.tar.gz)
  FetchContent_MakeAvailable(glfw)

  # Assimp: static, only the importers we need (keeps the build shorter)
  set(BUILD_SHARED_LIBS                    OFF CACHE BOOL "" FORCE)
  set(ASSIMP_BUILD_TESTS                   OFF CACHE BOOL "" FORCE)
  set(ASSIMP_BUILD_ASSIMP_TOOLS            OFF CACHE BOOL "" FORCE)
  set(ASSIMP_BUILD_SAMPLES                 OFF CACHE BOOL "" FORCE)
  set(ASSIMP_INSTALL                       OFF CACHE BOOL "" FORCE)
  set(ASSIMP_NO_EXPORT                     ON  CACHE BOOL "" FORCE)
  set(ASSIMP_WARNINGS_AS_ERRORS            OFF CACHE BOOL "" FORCE)
  set(ASSIMP_INJECT_DEBUG_POSTFIX          OFF CACHE BOOL "" FORCE)
  set(ASSIMP_BUILD_ZLIB                    ON  CACHE BOOL "" FORCE)
  set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
  foreach(fmt OBJ FBX GLTF COLLADA 3DS PLY STL)
    set(ASSIMP_BUILD_${fmt}_IMPORTER ON CACHE BOOL "" FORCE)
  endforeach()
  FetchContent_Declare(assimp URL https://github.com/assimp/assimp/archive/refs/tags/v6.0.5.tar.gz)
  FetchContent_MakeAvailable(assimp)

  set(P2_GLFW_TARGET glfw)
  set(P2_ASSIMP_TARGET assimp::assimp)
endif()

# ------------------------------------------------------------ the game
file(GLOB_RECURSE P2_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_SOURCE_DIR}/src/*.cpp"
  "${CMAKE_SOURCE_DIR}/src/*.c"
  "${CMAKE_SOURCE_DIR}/src/*.h")
file(GLOB P2_SHADERS CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/shaders/*.vert" "${CMAKE_SOURCE_DIR}/shaders/*.frag")

add_executable(Project2 ${P2_SOURCES} ${P2_SHADERS})
target_include_directories(Project2 PRIVATE "${CMAKE_SOURCE_DIR}/src")
# SYSTEM: no warnings from third-party headers (glad, stb, miniaudio, glm)
target_include_directories(Project2 SYSTEM PRIVATE "${CMAKE_SOURCE_DIR}/src/vendor" "${CMAKE_SOURCE_DIR}/external/include")
target_compile_definitions(Project2 PRIVATE GLFW_INCLUDE_NONE NOMINMAX _CRT_SECURE_NO_WARNINGS)
target_link_libraries(Project2 PRIVATE ${P2_GLFW_TARGET} ${P2_ASSIMP_TARGET})
if(WIN32)
  target_link_libraries(Project2 PRIVATE opengl32)
endif()

if(MSVC)
  target_compile_options(Project2 PRIVATE /W3 /utf-8 /bigobj /MP)
  set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Project2)
  set_target_properties(Project2 PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
else()
  target_compile_options(Project2 PRIVATE -Wall -Wextra)
  set_source_files_properties("${CMAKE_SOURCE_DIR}/src/vendor/glad.c" PROPERTIES COMPILE_OPTIONS "-w")
endif()

if(P2_USE_PREBUILT_LIBS)
  # The prebuilt Assimp is a DLL: put it next to the exe.
  add_custom_command(TARGET Project2 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/external/assimp/bin/assimp-vc143-mt.dll"
            "$<TARGET_FILE_DIR:Project2>")
endif()

source_group(TREE "${CMAKE_SOURCE_DIR}" FILES ${P2_SOURCES} ${P2_SHADERS})
