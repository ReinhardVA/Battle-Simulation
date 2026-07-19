file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "Source/Core/*.cpp" "Source/Core/*.h")

add_library(Core STATIC ${CORE_SOURCES} "Source/Core/Vector2.h" "Source/Core/Vector2.cpp")
target_include_directories(Core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Source)

set(SFML_ROOT "C:/Libraries/SFML-3.0.2")
set(SFML_DIR "${SFML_ROOT}/lib/cmake/SFML")
find_package(SFML 3.0.2 COMPONENTS Graphics Window System REQUIRED)

target_link_libraries(Core PUBLIC SFML::Graphics SFML::Window SFML::System)