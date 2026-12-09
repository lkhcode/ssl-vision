/*========================================================*
* Copyright (c) 2020 Institute of Cyber-Systems & Control *
*                   Zhejiang University                   *
*                   All rights reserved                   *
*                                                         *
*               Author: Dr. Yongsheng Zhao                *
*                Email: zhaoyongsheng@zju.edu.cn          *
*        Creating Date: Thu Mar 12 2020                   *
*         Descriptions: Daheng camera capture             *
*=========================================================*/

#include "capture_daheng.h"
#include "timer.h"

#include <iostream>
#include <vector>
#include <string>
#include <QThread>
#include <opencv2/opencv.hpp>

#define ACQ_TRANSFER_SIZE (64 * 1024) // Size of data transfer block
#define ACQ_TRANSFER_NUMBER_URB 64	  // Qty. of data transfer block

namespace {
std::mutex sdkMutex;
unsigned int sdkUsers = 0;

bool acquireSdk() {
	std::lock_guard<std::mutex> lock(sdkMutex);
	if (sdkUsers == 0) {
		const GX_STATUS status = GXInitLib();
		if (status != GX_STATUS_SUCCESS) {
			fprintf(stderr, "Daheng SDK initialization failed: %d\n", status);
			return false;
		}
	}
	++sdkUsers;
	return true;
}

void releaseSdk() {
	std::lock_guard<std::mutex> lock(sdkMutex);
	if (--sdkUsers == 0) GXCloseLib();
}
}

CaptureDaheng::CaptureDaheng(VarList *_settings, unsigned int _camera_id, QObject *_parent)
	: QObject(_parent), CaptureInterface(_settings) {
	//std::cout << __FUNCTION__ << " starts..." << std::endl;
	is_capturing = false;
	// is_param_recoved = false;
	camera = NULL;
	camera_id = _camera_id;
	color_filter = GX_COLOR_FILTER_NONE;
	rgb_image_buf = NULL;
	raw8_image_buf = NULL;
	//camera.PixelFormat.SetValue(Daheng_GigECamera::PixelFormat_YUV422Packed, true);

	settings->addChild(vars = new VarList("Capture Settings"));
	settings->removeFlags(VARTYPE_FLAG_HIDE_CHILDREN);
	vars->removeFlags(VARTYPE_FLAG_HIDE_CHILDREN);
	v_color_mode = new VarStringEnum("color mode", Colors::colorFormatToString(COLOR_RGB8));
	v_color_mode->addItem(Colors::colorFormatToString(COLOR_YUV422_UYVY));
	v_color_mode->addItem(Colors::colorFormatToString(COLOR_RGB8));
	vars->addChild(v_color_mode);

	vars->addChild(v_target_fps = new VarDouble("Target FPS", (int)75, 10, 100));

	vars->addChild(v_limit_mode = new VarBool("limit mode", false));

	vars->addChild(v_camera_id = new VarInt("Camera ID", (int)camera_id, 0, 3));
	vars->addChild(v_serial = new VarString("Serial Number", ""));
	vars->addChild(v_binning = new VarInt("Average Binning", 0, 0));
	vars->addChild(v_width = new VarInt("ROI Width", 0, 0));
	vars->addChild(v_height = new VarInt("ROI Height", 0, 0));
	vars->addChild(v_offset_x = new VarInt("ROI Offset X", 0, 0));
	vars->addChild(v_offset_y = new VarInt("ROI Offset Y", 0, 0));

	v_auto_balance = new VarBool("auto balance", false);
	vars->addChild(v_auto_balance);

	v_balance_ratio_red = new VarDouble("Balance Ratio Red", 1.5, 1.0, 7.998);
	vars->addChild(v_balance_ratio_red);

	v_balance_ratio_green = new VarDouble("Balance Ratio Green", 1.5, 1.0, 7.998);
	vars->addChild(v_balance_ratio_green);

	v_balance_ratio_blue = new VarDouble("Balance Ratio Blue", 1.5, 1.0, 7.998);
	vars->addChild(v_balance_ratio_blue);

	v_auto_gain = new VarBool("auto gain", true);
	vars->addChild(v_auto_gain);

	v_gain = new VarDouble("gain", 5, 0, 16);
	vars->addChild(v_gain);

	// v_gamma_enable = new VarBool("enable gamma correction", false);
	// vars->addChild(v_gamma_enable);
	// v_gamma = new VarDouble("gamma", 0.5, 0, 1);
	// vars->addChild(v_gamma);
	// v_auto_black = new VarBool("auto black level", false);
	// vars->addChild(v_auto_black);
	// v_black_level = new VarDouble("black level", 64, 0, 1000);
	// vars->addChild(v_black_level);

	v_auto_exposure = new VarBool("auto exposure", false);
	vars->addChild(v_auto_exposure);

	v_exposure_time = new VarDouble("exposure time (μs)", 20000, 20, 1000000);
	vars->addChild(v_exposure_time);

	mvc_connect(settings);
	mvc_connect(vars);
}

