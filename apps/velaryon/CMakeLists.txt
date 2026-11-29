# ---------------------------------------------------------------------------
# VelaryonV3 : application opérateur. main.cpp est la racine de composition
# (ADR-0016) : seul endroit qui connaît les implémentations concrètes
# (banc simulé, afficheurs, pages). Il dépend directement de chaque composant
# qu'il inclut ou nomme.
# ---------------------------------------------------------------------------
if(QT_VERSION_MAJOR EQUAL 6)
    qt_add_executable(VelaryonV3 main.cpp)
else()
    add_executable(VelaryonV3 main.cpp)
endif()

# Les composants sont assemblés par leurs façades (ADR-0018) : startSimulatedBench,
# registerValveControlWidgets, createPageFactories.
target_link_libraries(VelaryonV3 PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    velaryon::data_simulation
    velaryon::plan_window
    velaryon::logic_pages
    velaryon::valve_control_widget
)

target_compile_definitions(VelaryonV3 PRIVATE QT_NO_CAST_FROM_ASCII QT_NO_CAST_TO_ASCII)

# Les sources contiennent des littéraux accentués encodés en UTF-8.
if(MSVC)
    target_compile_options(VelaryonV3 PRIVATE /utf-8)
endif()

# L'exécutable reste à la racine du dossier de build (build/<preset>/VelaryonV3),
# comme avant le découpage en composants.
set_target_properties(VelaryonV3 PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

if(WIN32)
    set_target_properties(VelaryonV3 PROPERTIES WIN32_EXECUTABLE TRUE)

    # Copie les DLL Qt à côté de l'exécutable pour pouvoir le lancer
    # directement (double-clic, bouton Run de l'IDE) sans toucher au PATH.
    get_target_property(_qmake_executable Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
    get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
    find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")
    if(WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET VelaryonV3 POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-translations
                    "$<TARGET_FILE:VelaryonV3>"
            COMMENT "Déploiement des DLL Qt (windeployqt)")
    endif()
elseif(APPLE AND VELARYON_MACOS_BUNDLE)
    set_target_properties(VelaryonV3 PROPERTIES MACOSX_BUNDLE TRUE)
endif()
