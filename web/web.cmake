if(EMSCRIPTEN)
	target_link_options(${PROJECT_NAME} PRIVATE
		-sUSE_GLFW=3
		-sASYNCIFY
		-sALLOW_MEMORY_GROWTH=1
		-sGL_ENABLE_GET_PROC_ADDRESS=1
		-sSTACK_SIZE=1048576
		--shell-file ${CMAKE_CURRENT_LIST_DIR}/shell.html)
	set_target_properties(${PROJECT_NAME} PROPERTIES
		LINK_DEPENDS ${CMAKE_CURRENT_LIST_DIR}/shell.html)
	if(EXISTS ${CMAKE_SOURCE_DIR}/resources)
		target_link_options(${PROJECT_NAME} PRIVATE
			--preload-file ${CMAKE_SOURCE_DIR}/resources@/resources)
	endif()
endif()
