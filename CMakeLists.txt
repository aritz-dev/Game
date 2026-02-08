# CMakeList.txt: proyecto de CMake para Game, incluya el origen y defina
# la lógica específica del proyecto aquí.
#
cmake_minimum_required (VERSION 3.10)

# Habilite Recarga activa para los compiladores de MSVC si se admiten.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("Game")

# Agregue un origen al ejecutable de este proyecto.
add_executable (Game "src/Game.cpp"   "src/Main.cpp" "src/Game.h" "src/Renderer.cpp" "src/Renderer.h" "src/Timer.cpp" "src/Timer.h" "src/Player.cpp" "src/Player.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Game PROPERTY CXX_STANDARD 20)
endif()

# TODO: Agregue pruebas y destinos de instalación si es necesario.

# 1.- Incluir headers
target_include_directories(Game PRIVATE "${CMAKE_SOURCE_DIR}/lib/SDL3/include")

# 2.- Enlazar librerías
target_link_libraries(Game PRIVATE "${CMAKE_SOURCE_DIR}/lib/SDL3/lib/x64/SDL3.lib")

# 3.- copiar automaticamente los dll al lado del .exe
add_custom_command(TARGET Game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/lib/SDL3/lib/x64/SDL3.dll"
        "$<TARGET_FILE_DIR:Game>"
)