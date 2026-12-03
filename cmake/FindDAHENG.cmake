include(FindPackageHandleStandardArgs)

if(WIN32)
	set(DAHENG_SDK_PATH "" CACHE PATH "Daheng Galaxy SDK installation directory")
	find_path(DAHENG_SDK_ROOT
		NAMES "Development/VC SDK/inc/GxIAPI.h"
		HINTS "${DAHENG_SDK_PATH}" "$ENV{DAHENG_SDK_PATH}"
			"$ENV{ProgramFiles}/Daheng Imaging/GalaxySDK")

	if(CMAKE_SIZEOF_VOID_P EQUAL 8)
		set(daheng_arch x64)
		set(daheng_runtime_arch Win64)
		set(daheng_genicam_arch Win64_x64)
	else()
		set(daheng_arch x86)
		set(daheng_runtime_arch Win32)
		set(daheng_genicam_arch Win32_i86)
	endif()

	set(daheng_dev_dir "${DAHENG_SDK_ROOT}/Development/VC SDK")
	find_path(DAHENG_INCLUDE_DIRS NAMES GxIAPI.h HINTS "${daheng_dev_dir}/inc")
	find_library(DAHENG_GXIAPI NAMES GxIAPI HINTS "${daheng_dev_dir}/lib/${daheng_arch}")
	find_library(DAHENG_DXIMAGEPROC NAMES DxImageProc HINTS "${daheng_dev_dir}/lib/${daheng_arch}")
	find_package_handle_standard_args(DAHENG REQUIRED_VARS
		DAHENG_INCLUDE_DIRS DAHENG_GXIAPI DAHENG_DXIMAGEPROC)
	set(DAHENG_LIBS "${DAHENG_GXIAPI}" "${DAHENG_DXIMAGEPROC}")
	set(DAHENG_RUNTIME_DIRS
		"${DAHENG_SDK_ROOT}/APIDll/${daheng_runtime_arch}"
		"${DAHENG_SDK_ROOT}/GenICam/bin/${daheng_genicam_arch}")
else()
	find_path(DAHENG_INCLUDE_DIRS NAMES GxIAPI.h
		HINTS "$ENV{DAHENG_SDK_PATH}/inc" /opt/Galaxy_camera/inc)
	find_library(DAHENG_LIBS NAMES gxiapi
		HINTS "$ENV{DAHENG_SDK_PATH}/lib/x86_64" /opt/Galaxy_camera/lib/x86_64)
	find_package_handle_standard_args(DAHENG REQUIRED_VARS DAHENG_INCLUDE_DIRS DAHENG_LIBS)
endif()
