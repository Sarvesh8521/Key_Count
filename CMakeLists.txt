cmake_minimum_required(VERSION 3.24)

project(KeyScope
    VERSION 0.1.0
    DESCRIPTION "Local-only keyboard usage analytics for desktop keyboards"
    LANGUAGES CXX)

option(KEYSCOPE_BUILD_TESTS "Build KeyScope unit tests" ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(CompilerOptions)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets)
find_package(SQLite3 REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

set(KEYSCOPE_PUBLIC_HEADERS
    include/keyscope/analytics/AnalyticsEngine.hpp
    include/keyscope/core/IAutoStartManager.hpp
    include/keyscope/core/IKeyboardDeviceProvider.hpp
    include/keyscope/core/IKeyboardLayoutMapper.hpp
    include/keyscope/core/IKeyboardMonitor.hpp
    include/keyscope/core/IKeyStatsRepository.hpp
    include/keyscope/core/KeyEvent.hpp
    include/keyscope/core/KeyboardDevice.hpp
    include/keyscope/core/KeyboardLayout.hpp
    include/keyscope/core/KeyStats.hpp
    include/keyscope/core/Session.hpp
    include/keyscope/database/DatabaseManager.hpp
    include/keyscope/database/SQLiteKeyStatsRepository.hpp
    include/keyscope/input_hooks/KeyboardEventDispatcher.hpp
    include/keyscope/keyboard_mapper/GenericKeyboardLayoutMapper.hpp
    include/keyscope/keyboard_mapper/StandardKeyboardLayouts.hpp
    include/keyscope/platform/IPlatformServices.hpp
    include/keyscope/services/ApplicationController.hpp
    include/keyscope/services/TrayBackgroundService.hpp
    include/keyscope/ui/KeyboardWidget.hpp
    include/keyscope/ui/MainWindow.hpp
    include/keyscope/utils/Config.hpp
    include/keyscope/utils/Error.hpp
    include/keyscope/utils/Logger.hpp
    include/keyscope/utils/ThreadSafeQueue.hpp
    include/keyscope/utils/Time.hpp)

set(KEYSCOPE_SOURCES
    src/analytics/AnalyticsEngine.cpp
    src/database/DatabaseManager.cpp
    src/database/SQLiteKeyStatsRepository.cpp
    src/input_hooks/KeyboardEventDispatcher.cpp
    src/keyboard_mapper/GenericKeyboardLayoutMapper.cpp
    src/keyboard_mapper/StandardKeyboardLayouts.cpp
    src/platform/PlatformServices.cpp
    src/services/ApplicationController.cpp
    src/services/TrayBackgroundService.cpp
    src/ui/KeyboardWidget.cpp
    src/ui/MainWindow.cpp
    src/utils/Config.cpp
    src/utils/Error.cpp
    src/utils/Logger.cpp
    src/utils/Time.cpp
    assets/resources.qrc)

if(WIN32)
    list(APPEND KEYSCOPE_PUBLIC_HEADERS
    include/keyscope/platform/windows/WindowsKeyboardDeviceProvider.hpp
        include/keyscope/platform/windows/WindowsKeyboardLayoutMapper.hpp
        include/keyscope/platform/windows/WindowsAutoStartManager.hpp
        include/keyscope/platform/windows/WindowsKeyboardMonitor.hpp)
    list(APPEND KEYSCOPE_SOURCES
        src/platform/windows/WindowsKeyboardDeviceProvider.cpp
        src/platform/windows/WindowsKeyboardLayoutMapper.cpp
        src/platform/windows/WindowsAutoStartManager.cpp
        src/platform/windows/WindowsKeyboardMonitor.cpp)
endif()

add_library(keyscope_lib STATIC
    ${KEYSCOPE_PUBLIC_HEADERS}
    ${KEYSCOPE_SOURCES})
add_library(KeyScope::lib ALIAS keyscope_lib)

target_include_directories(keyscope_lib
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>)

target_link_libraries(keyscope_lib
    PUBLIC
        Qt6::Widgets
        SQLite::SQLite3
        spdlog::spdlog
        nlohmann_json::nlohmann_json)

if(WIN32)
    target_link_libraries(keyscope_lib PUBLIC user32 advapi32)
endif()

keyscope_apply_compiler_options(keyscope_lib)

add_executable(keyscope WIN32 src/main.cpp)
target_link_libraries(keyscope PRIVATE KeyScope::lib)
keyscope_apply_compiler_options(keyscope)

if(KEYSCOPE_BUILD_TESTS)
    include(CTest)
    add_executable(keyscope_tests
        tests/unit/analytics_tests.cpp)
    target_link_libraries(keyscope_tests PRIVATE KeyScope::lib)
    keyscope_apply_compiler_options(keyscope_tests)
    add_test(NAME keyscope_tests COMMAND keyscope_tests)
endif()

install(TARGETS keyscope RUNTIME DESTINATION bin)
install(DIRECTORY assets/ DESTINATION share/keyscope/assets)

set(CPACK_PACKAGE_NAME "KeyScope")
set(CPACK_PACKAGE_VENDOR "KeyScope")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY ${PROJECT_DESCRIPTION})
if(WIN32)
    set(CPACK_GENERATOR "ZIP")
else()
    set(CPACK_GENERATOR "TGZ")
endif()
include(CPack)
