# Minimum cmake version is set to current version in Ubuntu 20.04
cmake_minimum_required(VERSION 3.16.3)
project(ssl-vision)

set(OpenGL_GL_PREFERENCE LEGACY)
set(USE_DC1394 FALSE CACHE BOOL "Compile with DC1394 driver (firewire cameras)")
set(USE_SPINNAKER FALSE CACHE BOOL "Compile with Spinnaker driver (FLIR cameras)")
set(USE_mvIMPACT FALSE CACHE BOOL "Compile with mvImpact driver (bluefox USB2 + USB3 cameras)")
set(USE_PYLON FALSE CACHE BOOL "Compile with pylon driver (Basler cameras)")
set(USE_FLYCAP FALSE CACHE BOOL "Compile with flycap driver (FLIR cameras, predecessor of Spinnaker)")
set(USE_V4L FALSE CACHE BOOL "Compile with Video4Linux support (generic webcams)")
set(USE_SPLITTER TRUE CACHE BOOL "Compile with Camera splitter support (virtual cameras with part of a full image)")
set(USE_HIKMVCAM FALSE CACHE BOOL "Compile with hikrobot mvs driver (hikrobot mv camera support)")
set(USE_DAHENG FALSE CACHE BOOL "Compile with Daheng driver (DAHENG cameras)")

set(USE_TAG_FOR_ROBOT FALSE CACHE BOOL "use aruco tags for robot detection instead of color lut.")

if(WIN32)
	foreach(driver USE_DC1394 USE_SPINNAKER USE_mvIMPACT USE_PYLON USE_FLYCAP USE_V4L)
		if(${driver})
			message(FATAL_ERROR "${driver} is not supported by this project's Windows build")
		endif()
	endforeach()
	add_compile_definitions(WIN32_LEAN_AND_MEAN NOMINMAX _USE_MATH_DEFINES)
endif()

if(USE_DC1394 AND USE_mvIMPACT)
	message(FATAL_ERROR "DC1394 and mvImpact are not compatible: mvImpact crashes when creating device manager")
endif()

if(NOT CMAKE_RUNTIME_OUTPUT_DIRECTORY)
	set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin")
endif()
set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${PROJECT_SOURCE_DIR}/cmake)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
	add_compile_options(/Zc:__cplusplus /utf-8 /bigobj)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
	add_compile_options(-Wall -Wno-deprecated-declarations)
	if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
		add_compile_options(-O3 $<$<CONFIG:Release>:-march=native>)
		add_link_options(-Wl,--no-as-needed)
	endif()
endif()

# Find third-party libraries
find_package(OpenGL REQUIRED)
if(NOT TARGET OpenGL::GLU)
	message(FATAL_ERROR "OpenGL GLU is required")
endif()
find_package(Threads REQUIRED)
find_package(Protobuf CONFIG QUIET)
if(NOT Protobuf_FOUND)
	find_package(Protobuf REQUIRED MODULE)
endif()
find_package(Eigen3 REQUIRED NO_MODULE)
if(Eigen3_VERSION VERSION_LESS 3.3)
	message(FATAL_ERROR "Eigen 3.3 or newer is required")
endif()
find_package(Qt5Core REQUIRED)
find_package(Qt5Widgets REQUIRED)
find_package(Qt5OpenGL REQUIRED)
find_package(Qt5LinguistTools QUIET)
# Note: Bluefox SDK is not compatible with some components of OpenCV. Take care when enabling more.
find_package(OpenCV REQUIRED COMPONENTS core imgproc imgcodecs videoio
	OPTIONAL_COMPONENTS calib3d calib geometry)
if(NOT OpenCV_calib3d_FOUND AND NOT (OpenCV_calib_FOUND AND OpenCV_geometry_FOUND))
	message(FATAL_ERROR "OpenCV calibration modules (calib3d or calib and geometry) are required")
endif()

if( USE_TAG_FOR_ROBOT )
	message(STATUS "ArUcoTag enabled")
	add_definitions(-D USE_TAG_FOR_ROBOT)
	set(DETECT_ROBOTS_SRC src/app/plugins/plugin_detect_robots_using_tag.cpp)
	find_package(aruco REQUIRED)
else()
	message(STATUS "ArUcoTag disabled")
	set(aruco_LIBS "")
	set(DETECT_ROBOTS_SRC src/app/plugins/plugin_detect_robots.cpp)