CaptureDaheng::~CaptureDaheng()
{
	stopCapture();
	vars->deleteAllChildren();
}

bool CaptureDaheng::_buildCamera()
{
	if (!acquireSdk()) return false;

	std::string serial = v_serial->getString();
	GX_STATUS status;
	{
		std::lock_guard<std::mutex> lock(sdkMutex);
		unsigned int deviceCount = 0;
		status = GXUpdateDeviceList(&deviceCount, 1000);
		if (status == GX_STATUS_SUCCESS) {
			if (serial.empty()) {
				status = GXOpenDeviceByIndex(camera_id + 1, &camera);
			} else {
				GX_OPEN_PARAM openParams{};
				openParams.pszContent = serial.data();
				openParams.openMode = GX_OPEN_SN;
				openParams.accessMode = GX_ACCESS_EXCLUSIVE;
				status = GXOpenDevice(&openParams, &camera);
			}
		}
	}
	if (status != GX_STATUS_SUCCESS) {
		fprintf(stderr, "Daheng camera %u (serial '%s') could not open: %d\n",
			camera_id, serial.c_str(), status);
		camera = nullptr;
		releaseSdk();
		return false;
	}
	return _setCamera() && _setImageGeometry() && _getColorFilter() && _mallocImageBuf();
}

bool CaptureDaheng::_setImageGeometry()
{
	const auto setInteger = [this](GX_FEATURE_ID feature, int64_t value) {
		if (GXSetInt(camera, feature, value) == GX_STATUS_SUCCESS) return true;
		fprintf(stderr, "Daheng camera %u rejected image geometry feature %d = %lld\n",
			camera_id, static_cast<int>(feature), static_cast<long long>(value));
		return false;
	};
	const int binning = v_binning->getInt();
	const int width = v_width->getInt();
	const int height = v_height->getInt();
	if ((width == 0) != (height == 0)) {
		fprintf(stderr, "Daheng camera %u needs both ROI width and height\n", camera_id);
		return false;
	}
	if (width == 0 && binning == 0) return true;

	// Clear the previous offsets before changing the sensor dimensions.
	if (!setInteger(GX_INT_OFFSET_X, 0) || !setInteger(GX_INT_OFFSET_Y, 0)) return false;
	if (binning > 0) {
		if (GXSetEnum(camera, GX_ENUM_BINNING_HORIZONTAL_MODE, GX_BINNING_HORIZONTAL_MODE_AVERAGE) != GX_STATUS_SUCCESS ||
			GXSetEnum(camera, GX_ENUM_BINNING_VERTICAL_MODE, GX_BINNING_VERTICAL_MODE_AVERAGE) != GX_STATUS_SUCCESS) {
			fprintf(stderr, "Daheng camera %u rejected average binning mode\n", camera_id);
			return false;
		}
		if (!setInteger(GX_INT_BINNING_HORIZONTAL, binning) ||
			!setInteger(GX_INT_BINNING_VERTICAL, binning)) return false;
	}
	if (width == 0) return true;
	return setInteger(GX_INT_WIDTH, width) && setInteger(GX_INT_HEIGHT, height) &&
		setInteger(GX_INT_OFFSET_X, v_offset_x->getInt()) &&
		setInteger(GX_INT_OFFSET_Y, v_offset_y->getInt());
}

