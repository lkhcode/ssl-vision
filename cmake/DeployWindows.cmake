cmake_minimum_required(VERSION 3.16.3)

if(POLICY CMP0207)
	cmake_policy(SET CMP0207 NEW)
endif()

if(NOT EXISTS "${WINDEPLOYQT}")
	message(FATAL_ERROR
		"Qt 5 windeployqt was not found next to qmake. Install the matching Qt tools "
		"(mingw-w64-ucrt-x86_64-qt5-tools on MSYS2 UCRT64), then configure again.")
endif()

get_filename_component(output_dir "${VISION}" DIRECTORY)
set(ENV{PATH} "${QT_BIN_DIR};${MINGW_BIN_DIR};$ENV{PATH}")

# The applications request desktop OpenGL. Use the matching Qt tool to deploy
# its libraries and plugins, and query their source paths for the DLL scan.
execute_process(
	COMMAND "${WINDEPLOYQT}" --no-angle --no-opengl-sw --no-system-d3d-compiler
		--no-compiler-runtime --no-translations --force --list source
		"${VISION}" "${GRAPHICAL_CLIENT}"
	RESULT_VARIABLE deploy_result
	OUTPUT_VARIABLE qt_files
	OUTPUT_STRIP_TRAILING_WHITESPACE)
if(NOT deploy_result STREQUAL "0")
	message(FATAL_ERROR "windeployqt failed: ${deploy_result}\n${qt_files}")
endif()

string(REPLACE "\n" ";" qt_files "${qt_files}")
set(qt_modules)
set(qt_dll_names)
foreach(qt_file IN LISTS qt_files)
	file(TO_CMAKE_PATH "${qt_file}" qt_file)
	if(IS_ABSOLUTE "${qt_file}" AND qt_file MATCHES "[.]dll$")
		list(APPEND qt_modules "${qt_file}")
		get_filename_component(qt_name "${qt_file}" NAME)
		string(TOLOWER "${qt_name}" qt_name)
		list(APPEND qt_dll_names "${qt_name}")
	endif()
endforeach()

# Find dependencies against the current toolchain, without picking up DLLs
# already copied to bin by a previous deployment.
set(scan_executables)
foreach(executable IN ITEMS "${VISION}" "${CLIENT}" "${GRAPHICAL_CLIENT}")
	get_filename_component(name "${executable}" NAME)
	configure_file("${executable}" "${SCAN_DIR}/${name}" COPYONLY)
	list(APPEND scan_executables "${SCAN_DIR}/${name}")
endforeach()

# windeployqt handles Qt. Scan the executable and plugin imports for third-party
# dependencies, including OpenCV, Protobuf, FFmpeg and the MinGW runtime.
set(CMAKE_GET_RUNTIME_DEPENDENCIES_PLATFORM windows+pe)
set(CMAKE_GET_RUNTIME_DEPENDENCIES_TOOL objdump)
set(CMAKE_GET_RUNTIME_DEPENDENCIES_COMMAND "${OBJDUMP}")
file(GET_RUNTIME_DEPENDENCIES
	EXECUTABLES ${scan_executables}
	MODULES ${qt_modules} ${EXTRA_RUNTIME_MODULES}
	DIRECTORIES "${MINGW_BIN_DIR}" "${QT_BIN_DIR}" ${EXTRA_RUNTIME_DIRS}
	PRE_EXCLUDE_REGEXES "^(api|ext)-ms-win-"
	POST_EXCLUDE_REGEXES
		[=[[/\\][Ss][Yy][Ss][Tt][Ee][Mm]32[/\\]]=]
		[=[[/\\][Ss][Yy][Ss][Ww][Oo][Ww]64[/\\]]=]
	RESOLVED_DEPENDENCIES_VAR runtime_deps
	UNRESOLVED_DEPENDENCIES_VAR missing_deps
	CONFLICTING_DEPENDENCIES_PREFIX runtime_conflicts)

if(missing_deps)
	list(JOIN missing_deps ", " missing)
	message(FATAL_ERROR "Missing Windows runtime DLLs: ${missing}")
endif()

foreach(name IN LISTS runtime_conflicts_FILENAMES)
	string(TOLOWER "${name}" dll_name)
	set(candidates "${runtime_conflicts_${name}}")
	if(dll_name STREQUAL "msvcr100.dll" AND HIKMVCAM_RUNTIME_DIR
		AND EXISTS "${HIKMVCAM_RUNTIME_DIR}/msvcr100.dll")
		# MVS ships the updated Microsoft Visual C++ 2010 runtime used by both SDKs.
		list(APPEND runtime_deps "${HIKMVCAM_RUNTIME_DIR}/msvcr100.dll")
	else()
		list(GET candidates 0 first)
		file(SHA256 "${first}" first_hash)
		foreach(dll IN LISTS candidates)
			file(SHA256 "${dll}" dll_hash)
			if(NOT dll_hash STREQUAL first_hash)
				message(FATAL_ERROR "Conflicting Windows runtime DLL ${name}: ${candidates}")
			endif()
		endforeach()
		list(APPEND runtime_deps "${first}")
	endif()
endforeach()

foreach(dll IN LISTS runtime_deps EXTRA_RUNTIME_MODULES)
	get_filename_component(name "${dll}" NAME)
	string(TOLOWER "${name}" dll_name)
	if(NOT dll_name IN_LIST qt_dll_names)
		configure_file("${dll}" "${output_dir}/${name}" COPYONLY)
	endif()
endforeach()

message(STATUS "Windows runtime deployed to ${output_dir}")