endif()

include(src/shared/CMakeLists.txt.inc)

if( USE_mvIMPACT )
	find_package(mvIMPACT REQUIRED)
	include_directories(${mvIMPACT_INCLUDE_DIR})
	add_definitions(-D MVIMPACT3)
	add_definitions(-D MVIMPACT2)
	set (SHARED_SRCS ${SHARED_SRCS}
		  ${shared_dir}/capture/capture_bluefox2.cpp
		  ${shared_dir}/capture/capture_bluefox3.cpp
		)
	set (SHARED_HEADERS ${SHARED_HEADERS}
		  ${shared_dir}/capture/capture_bluefox2.h
		  ${shared_dir}/capture/capture_bluefox3.h
		)
	message(STATUS "mvIMPACT enabled")
else()
	message(STATUS "mvIMPACT disabled")
endif()

if( USE_FLYCAP )
	set(FLYCAP_HINTS "/usr/include/flycapture")
	find_package(FLYCAP REQUIRED)
	include_directories(${FLYCAP_INCLUDE_DIRS})
	add_definitions(-D FLYCAP)
	set (SHARED_SRCS ${SHARED_SRCS} ${shared_dir}/capture/capture_flycap.cpp)
	set (SHARED_HEADERS ${SHARED_HEADERS} ${shared_dir}/capture/capture_flycap.h)
	set (FLYCAP_LIBS flycapture)
	message(STATUS "Flycap enabled")
else()
  message(STATUS "Flycap disabled")
endif()

if(USE_DC1394)
	find_package(PkgConfig REQUIRED)
	pkg_check_modules(DC1394 REQUIRED libdc1394-2)
	add_definitions(-D DC1394)
	set (SHARED_SRCS ${SHARED_SRCS}
			${shared_dir}/capture/capturedc1394v2.cpp
			)
	set (SHARED_HEADERS ${SHARED_HEADERS}
			${shared_dir}/capture/capturedc1394v2.h
			)
	message(STATUS "DC1394 enabled")
else()
	add_definitions(-D NO_DC1394_CONVERSIONS)
	set(DC1394_LIBRARIES "")
	message(STATUS "DC1394 disabled")
endif()

if( USE_PYLON )
	find_package( PYLON REQUIRED )
	include_directories(SYSTEM ${PYLON_INCLUDE_DIRS})
	add_definitions(-DPYLON)
	set (SHARED_SRCS ${SHARED_SRCS} ${shared_dir}/capture/capture_basler.cpp)
	set (SHARED_HEADERS ${SHARED_HEADERS} ${shared_dir}/capture/capture_basler.h)
	message(STATUS "Pylon enabled")
else()
	message(STATUS "Pylon disabled")
endif()

if( USE_SPINNAKER )
	find_package( SPINNAKER REQUIRED )
	add_definitions( -DSPINNAKER )
	include_directories( ${SPINNAKER_INCLUDE_DIRS} )
	set (SHARED_SRCS ${SHARED_SRCS} ${shared_dir}/capture/capture_spinnaker.cpp)
	set (SHARED_HEADERS ${SHARED_HEADERS} ${shared_dir}/capture/capture_spinnaker.h)
	message(STATUS "SPINNAKER enabled")
else()
	set( SPINNAKER_LIBS "" )
	message(STATUS "SPINNAKER disabled")
endif()

if( USE_V4L )
	add_definitions( -DV4L )
	set (SHARED_SRCS ${SHARED_SRCS} ${shared_dir}/capture/capturev4l.cpp)
	set (SHARED_HEADERS ${SHARED_HEADERS} ${shared_dir}/capture/capturev4l.h)
	message(STATUS "Video 4 Linux enabled")
  set(V4L_LIBS jpeg)
else()
	message(STATUS "Video 4 Linux disabled")
  set(V4L_LIBS)
endif()

if( USE_SPLITTER )
	add_definitions( -DCAMERA_SPLITTER )
	set (SHARED_SRCS ${SHARED_SRCS} ${shared_dir}/capture/capture_splitter.cpp)
	set (SHARED_HEADERS ${SHARED_HEADERS} ${shared_dir}/capture/capture_splitter.h)
	set (SRCS ${SRCS}
			src/app/plugins/plugin_distribute.cpp
			src/app/stacks/DistributorStack.cpp
		)

	message(STATUS "Camera splitter enabled")