bool CaptureDaheng::_mallocImageBuf(){
	GX_STATUS status;
	int64_t i64PayloadSize = 0;
	{
		uint64_t ui64BufferNum = 0;
		// Get device current payload size
		status = GXGetInt(camera, GX_INT_PAYLOAD_SIZE, &i64PayloadSize);
		if (status != GX_STATUS_SUCCESS){
			printf("Get GX_INT_PAYLOAD_SIZE Failed!\n");
			return false;
		}
		// Set buffer quantity of acquisition queue
		if (i64PayloadSize == 0){
			printf("Set Buffer Number - Set acquisiton buffer number failed : Payload size is 0 !");
			return false;
		}

		// Calculate a reasonable number of Buffers for different payload size
		// Small ROI and high frame rate will requires more acquisition Buffer
		const size_t MAX_MEMORY_SIZE = 8 * 1024 * 1024; // The maximum number of memory bytes available for allocating frame Buffer
		const size_t MIN_BUFFER_NUM  = 8;               // Minimum frame Buffer number
		const size_t MAX_BUFFER_NUM  = 450;             // Maximum frame Buffer number
		ui64BufferNum = MAX_MEMORY_SIZE / i64PayloadSize;
		ui64BufferNum = (ui64BufferNum <= MIN_BUFFER_NUM) ? MIN_BUFFER_NUM : ui64BufferNum;
		ui64BufferNum = (ui64BufferNum >= MAX_BUFFER_NUM) ? MAX_BUFFER_NUM : ui64BufferNum;

		status = GXSetAcqusitionBufferNumber(camera, ui64BufferNum);
		if (status != GX_STATUS_SUCCESS){
			printf("GXSetAcqusitionBufferNumber failed\n");
			return false;
		}
		// Transfer buffer number to acquisition thread class for using GXDQAllBufs
#ifndef _WIN32
		cam_acquisition_buffer_num = ui64BufferNum;
#endif
	}
	// free before malloc
	_freeImageBuf();
	rgb_image_buf = new unsigned char[i64PayloadSize * 3];
	raw8_image_buf = new unsigned char[i64PayloadSize];
#ifndef _WIN32
	frame_buffers = new PGX_FRAME_BUFFER[cam_acquisition_buffer_num];
#endif
	return true;
}

bool CaptureDaheng::_freeImageBuf()
{
	//Release resources
	if (rgb_image_buf != NULL)
	{
		delete[] rgb_image_buf;
		rgb_image_buf = NULL;
	}
	if (raw8_image_buf != NULL)
	{
		delete[] raw8_image_buf;
		raw8_image_buf = NULL;
	}
#ifndef _WIN32
	if(frame_buffers != NULL){
		delete[] frame_buffers;
		frame_buffers = NULL;
	}
#endif

	return true;
}

