include(FindPackageHandleStandardArgs)

if(WIN32)
	set(MVCAM_SDK_PATH "" CACHE PATH "Hikrobot MVS installation directory")
	set(mvs_roots "${MVCAM_SDK_PATH}" "$ENV{MVCAM_SDK_PATH}"
		"$ENV{ProgramFiles}/MVS" "C:/Program Files (x86)/MVS")
	if(CMAKE_SIZEOF_VOID_P EQUAL 8)
		set(mvs_lib_arch win64)
		set(mvs_runtime_arch Win64_x64)
	else()
		set(mvs_lib_arch win32)
		set(mvs_runtime_arch Win32_i86)
	endif()

	find_path(HIKMVCAM_INCLUDE_DIRS NAMES MvCameraControl.h HINTS ${mvs_roots}
		PATH_SUFFIXES Development/Includes Includes include)
	find_library(HIKMVCAM_LIBRARIES NAMES MvCameraControl HINTS ${mvs_roots}
		PATH_SUFFIXES "Development/Libraries/${mvs_lib_arch}" "Libraries/${mvs_lib_arch}")
	find_path(HIKMVCAM_RUNTIME_DIR NAMES MvCameraControl.dll
		HINTS ${mvs_roots} "$ENV{MVCAM_COMMON_RUNENV}"
			"C:/Program Files (x86)/Common Files/MVS/Runtime"
		PATH_SUFFIXES "Runtime/${mvs_runtime_arch}" "${mvs_runtime_arch}"
			"Applications/${mvs_lib_arch}")
	find_package_handle_standard_args(HikMvCam REQUIRED_VARS
		HIKMVCAM_INCLUDE_DIRS HIKMVCAM_LIBRARIES HIKMVCAM_RUNTIME_DIR)
	set(HIKMVCAM_RUNTIME_MODULES)
	foreach(transport MVGigEVisionSDK.dll MvUsb3vTL.dll)
		if(EXISTS "${HIKMVCAM_RUNTIME_DIR}/${transport}")
			list(APPEND HIKMVCAM_RUNTIME_MODULES "${HIKMVCAM_RUNTIME_DIR}/${transport}")
		endif()
	endforeach()
else()
	find_path(HIKMVCAM_INCLUDE_DIRS NAMES MvCameraControl.h
		HINTS "$ENV{MVCAM_SDK_PATH}/include" /opt/MVS/include)
	find_library(HIKMVCAM_LIBRARIES NAMES MvCameraControl
		HINTS "$ENV{MVCAM_SDK_PATH}/lib/64" "$ENV{MVCAM_COMMON_RUNENV}/64" /opt/MVS/lib/64)
	find_package_handle_standard_args(HikMvCam REQUIRED_VARS HIKMVCAM_INCLUDE_DIRS HIKMVCAM_LIBRARIES)
endif()