else()
	message(STATUS "Camera splitter disabled")
endif()

if( USE_HIKMVCAM )
	find_package( HikMvCam REQUIRED )
	add_definitions( -DHIKMVCAM )
	include_directories( ${HIKMVCAM_INCLUDE_DIRS} )
	set (SHARED_SRCS ${SHARED_SRCS} ${shared_dir}/capture/capture_hikmvcam.cpp)
	set (SHARED_HEADERS ${SHARED_HEADERS} ${shared_dir}/capture/capture_hikmvcam.h)
	message(STATUS "HikMvCam enabled")
else()
	message(STATUS "HikMvCam disabled")
endif()

if( USE_DAHENG )
	message(STATUS "With DAHENG")
	find_package( DAHENG REQUIRED )
	add_definitions( -DDAHENG )
	include_directories( ${DAHENG_INCLUDE_DIRS} )
	set (SHARED_SRCS ${SHARED_SRCS} ${shared_dir}/capture/capture_daheng.cpp)
	set (SHARED_HEADERS ${SHARED_HEADERS} ${shared_dir}/capture/capture_daheng.h)
	message(STATUS "DAHENG enabled")
else()
	set( DAHENG_LIBS "" )
	message(STATUS "DAHENG disabled")
endif()

include_directories(${PROJECT_SOURCE_DIR}/src/app)
include_directories(${PROJECT_SOURCE_DIR}/src/app/gui)
include_directories(${PROJECT_SOURCE_DIR}/src/app/i18n)
include_directories(${PROJECT_SOURCE_DIR}/src/app/plugins)
include_directories(${PROJECT_SOURCE_DIR}/src/app/stacks)

set (SRCS ${SRCS}
	src/app/capture_thread.cpp
	src/app/framedata.cpp
	src/app/main.cpp

    src/app/gui/maskwidget.cpp
	src/app/gui/automatedcolorcalibwidget.cpp
	src/app/gui/camera_intrinsic_calib_widget.cpp
	src/app/gui/cameracalibwidget.cpp
	src/app/gui/colorpicker.cpp
	src/app/gui/glLUTwidget.cpp
	src/app/gui/glwidget.cpp
	src/app/gui/lutwidget.cpp
	src/app/gui/mainwindow.cpp
	src/app/gui/realtimedisplaywidget.cpp
	src/app/gui/renderoptions.cpp
	src/app/gui/videowidget.cpp
	src/app/gui/jog_dial.cpp

	src/app/plugins/plugin_mask.cpp
	src/app/plugins/plugin_cameracalib.cpp
	src/app/plugins/plugin_camera_intrinsic_calib.cpp
	src/app/plugins/plugin_colorcalib.cpp
	src/app/plugins/plugin_colorthreshold.cpp
	src/app/plugins/plugin_detect_balls.cpp
	${DETECT_ROBOTS_SRC}
	src/app/plugins/plugin_find_blobs.cpp
	src/app/plugins/plugin_publishgeometry.cpp
	src/app/plugins/plugin_legacypublishgeometry.cpp
	src/app/plugins/plugin_runlength_encode.cpp
	src/app/plugins/plugin_sslnetworkoutput.cpp
	src/app/plugins/plugin_legacysslnetworkoutput.cpp
	src/app/plugins/plugin_visualize.cpp
	src/app/plugins/plugin_dvr.cpp
	src/app/plugins/plugin_auto_color_calibration.cpp
	src/app/plugins/visionplugin.cpp

	src/app/stacks/multistack_robocup_ssl.cpp
	src/app/stacks/multivisionstack.cpp
	src/app/stacks/stack_robocup_ssl.cpp
	src/app/stacks/visionstack.cpp

	${OPTIONAL_SRCS}
)

qt5_wrap_cpp (I18N_MOC_SRCS
	src/app/i18n/language_manager.h
)