bool CaptureDaheng::_setCamera()
{
	GX_STATUS status;
	//Set acquisition mode
	status = GXSetEnum(camera, GX_ENUM_ACQUISITION_MODE, GX_ACQ_MODE_CONTINUOUS);
	if (status != GX_STATUS_SUCCESS)
	{
		return false;
	}
	//Set trigger mode
	status = GXSetEnum(camera, GX_ENUM_TRIGGER_MODE, GX_TRIGGER_MODE_OFF);
	if (status != GX_STATUS_SUCCESS)
	{
		return false;
	}
	//Set GX_ENUM_ACQUISITION_FRAME_RATE_MODE
	bool bFrameRateMode = false;
	status = GXIsImplemented(camera, GX_ENUM_ACQUISITION_FRAME_RATE_MODE, &bFrameRateMode);
	if (status != GX_STATUS_SUCCESS)
	{
		return false;
	}
	if (bFrameRateMode)
	{
		status = GXSetEnum(camera, GX_ENUM_ACQUISITION_FRAME_RATE_MODE, GX_ACQUISITION_FRAME_RATE_MODE_ON);
		if (status != GX_STATUS_SUCCESS)
		{
			fprintf(stderr, "Daheng camera %u failed to enable frame rate mode: %d\n", camera_id, status);
			return false;
		}
	}
	//Set GX_ENUM_DEVICE_LINK_THROUGHPUT_LIMIT_MODE off when implemented (USB3 cameras; GigE cameras do not implement it)
	bool bThroughputLimit = false;
	status = GXIsImplemented(camera, GX_ENUM_DEVICE_LINK_THROUGHPUT_LIMIT_MODE, &bThroughputLimit);
	if (status != GX_STATUS_SUCCESS)
	{
		return false;
	}
	if (bThroughputLimit)
	{
		status = GXSetEnum(camera, GX_ENUM_DEVICE_LINK_THROUGHPUT_LIMIT_MODE, GX_DEVICE_LINK_THROUGHPUT_LIMIT_MODE_OFF);
		if (status != GX_STATUS_SUCCESS)
		{
			fprintf(stderr, "Daheng camera %u failed to disable throughput limit mode: %d\n", camera_id, status);
			return false;
		}
	}

	bool bStreamTransferSize = false;
	status = GXIsImplemented(camera, GX_DS_INT_STREAM_TRANSFER_SIZE, &bStreamTransferSize);
	if (status != GX_STATUS_SUCCESS)
	{
		return false;
	}

	if (bStreamTransferSize)
	{
		//Set size of data transfer block
		status = GXSetInt(camera, GX_DS_INT_STREAM_TRANSFER_SIZE, ACQ_TRANSFER_SIZE);
		if (status != GX_STATUS_SUCCESS)
		{
			return false;
		}
	}

	bool bStreamTransferNumberUrb = false;
	status = GXIsImplemented(camera, GX_DS_INT_STREAM_TRANSFER_NUMBER_URB, &bStreamTransferNumberUrb);

	if (bStreamTransferNumberUrb)
	{
		//Set qty. of data transfer block
		status = GXSetInt(camera, GX_DS_INT_STREAM_TRANSFER_NUMBER_URB, ACQ_TRANSFER_NUMBER_URB);
		if (status != GX_STATUS_SUCCESS)
		{
			return false;
		}
	}

	return true;

	// //Set Balance White Mode : Continuous
	// emStatus = GXSetEnum(g_hDevice, GX_ENUM_BALANCE_WHITE_AUTO, GX_BALANCE_WHITE_AUTO_CONTINUOUS);
	// GX_VERIFY_EXIT(emStatus);
}

bool CaptureDaheng::startCapture()
{
	std::lock_guard<std::mutex> lock(_mutex);
	if (is_capturing) return true;

	camera_id = v_camera_id->getInt();
	try {
		if (_buildCamera()) {
			writeParameterValues(settings);
#ifdef _WIN32
			const GX_STATUS status = GXSendCommand(camera, GX_COMMAND_ACQUISITION_START);
#else
			const GX_STATUS status = GXStreamOn(camera);
#endif
			if (status == GX_STATUS_SUCCESS) {
				is_capturing = true;
				return true;
			}
			fprintf(stderr, "Daheng stream start failed: %d\n", status);
		}
	} catch (...) {
		fprintf(stderr, "Failed to start Daheng camera %u\n", camera_id);
	}
	_stopCapture();
	return false;
}

bool CaptureDaheng::_stopCapture()
{
	if (!camera) return false;
#ifdef _WIN32
	const bool stopped = !is_capturing ||
		GXSendCommand(camera, GX_COMMAND_ACQUISITION_STOP) == GX_STATUS_SUCCESS;
#else
	const bool stopped = !is_capturing || GXStreamOff(camera) == GX_STATUS_SUCCESS;
#endif
	const bool closed = GXCloseDevice(camera) == GX_STATUS_SUCCESS;
	camera = nullptr;
	is_capturing = false;
	_freeImageBuf();
	releaseSdk();
	return stopped && closed;
}

bool CaptureDaheng::stopCapture()
{
	std::lock_guard<std::mutex> lock(_mutex);
	return _stopCapture();
}

void CaptureDaheng::releaseFrame()
{
	// getFrame returns converted pixels in rgb_image_buf.
}

