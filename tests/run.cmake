# CLI regression tests for yyes. Invoked by CTest as:
#   cmake -DYEXE=/path/to/yyes -P tests/run.cmake

if(NOT DEFINED YEXE)
  message(FATAL_ERROR "YEXE is not set")
endif()

set(tmpdir "${CMAKE_CURRENT_BINARY_DIR}")
if(NOT tmpdir)
  set(tmpdir "${CMAKE_CURRENT_LIST_DIR}")
endif()

macro(expect NAME EXPECTED RC_EXPECTED)
  execute_process(COMMAND "${YEXE}" ${ARGN}
                  OUTPUT_VARIABLE out
                  ERROR_VARIABLE err
                  RESULT_VARIABLE rc)
  if(NOT "${rc}" STREQUAL "${RC_EXPECTED}")
    message(FATAL_ERROR "[${NAME}] exit code ${rc}, expected ${RC_EXPECTED}\nstderr:\n${err}")
  endif()
  if(NOT "${out}" STREQUAL "${EXPECTED}")
    message(FATAL_ERROR
      "[${NAME}] output mismatch\n--- expected ---\n${EXPECTED}\n--- actual ---\n${out}\n--- end ---")
  endif()
  message(STATUS "PASS ${NAME}")
endmacro()

# Core behavior.
expect("default" "y\ny\ny\n" 0 -n 3)
expect("join-words" "foo bar\nfoo bar\n" 0 -n 2 foo bar)
expect("byte-cap" "ab\nab\na" 0 -c 7 ab)
expect("custom-separator" "y|y|y|" 0 -n 3 -S "|")
expect("escapes" "A\tB\n" 0 -e -n 1 "A\\tB")
expect("escaped-separator" "y\ty\t" 0 -e -n 2 -S "\\t")

# Moods and modifiers.
expect("mood-excited" "y!\ny!!\ny!!!\n" 0 -m excited -n 3)
expect("mood-polite" "y, please.\ny, thank you.\n" 0 -m polite -n 2)
expect("mood-pirate" "aye, y!\n" 0 -m pirate -n 1)
expect("stutter" "y-y-yes\n" 0 --stutter -n 1 yes)
expect("yell" "Y!\n" 0 --yell -n 1)

# --help and --version.
execute_process(COMMAND "${YEXE}" --help
                OUTPUT_VARIABLE help_out RESULT_VARIABLE help_rc)
if(NOT help_rc EQUAL 0)
  message(FATAL_ERROR "[help] exit ${help_rc}")
endif()
string(FIND "${help_out}" "Usage: yyes" help_pos)
if(help_pos EQUAL -1)
  message(FATAL_ERROR "[help] missing usage line")
endif()
message(STATUS "PASS help")

execute_process(COMMAND "${YEXE}" -V
                OUTPUT_VARIABLE version_out RESULT_VARIABLE version_rc)
string(FIND "${version_out}" "yyes 1.0.0" version_pos)
if(NOT version_rc EQUAL 0 OR version_pos EQUAL -1)
  message(FATAL_ERROR "[version] exit ${version_rc}, output: ${version_out}")
endif()
message(STATUS "PASS version")

# Errors.
execute_process(COMMAND "${YEXE}" --definitely-not-an-option
                OUTPUT_QUIET ERROR_QUIET RESULT_VARIABLE bad_rc)
if(bad_rc EQUAL 0)
  message(FATAL_ERROR "[unknown-option] expected a failure")
endif()
message(STATUS "PASS unknown-option")

execute_process(COMMAND "${YEXE}" -n banana
                OUTPUT_QUIET ERROR_VARIABLE bad_number_err RESULT_VARIABLE bad_number_rc)
if(bad_number_rc EQUAL 0)
  message(FATAL_ERROR "[bad-number] expected a failure")
endif()
string(FIND "${bad_number_err}" "invalid number of lines" bad_number_pos)
if(bad_number_pos EQUAL -1)
  message(FATAL_ERROR "[bad-number] missing error message: ${bad_number_err}")
endif()
message(STATUS "PASS bad-number")

execute_process(COMMAND "${YEXE}" -m grumpy
                OUTPUT_QUIET ERROR_VARIABLE bad_mood_err RESULT_VARIABLE bad_mood_rc)
if(bad_mood_rc EQUAL 0)
  message(FATAL_ERROR "[bad-mood] expected a failure")
endif()
string(FIND "${bad_mood_err}" "unknown mood" bad_mood_pos)
if(bad_mood_pos EQUAL -1)
  message(FATAL_ERROR "[bad-mood] missing error message: ${bad_mood_err}")
endif()
message(STATUS "PASS bad-mood")

# Zero limits produce no output.
execute_process(COMMAND "${YEXE}" -n 0
                OUTPUT_VARIABLE zero_lines_out RESULT_VARIABLE zero_lines_rc)
if(NOT zero_lines_rc EQUAL 0 OR NOT "${zero_lines_out}" STREQUAL "")
  message(FATAL_ERROR "[zero-lines] unexpected result")
endif()
message(STATUS "PASS zero-lines")

# NUL separator: binary output checked through a file to survive NUL bytes.
execute_process(COMMAND "${YEXE}" -z -n 3
                OUTPUT_FILE "${tmpdir}/yyes-zero.bin" RESULT_VARIABLE zero_rc)
if(NOT zero_rc EQUAL 0)
  message(FATAL_ERROR "[zero-terminated] exit ${zero_rc}")
endif()
file(SIZE "${tmpdir}/yyes-zero.bin" zero_size)
if(NOT zero_size EQUAL 6)
  message(FATAL_ERROR "[zero-terminated] expected 6 bytes, got ${zero_size}")
endif()
message(STATUS "PASS zero-terminated")

# Statistics go to stderr.
execute_process(COMMAND "${YEXE}" --stats -n 1000
                OUTPUT_QUIET ERROR_VARIABLE stats_err RESULT_VARIABLE stats_rc)
if(NOT stats_rc EQUAL 0)
  message(FATAL_ERROR "[stats] exit ${stats_rc}")
endif()
string(FIND "${stats_err}" "1000 lines" stats_pos)
if(stats_pos EQUAL -1)
  message(FATAL_ERROR "[stats] missing statistics: ${stats_err}")
endif()
message(STATUS "PASS stats")

# Rainbow output starts with an ANSI color escape.
execute_process(COMMAND "${YEXE}" --rainbow -n 1
                OUTPUT_VARIABLE rainbow_out RESULT_VARIABLE rainbow_rc)
string(ASCII 27 esc)
string(FIND "${rainbow_out}" "${esc}[31m" rainbow_pos)
if(NOT rainbow_rc EQUAL 0 OR NOT rainbow_pos EQUAL 0)
  message(FATAL_ERROR "[rainbow] unexpected output: ${rainbow_out}")
endif()
message(STATUS "PASS rainbow")

# Chaos is reproducible with --seed.
execute_process(COMMAND "${YEXE}" -m chaos --seed 42 -n 8 OUTPUT_VARIABLE chaos_a)
execute_process(COMMAND "${YEXE}" -m chaos --seed 42 -n 8 OUTPUT_VARIABLE chaos_b)
if(NOT "${chaos_a}" STREQUAL "${chaos_b}")
  message(FATAL_ERROR "[chaos-seed] seeded output is not reproducible")
endif()
message(STATUS "PASS chaos-seed")