qt5_wrap_cpp (MOC_SRCS
	src/app/capture_thread.h

	src/app/gui/maskwidget.h
	src/app/gui/automatedcolorcalibwidget.h
	src/app/gui/camera_intrinsic_calib_widget.h
	src/app/gui/cameracalibwidget.h
	src/app/gui/glLUTwidget.h
	src/app/gui/glwidget.h
	src/app/gui/lutwidget.h
	src/app/gui/mainwindow.h
	src/app/gui/videowidget.h
	src/app/gui/jog_dial.h

	src/shared/util/lut3d.h
	src/shared/util/convex_hull_image_mask.h

	src/app/plugins/plugin_dvr.h
	src/app/plugins/plugin_publishgeometry.h
	src/app/plugins/plugin_legacypublishgeometry.h
	src/app/plugins/visionplugin.h
	src/app/plugins/plugin_colorcalib.h
	src/app/plugins/plugin_colorthreshold.h
	src/app/plugins/plugin_auto_color_calibration.h
	src/app/plugins/plugin_camera_intrinsic_calib.h

	src/app/stacks/multistack_robocup_ssl.h

	src/shared/util/camera_parameters.h

	${OPTIONAL_HEADERS}
)

qt5_wrap_ui (UI_SRCS
	src/app/gui/mainwindow.ui
	src/app/gui/videowidget.ui
	${OPTIONAL_UI_SRCS}
)

qt5_add_resources(RC_SRCS
	src/app/gui/icons/icons_gui.qrc
	${SHARED_RC}
)

## compile and embed Qt translations
set(VISION_TS_FILES
	${CMAKE_CURRENT_SOURCE_DIR}/src/app/i18n/vision_zh_CN.ts
)
if(Qt5LinguistTools_FOUND AND TARGET Qt5::lrelease)
	qt5_add_translation(VISION_QM_FILES ${VISION_TS_FILES})
else()
	set(PREBUILT_ZH_CN_QM "${CMAKE_CURRENT_SOURCE_DIR}/src/app/i18n/vision_zh_CN.qm")
	if(NOT EXISTS "${PREBUILT_ZH_CN_QM}")
		message(FATAL_ERROR "Qt5LinguistTools not found and precompiled ${PREBUILT_ZH_CN_QM} is missing")
	endif()
	message(STATUS "Qt5LinguistTools not found; using precompiled ${PREBUILT_ZH_CN_QM}")
	set(VISION_QM_FILES "${CMAKE_CURRENT_BINARY_DIR}/vision_zh_CN.qm")
	add_custom_command(
		OUTPUT "${VISION_QM_FILES}"
		COMMAND ${CMAKE_COMMAND} -E copy_if_different "${PREBUILT_ZH_CN_QM}" "${VISION_QM_FILES}"
		DEPENDS "${PREBUILT_ZH_CN_QM}"
		COMMENT "Copying precompiled Qt translation catalog (vision_zh_CN.qm)"
		VERBATIM
	)
endif()

set(TRANSLATIONS_QRC "${CMAKE_CURRENT_BINARY_DIR}/translations.qrc")
file(WRITE "${TRANSLATIONS_QRC}"
	"<RCC>\n  <qresource prefix=\"/i18n\">\n    <file alias=\"vision_zh_CN.qm\">vision_zh_CN.qm</file>\n  </qresource>\n</RCC>\n"
)
set(TRANSLATION_RC_CPP "${CMAKE_CURRENT_BINARY_DIR}/qrc_translations.cpp")
add_custom_command(
	OUTPUT "${TRANSLATION_RC_CPP}"
	COMMAND Qt5::rcc --name translations -o "${TRANSLATION_RC_CPP}" "${TRANSLATIONS_QRC}"
	DEPENDS "${TRANSLATIONS_QRC}" ${VISION_QM_FILES}
	COMMENT "Embedding compiled Qt translation resources"
	VERBATIM
)

add_library(vision_i18n OBJECT
	src/app/i18n/language_manager.cpp
	${I18N_MOC_SRCS}
	${TRANSLATION_RC_CPP}
)
set_target_properties(vision_i18n PROPERTIES AUTOMOC OFF)
target_link_libraries(vision_i18n PRIVATE Qt5::Core)

if(TARGET Qt5::lupdate)
	add_custom_target(update_translations
		COMMAND Qt5::lupdate
			"${CMAKE_CURRENT_SOURCE_DIR}/src/app"
			"${CMAKE_CURRENT_SOURCE_DIR}/src/shared/vartypes"
			-ts ${VISION_TS_FILES}
		WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
		COMMENT "Updating Qt translation source files (.ts)"
		VERBATIM
	)