RawImage CaptureDaheng::getFrame()
{
	std::lock_guard<std::mutex> lock(_mutex);
	RawImage image;
	if (!is_capturing) return image;

	PGX_FRAME_BUFFER frame = nullptr;
#ifdef _WIN32
	const GX_STATUS status = GXDQBuf(camera, &frame, 1000);
#else
	uint32_t frameCount = 0;
	const GX_STATUS status = GXDQAllBufs(camera, frame_buffers, cam_acquisition_buffer_num, &frameCount, 1000);
	if (frameCount > 0) frame = frame_buffers[frameCount - 1];
#endif
	if (status != GX_STATUS_SUCCESS) {
		fprintf(stderr, "Daheng frame acquisition failed: %d\n", status);
		return image;
	}
	if (frame && frame->nStatus == GX_FRAME_STATUS_SUCCESS && _convertFormat(frame)) {
		image.setWidth(frame->nWidth);
		image.setHeight(frame->nHeight);
		image.setColorFormat(COLOR_RGB8);
		image.setTime(GetTimeSec());
		image.setData(rgb_image_buf);
	}

#ifdef _WIN32
	if (frame) GXQBuf(camera, frame);
#else
	GXQAllBufs(camera);
#endif
	return image;
}

bool CaptureDaheng::_getColorFilter()
{
	GX_STATUS status;
	//Get the type of Bayer conversion. whether is a color camera.
	bool is_colorful;
	status = GXIsImplemented(camera, GX_ENUM_PIXEL_COLOR_FILTER, &is_colorful);
	if (status != GX_STATUS_SUCCESS)
	{
		return false;
	}

	//This app only support color cameras
	if (!is_colorful)
	{
		printf("<This app only support color cameras! App Exit!>\n");
		return false;
	}
	else
	{
		status = GXGetEnum(camera, GX_ENUM_PIXEL_COLOR_FILTER, &color_filter);
		if (status != GX_STATUS_SUCCESS)
		{
			return false;
		}
	}
	return true;
}

bool CaptureDaheng::_convertFormat(PGX_FRAME_BUFFER frame_buf)
{
	// GX_STATUS emStatus = GX_STATUS_SUCCESS;
	VxInt32 emDXStatus = DX_OK;

	// Convert RAW8 or RAW16 image to RGB24 image
	switch (frame_buf->nPixelFormat)
	{
	case GX_PIXEL_FORMAT_BAYER_GR8:
	case GX_PIXEL_FORMAT_BAYER_RG8:
	case GX_PIXEL_FORMAT_BAYER_GB8:
	case GX_PIXEL_FORMAT_BAYER_BG8:
	{
		// Convert to the RGB image
		emDXStatus = DxRaw8toRGB24((unsigned char *)frame_buf->pImgBuf, rgb_image_buf, frame_buf->nWidth, frame_buf->nHeight, RAW2RGB_NEIGHBOUR, DX_PIXEL_COLOR_FILTER(color_filter), false);
		if (emDXStatus != DX_OK)
		{
			printf("DxRaw8toRGB24 Failed, Error Code: %d\n", emDXStatus);
			return false;
		}
		break;
	}
	case GX_PIXEL_FORMAT_BAYER_GR10:
	case GX_PIXEL_FORMAT_BAYER_RG10:
	case GX_PIXEL_FORMAT_BAYER_GB10:
	case GX_PIXEL_FORMAT_BAYER_BG10:
	case GX_PIXEL_FORMAT_BAYER_GR12:
	case GX_PIXEL_FORMAT_BAYER_RG12:
	case GX_PIXEL_FORMAT_BAYER_GB12:
	case GX_PIXEL_FORMAT_BAYER_BG12:
	{
		// Convert to the Raw8 image
		emDXStatus = DxRaw16toRaw8((unsigned char *)frame_buf->pImgBuf, raw8_image_buf, frame_buf->nWidth, frame_buf->nHeight, DX_BIT_2_9);
		if (emDXStatus != DX_OK)
		{
			printf("DxRaw16toRaw8 Failed, Error Code: %d\n", emDXStatus);
			return false;
		}
		// Convert to the RGB24 image
		emDXStatus = DxRaw8toRGB24((unsigned char *)raw8_image_buf, rgb_image_buf, frame_buf->nWidth, frame_buf->nHeight, RAW2RGB_NEIGHBOUR, DX_PIXEL_COLOR_FILTER(color_filter), false);
		if (emDXStatus != DX_OK)
		{
			printf("DxRaw8toRGB24 Failed, Error Code: %d\n", emDXStatus);
			return false;
		}
		break;
	}
	default:
	{
		printf("Error : PixelFormat of this camera is not supported\n");
		return false;
	}
	}
	return true;
}
string CaptureDaheng::getCaptureMethodName() const
{
	return "Daheng";
}

