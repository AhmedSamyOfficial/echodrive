cmake_minimum_required(VERSION 3.20)
project(EchoDrive VERSION 0.9.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_executable(echodrive src/main.cpp src/game.cpp src/voice.cpp src/settings.cpp src/content.cpp src/spatial_audio.cpp src/audio_runtime.cpp src/audio_assets.cpp src/traffic.cpp src/weather.cpp src/route.cpp src/vehicle_system.cpp src/regions.cpp src/career.cpp src/accessibility.cpp src/scenarios.cpp src/economy.cpp src/telemetry.cpp src/localization.cpp src/ui.cpp src/miniaudio_impl.cpp)
target_include_directories(echodrive PRIVATE include third_party)
if(WIN32)
  target_compile_definitions(echodrive PRIVATE ECHODRIVE_WINDOWS=1 UNICODE _UNICODE)
  target_link_libraries(echodrive PRIVATE ole32 sapi winmm)
endif()
if(MSVC)
  target_compile_options(echodrive PRIVATE /W4 /permissive-)
else()
  target_compile_options(echodrive PRIVATE -Wall -Wextra -Wpedantic)
endif()
install(TARGETS echodrive RUNTIME DESTINATION bin)

# Unit tests for the systems that need no audio, no window and no Windows APIs.
option(ECHODRIVE_BUILD_TESTS "Build the EchoDrive unit tests" ON)
if(ECHODRIVE_BUILD_TESTS)
  enable_testing()
  add_executable(echodrive_tests
    tests/test_main.cpp
    src/localization.cpp
    src/route.cpp
    src/weather.cpp
    src/vehicle_system.cpp
    src/accessibility.cpp
    src/economy.cpp
    src/voice.cpp
    src/content.cpp
    src/regions.cpp
  )
  target_include_directories(echodrive_tests PRIVATE include third_party)
  if(MSVC)
    target_compile_options(echodrive_tests PRIVATE /W4 /permissive-)
  else()
    target_compile_options(echodrive_tests PRIVATE -Wall -Wextra -Wpedantic)
  endif()
  add_test(NAME echodrive_tests COMMAND echodrive_tests)
endif()