endif()

## generate moc files for graphicalClient
qt5_wrap_cpp(GCLIENT_MOC_SRCS
    src/graphicalClient/soccerview.h
)

## shared qt wrappings
qt5_wrap_cpp (SHARED_MOC_SRCS
	${SHARED_HEADERS}
)

qt5_add_resources(SHARED_RC_SRCS
	${SHARED_RC}
)

## build the common code
add_library(sslvision ${SHARED_MOC_SRCS} ${SHARED_RC_SRCS} ${CC_PROTO} ${SHARED_SRCS})
add_dependencies(sslvision GenerateProto)

set (libs
  ${QT_LIBRARIES}
  Threads::Threads
  OpenGL::GL
  OpenGL::GLU
  protobuf::libprotobuf
  ${DC1394_LIBRARIES}
  ${mvIMPACT_LIBS}
  ${PYLON_LIBRARIES}
  ${OpenCV_LIBS}
  ${FLYCAP_LIBS}
  ${SPINNAKER_LIBS}
  ${HIKMVCAM_LIBRARIES}
  ${DAHENG_LIBS}
  ${V4L_LIBS}
  Eigen3::Eigen
  ${aruco_LIBS}
)
target_link_libraries(sslvision ${libs} Qt5::Widgets)
if(WIN32)
  target_link_libraries(sslvision ws2_32)
endif()
set (libs ${libs} sslvision)

## build the main app
add_executable(vision ${UI_SRCS} ${MOC_SRCS} ${RC_SRCS} $<TARGET_OBJECTS:vision_i18n> ${SRCS})
target_link_libraries(vision ${libs} Qt5::Widgets Qt5::OpenGL)

## build non graphical client
add_executable(client src/client/main.cpp )
target_link_libraries(client ${libs} Qt5::Core)

## build graphical client
add_executable(graphicalClient ${GCLIENT_MOC_SRCS}
  src/graphicalClient/main.cpp
  src/graphicalClient/soccerview.cpp
  src/graphicalClient/gltext.cpp
)
target_link_libraries(graphicalClient ${libs} Qt5::Widgets Qt5::OpenGL)

enable_testing()
add_executable(test_i18n
  tests/test_i18n.cpp
  $<TARGET_OBJECTS:vision_i18n>
)
target_link_libraries(test_i18n sslvision Qt5::Widgets)
add_test(NAME test_i18n COMMAND test_i18n)

if(MINGW)
	get_target_property(qmake_executable Qt5::qmake IMPORTED_LOCATION)
	get_filename_component(qt_bin_dir "${qmake_executable}" DIRECTORY)
	get_filename_component(mingw_bin_dir "${CMAKE_CXX_COMPILER}" DIRECTORY)
	find_program(WINDEPLOYQT_EXECUTABLE NAMES windeployqt-qt5 windeployqt
		HINTS "${qt_bin_dir}" NO_DEFAULT_PATH)

	add_custom_target(deploy_windows
		COMMAND "${CMAKE_COMMAND}"
			"-DWINDEPLOYQT=${WINDEPLOYQT_EXECUTABLE}"
			"-DQT_BIN_DIR=${qt_bin_dir}"
			"-DMINGW_BIN_DIR=${mingw_bin_dir}"
			"-DEXTRA_RUNTIME_DIRS=${DAHENG_RUNTIME_DIRS};${HIKMVCAM_RUNTIME_DIR}"
			"-DEXTRA_RUNTIME_MODULES=${HIKMVCAM_RUNTIME_MODULES}"
			"-DHIKMVCAM_RUNTIME_DIR=${HIKMVCAM_RUNTIME_DIR}"
			"-DOBJDUMP=${CMAKE_OBJDUMP}"
			"-DSCAN_DIR=${CMAKE_CURRENT_BINARY_DIR}/windows-runtime-scan/$<CONFIG>"
			"-DVISION=$<TARGET_FILE:vision>"
			"-DCLIENT=$<TARGET_FILE:client>"
			"-DGRAPHICAL_CLIENT=$<TARGET_FILE:graphicalClient>"
			-P "${CMAKE_CURRENT_SOURCE_DIR}/cmake/DeployWindows.cmake"
		DEPENDS vision client graphicalClient
		COMMENT "Deploying Windows runtime dependencies"
		VERBATIM)
endif()