bool CaptureDaheng::copyAndConvertFrame(const RawImage &src, RawImage &target)
{
	if(src.getWidth()==0 || src.getHeight()==0) return false;
	std::unique_lock<std::mutex> lock(_mutex);
	try
	{
		target.ensure_allocation(src.getColorFormat(), src.getWidth(), src.getHeight());
		target.setTime(src.getTime());
		memcpy(target.getData(), src.getData(), src.getNumBytes());
	}
	catch (...)
	{
		throw;
	}
	return true;
}

void CaptureDaheng::readAllParameterValues(){
	GX_STATUS status;
	std::unique_lock<std::mutex> lock(_mutex);
	try{
		if (camera == NULL){
			return;
		}

		// Check auto balance
		int64_t nValue = 0;
		status = GXGetEnum(camera, GX_ENUM_BALANCE_WHITE_AUTO, &nValue);
		if (status == GX_STATUS_SUCCESS)
		{
			v_auto_balance->setBool(nValue == GX_BALANCE_WHITE_AUTO_CONTINUOUS);
		}
		else
		{
			printf("Check balance mode failed.\n");
			v_auto_balance->setBool(false);
		}

		// read GX_INT_DEVICE_LINK_CURRENT_THROUGHPUT:
		status = GXGetInt(camera, GX_INT_DEVICE_LINK_CURRENT_THROUGHPUT, &nValue);
		// printf("read GX_INT_DEVICE_LINK_CURRENT_THROUGHPUT : %ld.\n", nValue);

		// Get white balance
		double balance_value;
		status = GXSetEnum(camera, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_RED);
		status = GXGetFloat(camera, GX_FLOAT_BALANCE_RATIO, &balance_value);
		if (status == GX_STATUS_SUCCESS)
		{
			v_balance_ratio_red->setDouble(balance_value);
		}
		else
		{
			printf("Get red balance value failed.\n");
		}
		status = GXSetEnum(camera, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_GREEN);
		status = GXGetFloat(camera, GX_FLOAT_BALANCE_RATIO, &balance_value);
		if (status == GX_STATUS_SUCCESS)
		{
			v_balance_ratio_green->setDouble(balance_value);
		}
		else
		{
			printf("Get green balance value failed.\n");
		}
		status = GXSetEnum(camera, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_BLUE);
		status = GXGetFloat(camera, GX_FLOAT_BALANCE_RATIO, &balance_value);
		if (status == GX_STATUS_SUCCESS)
		{
			v_balance_ratio_blue->setDouble(balance_value);
		}
		else
		{
			printf("Get blue balance value failed.\n");
		}

		// check whether auto gain
		status = GXGetEnum(camera, GX_ENUM_GAIN_AUTO, &nValue);
		if (status == GX_STATUS_SUCCESS)
		{
			v_auto_gain->setBool(nValue == GX_GAIN_AUTO_CONTINUOUS);
		}
		else
		{
			printf("Check gain mode failed.\n");
			v_auto_gain->setBool(false);
		}

		// get gain value
		// Selects the gain channel type.
		status = GXSetEnum(camera, GX_ENUM_GAIN_SELECTOR, GX_GAIN_SELECTOR_ALL);
		// Gets the gain value.
		double gain_value;
		status = GXGetFloat(camera, GX_FLOAT_GAIN, &gain_value);
		// // Sets the gain to the minimum.
		// status = GXSetFloat(hDevice, GX_FLOAT_GAIN, gainRange.dMin);
		// // Sets the gain to the maximum.
		// status = GXSetFloat(hDevice, GX_FLOAT_GAIN, gainRange.dMax);
		if (status == GX_STATUS_SUCCESS)
		{
			v_gain->setDouble(gain_value);
		}
		else
		{
			printf("Get gain value failed.\n");
		}
		double frame_rate;
		status = GXGetFloat(camera, GX_FLOAT_ACQUISITION_FRAME_RATE, &frame_rate);
		if (status == GX_STATUS_SUCCESS){
			v_target_fps->setDouble(frame_rate);
		}else{
			printf("Get frame rate value failed.\n");
		}

		bool bThroughputLimit = false;
		if (GXIsImplemented(camera, GX_ENUM_DEVICE_LINK_THROUGHPUT_LIMIT_MODE, &bThroughputLimit) == GX_STATUS_SUCCESS && bThroughputLimit) {
			status = GXGetEnum(camera, GX_ENUM_DEVICE_LINK_THROUGHPUT_LIMIT_MODE, &nValue);
			if (status == GX_STATUS_SUCCESS){
				v_limit_mode->setBool(nValue == GX_DEVICE_LINK_THROUGHPUT_LIMIT_MODE_ON);
			}else{
				printf("Get limit mode value failed.\n");
			}
		}

		// Check exposure mode
		status = GXGetEnum(camera, GX_ENUM_EXPOSURE_AUTO, &nValue);
		if (status == GX_STATUS_SUCCESS)
		{
			v_auto_exposure->setBool(nValue == GX_EXPOSURE_AUTO_CONTINUOUS);
		}
		else
		{
			printf("Check exposure mode failed.\n");
			v_auto_exposure->setBool(false);
		}

		// Get exposure time
		double exposure_time;
		status = GXGetFloat(camera, GX_FLOAT_EXPOSURE_TIME, &exposure_time);
		if (status == GX_STATUS_SUCCESS)
		{
			v_exposure_time->setDouble(exposure_time);
		}
		else
		{
			printf("Get exposure time failed.\n");
		}
	}
	catch (...)
	{
		fprintf(stderr, "Exception reading parameter values: \n");
		throw;
	}
}

