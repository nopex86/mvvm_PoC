# ---------------------------------------------------------------------------
# velaryon_add_demo : exécutable de démo d'un composant d'IHM (ADR-0016, ADR-0019).
#
#   velaryon_add_demo(<nom>
#       SOURCES <fichiers...>
#       LIBRARIES <cibles...>)
#
# - sans effet si VELARYON_BUILD_DEMOS est OFF ;
# - exécutable produit à la racine du dossier de build, à côté de l'application :
#   les démos partagent les DLL Qt déployées par windeployqt ;
# - les déploiements (application et démos) passent par un pool Ninja de taille 1
#   (velaryon_qt_deploy) : deux windeployqt ne copient jamais en même temps.
# ---------------------------------------------------------------------------
set_property(GLOBAL APPEND PROPERTY JOB_POOLS velaryon_qt_deploy=1)

function(velaryon_add_demo name)
    if(NOT VELARYON_BUILD_DEMOS)
        return()
    endif()
    cmake_parse_arguments(PARSE_ARGV 1 DEMO "" "" "SOURCES;LIBRARIES")

    if(QT_VERSION_MAJOR EQUAL 6)
        qt_add_executable(${name} ${DEMO_SOURCES})
    else()
        add_executable(${name} ${DEMO_SOURCES})
    endif()
    target_link_libraries(${name} PRIVATE Qt${QT_VERSION_MAJOR}::Widgets ${DEMO_LIBRARIES})
    target_compile_definitions(${name} PRIVATE QT_NO_CAST_FROM_ASCII QT_NO_CAST_TO_ASCII)
    if(MSVC)
        target_compile_options(${name} PRIVATE /utf-8)
    endif()
    velaryon_deploy_qt(${name})
endfunction()

# Place l'exécutable à la racine du dossier de build et y copie les DLL Qt (Windows).
function(velaryon_deploy_qt target)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
        JOB_POOL_LINK velaryon_qt_deploy)
    if(WIN32)
        set_target_properties(${target} PROPERTIES WIN32_EXECUTABLE TRUE)
        get_target_property(_qmake_executable Qt${QT_VERSION_MAJOR}::qmake IMPORTED_LOCATION)
        get_filename_component(_qt_bin_dir "${_qmake_executable}" DIRECTORY)
        find_program(WINDEPLOYQT_EXECUTABLE windeployqt HINTS "${_qt_bin_dir}")
        if(WINDEPLOYQT_EXECUTABLE)
            add_custom_command(TARGET ${target} POST_BUILD
                COMMAND "${WINDEPLOYQT_EXECUTABLE}" --no-translations "$<TARGET_FILE:${target}>"
                COMMENT "Déploiement des DLL Qt pour ${target} (windeployqt)")
        endif()
    endif()
endfunction()
