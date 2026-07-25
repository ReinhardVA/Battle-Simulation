### APP

# Source klasöründeki tüm .cpp/.h dosyalarını otomatik bul
file(GLOB_RECURSE APP_SOURCES CONFIGURE_DEPENDS "Source/*.cpp" "Source/*.h")

add_executable(App
    Main.cpp
    ${APP_SOURCES}
 "Source/SimulationLayer.cpp" "Source/SimulationLayer.h" "Source/Unit.cpp" "Source/Unit.h"  "Source/SpatialGrid.h" "Source/SpatialGrid.cpp" "Source/ScopeTimer.h" "Source/ScopeTimer.cpp")

target_link_libraries(App PRIVATE Core)
# --- SFML DLL'lerini exe'nin yanına kopyala ---
set(SFML_BIN_DIR "C:/Libraries/SFML-3.0.2/bin")
file(GLOB SFML_DLLS "${SFML_BIN_DIR}/*.dll")

if(SFML_DLLS)
    add_custom_command(TARGET App POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${SFML_DLLS}
        $<TARGET_FILE_DIR:App>
    )
else()
    message(WARNING "DIKKAT: ${SFML_BIN_DIR} yolunda hic DLL bulunamadi!")
endif()