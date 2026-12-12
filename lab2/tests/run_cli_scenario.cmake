execute_process(
    COMMAND "${PROGRAM}"
    INPUT_FILE "${INPUT}"
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error
    RESULT_VARIABLE result
)

if(NOT result EQUAL 0)
    message(FATAL_ERROR "CLI завершился с кодом ${result}: ${error}")
endif()

foreach(expected
    "Test Employee"
    "09:00"
    "10."
    "[#2]"
    "[#5]"
    "[#19]"
    "[#2] ["
    "50/200"
    "1500"
    "10:15"
    "2026-12-12"
    "8.2"
    "97.5"
    "4.5"
    "[#10]"
)
    string(FIND "${output}" "${expected}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "В выводе CLI отсутствует ожидаемый текст: ${expected}")
    endif()
endforeach()
