cmake_minimum_required(VERSION 3.20)
project(Regulenta VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(REGULENTA_BUILD_TESTS "Build Regulenta host tests" OFF)
option(REGULENTA_BUILD_ARCHIVED_TESTS "Build preserved module oracle tests" OFF)
option(REGULENTA_BUILD_INT128_REFERENCE_TESTS "Build optional compiler-extension oracle tests" OFF)
option(REGULENTA_BUILD_EXAMPLES "Build Regulenta examples" OFF)
option(REGULENTA_STRICT_WARNINGS "Enable strict warnings on Regulenta-owned targets" ON)

function(regulenta_require_c99 target)
  set_target_properties(${target} PROPERTIES
      C_STANDARD 99
      C_STANDARD_REQUIRED ON
      C_EXTENSIONS OFF)
  target_compile_features(${target} PRIVATE c_std_99)
endfunction()

set(REGULENTA_SOURCES
    src/backoff_deterministic_jitter_u32.c
    src/backoff_fibonacci_u32.c
    src/backoff_retry_count_fit_u32.c
    src/backoff_total_delay_u32.c
    src/classify_hysteresis_u32.c
    src/control_output_slew_i32.c
    src/counter_leaky_u32.c
    src/deadzone_soft_q.c
    src/debounce_majority_bool.c
    src/debounce_time_bool.c
    src/event_rate_limit_u32.c
    src/event_refractory_gate_u32.c
    src/foldback_clip_i32.c
    src/glitch_count_u32.c
    src/hysteresis_symmetric_i32.c
    src/input_majority7_bool.c
    src/output_min_on_enforce_bool.c
    src/pid_bumpless_transfer_q.c
    src/pid_derivative_on_measurement_q.c
    src/pid_tune_ty_pi_q.c
    src/pid_tune_ty_pid_q.c
    src/pid_tune_zn_pi_q.c
    src/pid_tune_zn_pid_q.c
    src/quantize_deadzone_i32.c
    src/queue_hysteresis_state_u32.c
    src/retry_backoff_exponential_u32.c
    src/retry_backoff_linear_u32.c
    src/state_majority3_u32.c
    src/state_majority5_u32.c
    src/threshold_otsu_hint_u32.c
    src/threshold_release_time_u32.c
    src/threshold_sensitivity_q.c
    src/threshold_specificity_hint_q.c
    src/threshold_triangle_hint_u32.c
    src/watchdog_task_all_alive_u32.c
    src/weighted_choice_threshold_u32.c
)

add_library(regulenta STATIC ${REGULENTA_SOURCES})
add_library(Regulenta::Regulenta ALIAS regulenta)
set_target_properties(regulenta PROPERTIES
    EXPORT_NAME Regulenta
    C_STANDARD 99
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF)
target_compile_features(regulenta PUBLIC c_std_99)
target_include_directories(regulenta PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
if(REGULENTA_STRICT_WARNINGS)
  if(MSVC)
    target_compile_options(regulenta PRIVATE /W4 /WX)
  else()
    target_compile_options(regulenta PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()

install(TARGETS regulenta EXPORT RegulentaTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/regulenta DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT RegulentaTargets FILE RegulentaTargets.cmake NAMESPACE Regulenta::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Regulenta)
configure_package_config_file(cmake/RegulentaConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/RegulentaConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Regulenta)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/RegulentaConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/RegulentaConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/RegulentaConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Regulenta)

if(REGULENTA_BUILD_EXAMPLES)
  add_executable(regulenta_basic_debounce examples/basic_debounce.c)
  target_link_libraries(regulenta_basic_debounce PRIVATE Regulenta::Regulenta)
  regulenta_require_c99(regulenta_basic_debounce)
  if(REGULENTA_STRICT_WARNINGS)
    if(MSVC)
      target_compile_options(regulenta_basic_debounce PRIVATE /W4 /WX)
    else()
      target_compile_options(regulenta_basic_debounce PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
  endif()
endif()

if(REGULENTA_BUILD_TESTS)
  enable_language(CXX)
  enable_testing()
  file(GLOB REGULENTA_PUBLIC_HEADERS CONFIGURE_DEPENDS
       "${CMAKE_CURRENT_SOURCE_DIR}/include/regulenta/*.h")
  file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
  file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "")
  foreach(header IN LISTS REGULENTA_PUBLIC_HEADERS)
    get_filename_component(header_name "${header}" NAME)
    get_filename_component(stem "${header}" NAME_WE)
    set(header_source "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${stem}.c")
    file(WRITE "${header_source}"
         "#include <regulenta/${header_name}>\nint main(void) { return 0; }\n")
    set(header_target "regulenta_header_${stem}")
    add_executable(${header_target} "${header_source}")
    target_link_libraries(${header_target} PRIVATE Regulenta::Regulenta)
    regulenta_require_c99(${header_target})
    if(REGULENTA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options(${header_target} PRIVATE /W4 /WX)
      else()
        target_compile_options(${header_target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
      endif()
    endif()
    add_test(NAME "Regulenta_header_${stem}" COMMAND ${header_target})
    file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp"
         "#include <regulenta/${header_name}>\n")
  endforeach()
  file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp"
       "int main() { return regulenta_watchdog_task_all_alive_u32(1u, 1u) ? 0 : 1; }\n")
  add_executable(regulenta_all_headers_cpp "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp")
  target_link_libraries(regulenta_all_headers_cpp PRIVATE Regulenta::Regulenta)
    if(MSVC)
      target_compile_options(regulenta_all_headers_cpp PRIVATE /UNDEBUG)
    else()
      target_compile_options(regulenta_all_headers_cpp PRIVATE -UNDEBUG)
    endif()
  if(REGULENTA_STRICT_WARNINGS)
    if(MSVC)
        target_compile_options(regulenta_all_headers_cpp PRIVATE /W4 /WX)
    else()
        target_compile_options(regulenta_all_headers_cpp PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
  endif()
  add_test(NAME Regulenta_all_headers_cpp COMMAND regulenta_all_headers_cpp)

  include(CheckCSourceCompiles)
  check_c_source_compiles("int main(void) { __extension__ typedef unsigned __int128 u128; return (int)(u128)1; }" REGULENTA_HAVE_INT128)
  file(GLOB REGULENTA_TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")
  foreach(test_source IN LISTS REGULENTA_TEST_SOURCES)
    get_filename_component(stem "${test_source}" NAME_WE)
    if(stem STREQUAL "pid_integral_clamp_q_test_redundancy")
      message(STATUS "Skipping preserved orphan test: no corresponding public API or implementation")
      continue()
    endif()
    file(READ "${test_source}" test_contents)
    if(test_contents MATCHES "__int128|__uint128_t" AND NOT REGULENTA_HAVE_INT128)
      message(STATUS "Skipping optional wide integer oracle on this compiler: ${test_source}")
      continue()
    endif()
    string(SHA1 test_hash "${test_source}")
    string(SUBSTRING "${test_hash}" 0 12 test_id)
    set(test_target "regulenta_test_${test_id}")
    add_executable(${test_target} "${test_source}")
    target_link_libraries(${test_target} PRIVATE Regulenta::Regulenta)
    regulenta_require_c99(${test_target})
    if(MSVC)
      target_compile_options(${test_target} PRIVATE /UNDEBUG)
    else()
      target_compile_options(${test_target} PRIVATE -UNDEBUG)
    endif()
    if(REGULENTA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options(${test_target} PRIVATE /W4 /WX)
        target_compile_definitions(${test_target} PRIVATE _CRT_SECURE_NO_WARNINGS)
      else()
        target_compile_options(${test_target} PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
      endif()
    endif()
    add_test(NAME "Regulenta_${stem}_${test_id}" COMMAND ${test_target})
  endforeach()

  if(REGULENTA_BUILD_ARCHIVED_TESTS)
    set(REGULENTA_ORACLE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules")
    file(GLOB_RECURSE REGULENTA_ARCHIVED_TESTS CONFIGURE_DEPENDS
         "${REGULENTA_ORACLE_ROOT}/*/tests/*.c")
    foreach(test_source IN LISTS REGULENTA_ARCHIVED_TESTS)
      file(READ "${test_source}" archived_contents)
      get_filename_component(module_test_dir "${test_source}" DIRECTORY)
      get_filename_component(module_dir "${module_test_dir}" DIRECTORY)
      file(GLOB module_implementation_sources "${module_dir}/src/*.c")
      if(NOT module_implementation_sources)
        message(STATUS "Skipping preserved test-only module without a production implementation: ${test_source}")
        continue()
      endif()
      get_filename_component(stem "${test_source}" NAME_WE)
      if(NOT archived_contents MATCHES "main[ \t]*[(]")
        file(RELATIVE_PATH relative_test "${REGULENTA_ORACLE_ROOT}" "${test_source}")
        string(SHA1 helper_hash "${relative_test}")
        string(SUBSTRING "${helper_hash}" 0 12 helper_id)
        add_library("regulenta_archived_helper_${helper_id}" OBJECT "${test_source}")
        target_include_directories("regulenta_archived_helper_${helper_id}" BEFORE PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_include_migration"
            "${REGULENTA_ORACLE_ROOT}")
      regulenta_require_c99("regulenta_archived_helper_${helper_id}")
        target_compile_options("regulenta_archived_helper_${helper_id}" PRIVATE
            $<$<C_COMPILER_ID:MSVC>:/FI${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h>
            $<$<NOT:$<C_COMPILER_ID:MSVC>>:-include>
            $<$<NOT:$<C_COMPILER_ID:MSVC>>:${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h>)
        continue()
      endif()
      if(archived_contents MATCHES "__int128|__uint128_t" AND NOT REGULENTA_BUILD_INT128_REFERENCE_TESTS)
        message(STATUS "Skipping optional archived wide integer oracle: ${test_source}")
        continue()
      endif()
      file(RELATIVE_PATH relative_test "${REGULENTA_ORACLE_ROOT}" "${test_source}")
      string(SHA1 test_hash "${relative_test}")
      string(SUBSTRING "${test_hash}" 0 12 test_id)
      set(test_target "regulenta_archived_${test_id}")
      add_executable(${test_target} "${test_source}")
      target_link_libraries(${test_target} PRIVATE Regulenta::Regulenta)
      target_include_directories(${test_target} BEFORE PRIVATE
          "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_include_migration"
          "${REGULENTA_ORACLE_ROOT}")
      regulenta_require_c99(${test_target})
      if(MSVC)
        target_compile_definitions(${test_target} PRIVATE _CRT_SECURE_NO_WARNINGS)
        target_compile_options(${test_target} PRIVATE /UNDEBUG /FI${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h)
        if(REGULENTA_STRICT_WARNINGS)
          target_compile_options(${test_target} PRIVATE /W4 /WX)
        endif()
      else()
        target_compile_options(${test_target} PRIVATE -UNDEBUG -include "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat.h")
        if(REGULENTA_STRICT_WARNINGS)
          target_compile_options(${test_target} PRIVATE -Wall -Wextra -Wpedantic -Werror)
        endif()
      endif()
      add_test(NAME "Regulenta_archived_${test_id}" COMMAND ${test_target})
    endforeach()
  endif()
endif()
