# Build independently of the DOL split, the host and Aurora.
cmake_minimum_required(VERSION 3.20)
project(fe10_campaign LANGUAGES CXX)

add_library(fe10_campaign STATIC campaign.cpp encode.cpp save.cpp fe10_limits.cpp package.cpp)
target_compile_features(fe10_campaign PUBLIC cxx_std_17)
target_include_directories(fe10_campaign PUBLIC . PRIVATE ../include)

add_executable(fe10_campaign_check check.cpp)
target_link_libraries(fe10_campaign_check PRIVATE fe10_campaign)
if(MINGW)
  target_link_options(fe10_campaign_check PRIVATE -municode)
endif()

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  include(CTest)
  if(BUILD_TESTING)
    find_package(Python3 REQUIRED COMPONENTS Interpreter)
    set(example "${CMAKE_CURRENT_SOURCE_DIR}/../../sdk/campaigns/river-post")
    add_executable(fe10_campaign_model_tests model_tests.cpp)
    target_link_libraries(fe10_campaign_model_tests PRIVATE fe10_campaign)
    add_test(NAME campaign_model COMMAND fe10_campaign_model_tests WORKING_DIRECTORY "${example}")
    set(example2 "${example}-2") # the same story in format 2
    add_executable(fe10_campaign_package_tests package_tests.cpp)
    target_link_libraries(fe10_campaign_package_tests PRIVATE fe10_campaign)
    if(MINGW)
      target_link_options(fe10_campaign_package_tests PRIVATE -municode)
    endif()
    add_test(NAME campaign_package
             COMMAND "${Python3_EXECUTABLE}" -I "${CMAKE_CURRENT_SOURCE_DIR}/package_tests.py"
                     "$<TARGET_FILE:fe10_campaign_package_tests>" "$<TARGET_FILE:fe10_campaign_check>"
                     "${example2}" "${example}")
    add_test(NAME campaign_source_2 COMMAND fe10_campaign_check --fe10-limits "${example2}")
    add_test(NAME campaign_source COMMAND fe10_campaign_check --fe10-limits "${example}")
    add_test(NAME campaign_validation
             COMMAND "${Python3_EXECUTABLE}" -I "${CMAKE_CURRENT_SOURCE_DIR}/tests.py"
                     "$<TARGET_FILE:fe10_campaign_check>" "${example}" "${example2}")
  endif()
endif()
