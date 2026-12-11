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
)
    string(FIND "${output}" "${expected}" position)
    if(position EQUAL -1)
        message(FATAL_ERROR "В выводе CLI отсутствует ожидаемый текст: ${expected}")
    endif()
endforeach()
