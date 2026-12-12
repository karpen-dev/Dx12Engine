function(dx12_add_editor)
	add_executable(Dx12Editor
		"${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/src/editor/EditorApplication.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/src/editor/EditorApplication.hpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/src/editor/EditorScene.cpp"
		"${CMAKE_CURRENT_SOURCE_DIR}/src/editor/EditorScene.hpp"
	)

	target_include_directories(Dx12Editor PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
	target_link_libraries(Dx12Editor PRIVATE Dx12EngineCore)

	target_compile_definitions(Dx12Editor PRIVATE
		"DX12_EDITOR_ASSET_DIRECTORY=\"$<TARGET_FILE_DIR:Dx12Editor>/assets\""
	)

	add_custom_command(TARGET Dx12Editor POST_BUILD
		COMMAND ${CMAKE_COMMAND} -E make_directory
			"$<TARGET_FILE_DIR:Dx12Editor>/assets/shaders"
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			"${DX12_ENGINE_SOURCE_DIR}/shaders/VertexShader.hlsl"
			"$<TARGET_FILE_DIR:Dx12Editor>/assets/shaders/VertexShader.hlsl"
		COMMAND ${CMAKE_COMMAND} -E copy_if_different
			"${DX12_ENGINE_SOURCE_DIR}/shaders/PixelShader.hlsl"
			"$<TARGET_FILE_DIR:Dx12Editor>/assets/shaders/PixelShader.hlsl"
		COMMENT "Copying editor shader assets"
	)

	if(WIN32)
		add_custom_command(TARGET Dx12Editor POST_BUILD
			COMMAND ${CMAKE_COMMAND} -E copy_if_different
				"$<TARGET_FILE:Dx12EngineCore>"
				"$<TARGET_FILE_DIR:Dx12Editor>"
			COMMENT "Copying Dx12EngineCore.dll to editor output directory"
		)
	endif()

	if(MSVC)
		target_compile_options(Dx12Editor PRIVATE /EHsc /W4)
	endif()
endfunction()