void CaptureDaheng::resetCamera(unsigned int new_id)
{
	// //std::cout << __FUNCTION__ << ", Starts...";
	bool restart = is_capturing;
	if (restart)
	{
		stopCapture();
	}
	camera_id = new_id;
	if (restart)
	{
		startCapture();
	}
	// //std::cout << __FUNCTION__ << ", Ends...";
}

void CaptureDaheng::writeParameterValues(VarList *vars)
{
	GX_STATUS status;
	if (vars != this->settings)
	{
		//std::cout << __FUNCTION__ << "vars != this->settings" << std::endl;
		return;
	}
	if(camera == nullptr){
		return;
	}
	try{
		camera_id = v_camera_id->get();
		status = GXSetEnum(camera, GX_ENUM_ACQUISITION_FRAME_RATE_MODE,
												GX_ACQUISITION_FRAME_RATE_MODE_ON);
		status = GXSetFloat(camera, GX_FLOAT_ACQUISITION_FRAME_RATE, 70.0);

		if (v_auto_balance->getBool())
		{
			status = GXSetEnum(camera, GX_ENUM_BALANCE_WHITE_AUTO, GX_BALANCE_WHITE_AUTO_CONTINUOUS);
			if (status != GX_STATUS_SUCCESS)
			{
				printf("Set balance auto mode failed.\n");
			}
		}
		else
		{
			status = GXSetEnum(camera, GX_ENUM_BALANCE_WHITE_AUTO, GX_BALANCE_WHITE_AUTO_OFF);
			status = GXSetEnum(camera, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_RED);
			status = GXSetFloat(camera, GX_FLOAT_BALANCE_RATIO, v_balance_ratio_red->getDouble());
			if (status != GX_STATUS_SUCCESS)
			{
				printf("Set red balance value failed.\n");
			}
			status = GXSetEnum(camera, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_GREEN);
			status = GXSetFloat(camera, GX_FLOAT_BALANCE_RATIO, v_balance_ratio_green->getDouble());
			if (status != GX_STATUS_SUCCESS)
			{
				printf("Set green balance value failed.\n");
			}
			status = GXSetEnum(camera, GX_ENUM_BALANCE_RATIO_SELECTOR, GX_BALANCE_RATIO_SELECTOR_BLUE);
			status = GXSetFloat(camera, GX_FLOAT_BALANCE_RATIO, v_balance_ratio_blue->getDouble());
			if (status != GX_STATUS_SUCCESS)
			{
				printf("Set blue balance value failed.\n");
			}
		}

		if (v_auto_gain->getBool())
		{
			status = GXSetEnum(camera, GX_ENUM_GAIN_AUTO, GX_GAIN_AUTO_CONTINUOUS);
			if (status != GX_STATUS_SUCCESS)
			{
				printf("Set gain auto mode failed.\n");
			}
		}
		else
		{
			status = GXSetEnum(camera, GX_ENUM_GAIN_AUTO, GX_GAIN_AUTO_OFF);
			// Set gain value
			// Selects the gain channel type.
			status = GXSetEnum(camera, GX_ENUM_GAIN_SELECTOR, GX_GAIN_SELECTOR_ALL);
			// Gets the gain value.
			status = GXSetFloat(camera, GX_FLOAT_GAIN, v_gain->getDouble());
			if (status != GX_STATUS_SUCCESS)
			{
				printf("Set gain value failed.\n");
			}
		}

		if (v_auto_exposure->getBool())
		{
			// Set exposure mode
			status = GXSetEnum(camera, GX_ENUM_EXPOSURE_AUTO, GX_EXPOSURE_AUTO_CONTINUOUS);
			if (status != GX_STATUS_SUCCESS)
			{
				printf("Set exposure auto mode on failed.\n");
			}
		}
		else
		{
			// Set exposure time
			status = GXSetEnum(camera, GX_ENUM_EXPOSURE_AUTO, GX_EXPOSURE_AUTO_OFF);
			if (status != GX_STATUS_SUCCESS)
			{
				printf("Set exposure auto mode off failed.\n");
			}
			status = GXSetFloat(camera, GX_FLOAT_EXPOSURE_TIME, v_exposure_time->getDouble());
			if (status != GX_STATUS_SUCCESS)
			{
				printf("Set exposure time failed.\n");
			}
		}

		status = GXSetFloat(camera, GX_FLOAT_ACQUISITION_FRAME_RATE, v_target_fps->getDouble());
		if (status != GX_STATUS_SUCCESS)
		{
			printf("Set acq frame rate failed.\n");
		}
		bool bThroughputLimit = false;
		if (GXIsImplemented(camera, GX_ENUM_DEVICE_LINK_THROUGHPUT_LIMIT_MODE, &bThroughputLimit) == GX_STATUS_SUCCESS && bThroughputLimit)
		{
			status = GXSetEnum(camera, GX_ENUM_DEVICE_LINK_THROUGHPUT_LIMIT_MODE, v_limit_mode->getBool()?GX_DEVICE_LINK_THROUGHPUT_LIMIT_MODE_ON:GX_DEVICE_LINK_THROUGHPUT_LIMIT_MODE_OFF);
		}

	}
	catch (...)
	{
		fprintf(stderr, "Error writing parameter values.\n");
		throw;
	}
}

void CaptureDaheng::mvc_connect(VarList *group)
{
	vector<VarType *> v = group->getChildren();
	for (unsigned int i = 0; i < v.size(); i++)
	{
		connect(v[i], SIGNAL(wasEdited(VarType *)), group, SLOT(mvcEditCompleted()));
	}
	connect(group, SIGNAL(wasEdited(VarType *)), this, SLOT(changed(VarType *)));
	// v[0]->mvcEditCompleted();
}

void CaptureDaheng::changed(VarType *group)
{
	if (group->getType() == VARTYPE_ID_LIST)
	{	
		std::unique_lock<std::mutex> lock(_mutex);
		writeParameterValues(dynamic_cast<VarList *>(group));
	}
}
