set(GRADLE gradle CACHE STRING "Gradle command")

add_custom_target(android
	COMMAND ${GRADLE} -p android assembleDebug
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	USES_TERMINAL)

add_custom_target(android-install
	COMMAND ${GRADLE} -p android installDebug
	WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
	USES_TERMINAL)
