cmake_minimum_required(VERSION 3.16)

project(KJ_GO VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Multimedia Sql)

qt_standard_project_setup(REQUIRES 6.10)

# Content of downloaded design from Figma to Qt or similar
if (EXISTS "${CMAKE_CURRENT_LIST_DIR}/importedcontent/CMakeLists.txt")
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/importedcontent)
endif()

qt_add_executable(appKJ_GO
    main.cpp
    src/audio/kana_player.h
    src/audio/kana_player.cpp
    src/study/study_store.h
    src/study/study_store.cpp
    src/game/domain/memory_board.h
    src/game/domain/memory_board.cpp
    src/game/application/vocab_dealer.h
    src/game/application/vocab_dealer.cpp
    src/game/infrastructure/study_vocab_catalog.h
    src/game/infrastructure/study_vocab_catalog.cpp
    src/game/presentation/memory_card_model.h
    src/game/presentation/memory_card_model.cpp
    src/game/presentation/memory_match_game.h
    src/game/presentation/memory_match_game.cpp
    src/game/domain/mole_field.h
    src/game/domain/mole_field.cpp
    src/game/domain/whack_tier.h
    src/game/application/mole_dealer.h
    src/game/application/mole_dealer.cpp
    src/game/presentation/mole_hole_model.h
    src/game/presentation/mole_hole_model.cpp
    src/game/presentation/whack_mole_game.h
    src/game/presentation/whack_mole_game.cpp
    src/game/domain/bluff_round.h
    src/game/domain/bluff_round.cpp
    src/game/presentation/bluff_drop_model.h
    src/game/presentation/bluff_drop_model.cpp
    src/game/presentation/bluff_game.h
    src/game/presentation/bluff_game.cpp
    src/game/domain/spell_round.h
    src/game/domain/spell_round.cpp
    src/game/presentation/spell_game.h
    src/game/presentation/spell_game.cpp
)

target_include_directories(appKJ_GO PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_compile_definitions(appKJ_GO PRIVATE KJ_GO_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}")

set_source_files_properties(qml/theme/Theme.qml PROPERTIES
    QT_QML_SINGLETON_TYPE TRUE
)

qt_add_qml_module(appKJ_GO
    URI KJ_GO
    NO_GENERATE_EXTRA_QMLDIRS
    QML_FILES
        qml/Main.qml
        qml/shell/AppShell.qml
        qml/shell/AppTopBar.qml
        qml/shell/AppSideBar.qml
        qml/theme/Theme.qml
        qml/theme/LightPalette.qml
        qml/theme/DarkPalette.qml
        qml/components/KanaCell.qml
        qml/components/ScriptToggle.qml
        qml/components/Kbd.qml
        qml/modules/gojuon/PosCatalog.qml
        qml/modules/gojuon/KanaOverviewPage.qml
        qml/modules/gojuon/FlashcardPage.qml
        qml/modules/gojuon/VocabPage.qml
        qml/modules/gojuon/ProgressPage.qml
        qml/modules/game/GamePage.qml
        qml/modules/game/MemoryMatchPage.qml
        qml/modules/game/MemorySetup.qml
        qml/modules/game/MemoryTierButton.qml
        qml/modules/game/MemoryBoard.qml
        qml/modules/game/MemoryCard.qml
        qml/modules/game/MemoryResult.qml
        qml/modules/game/WhackMolePage.qml
        qml/modules/game/WhackSetup.qml
        qml/modules/game/WhackBoard.qml
        qml/modules/game/WhackHole.qml
        qml/modules/game/WhackResult.qml
        qml/modules/game/BluffPage.qml
        qml/modules/game/BluffSetup.qml
        qml/modules/game/BluffResult.qml
        qml/modules/game/SpellPage.qml
        qml/modules/game/SpellSetup.qml
        qml/modules/game/SpellResult.qml
    RESOURCES
        qml/theme/qmldir
        qml/shell/qmldir
        qml/components/qmldir
        qml/modules/gojuon/qmldir
        qml/modules/game/qmldir
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
set_target_properties(appKJ_GO PROPERTIES
#    MACOSX_BUNDLE_GUI_IDENTIFIER com.example.appKJ_GO
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

file(GLOB KANA_AUDIO_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/audio/seion/*.mp3"
    "${CMAKE_CURRENT_SOURCE_DIR}/audio/dakuon/*.mp3"
    "${CMAKE_CURRENT_SOURCE_DIR}/audio/handakuon/*.mp3"
    "${CMAKE_CURRENT_SOURCE_DIR}/audio/yoon/*.mp3"
)

qt_add_resources(appKJ_GO "kana_audio"
    PREFIX "/qt/qml/KJ_GO"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}"
    FILES ${KANA_AUDIO_FILES}
)

set(GAME_AUDIO_FILES
    "${CMAKE_CURRENT_SOURCE_DIR}/audio/game/whack-correct.mp3"
    "${CMAKE_CURRENT_SOURCE_DIR}/audio/game/whack-wrong.mp3"
    "${CMAKE_CURRENT_SOURCE_DIR}/audio/game/match-correct.mp3"
    "${CMAKE_CURRENT_SOURCE_DIR}/audio/game/match-wrong.mp3"
    "${CMAKE_CURRENT_SOURCE_DIR}/audio/game/spell-wrong.mp3"
)

qt_add_resources(appKJ_GO "game_audio"
    PREFIX "/qt/qml/KJ_GO"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}"
    FILES ${GAME_AUDIO_FILES}
)

qt_add_resources(appKJ_GO "study_seed"
    PREFIX "/study"
    BASE "${CMAKE_CURRENT_SOURCE_DIR}/data"
    FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/data/seed_ja_seion.json"
)

target_link_libraries(appKJ_GO
    PRIVATE Qt6::Quick Qt6::Multimedia Qt6::Sql
)

install(TARGETS appKJ_GO
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
