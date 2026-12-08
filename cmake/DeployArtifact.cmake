if(NOT BUILD_CONFIG STREQUAL "Release")
    return()
endif()

foreach(required_variable IN ITEMS SOURCE DESTINATION)
    if(NOT DEFINED ${required_variable} OR "${${required_variable}}" STREQUAL "")
        message(FATAL_ERROR "${required_variable} is required")
    endif()
endforeach()

if(NOT EXISTS "${SOURCE}")
    message(FATAL_ERROR "Deployment artefact does not exist: ${SOURCE}")
endif()

get_filename_component(ARTEFACT_NAME "${SOURCE}" NAME)
set(DEPLOYED_ARTEFACT "${DESTINATION}/${ARTEFACT_NAME}")

file(MAKE_DIRECTORY "${DESTINATION}")
file(REMOVE_RECURSE "${DEPLOYED_ARTEFACT}")

if(IS_DIRECTORY "${SOURCE}")
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E copy_directory "${SOURCE}" "${DEPLOYED_ARTEFACT}"
        RESULT_VARIABLE COPY_RESULT)
else()
    execute_process(
        COMMAND "${CMAKE_COMMAND}" -E copy "${SOURCE}" "${DEPLOYED_ARTEFACT}"
        RESULT_VARIABLE COPY_RESULT)
endif()

if(NOT COPY_RESULT EQUAL 0)
    message(FATAL_ERROR "Failed to deploy artefact from ${SOURCE} to ${DEPLOYED_ARTEFACT}")
endif()
