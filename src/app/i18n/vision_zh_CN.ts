<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN">
<context>
    <name>AutomatedColorCalibWidget</name>
    <message>
        <source>Calibration Steps</source>
        <translation>标定步骤</translation>
    </message>
    <message>
        <source>Clear LUT</source>
        <translation>清空 LUT</translation>
    </message>
    <message>
        <source>Remove all samples</source>
        <translation>移除所有样本</translation>
    </message>
    <message>
        <source>Initialize LUT</source>
        <translation>初始化 LUT</translation>
    </message>
    <message>
        <source>Update LUT</source>
        <translation>更新 LUT</translation>
    </message>
    <message>
        <source>Select color and collect samples in image
You can find the collected samples in the config tree on the left</source>
        <translation>选择颜色并在图像中采集样本
可在左侧配置树中查看已采集的样本</translation>
    </message>
    <message>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <source>Status: </source>
        <translation>状态：</translation>
    </message>
</context>
<context>
    <name>CameraCalibrationWidget</name>
    <message>
        <source>Calibration Steps</source>
        <translation>标定步骤</translation>
    </message>
    <message>
        <source>Update control points based on the &lt;a href=&quot;https://github.com/RoboCup-SSL/ssl-vision/wiki/camera-calibration&quot;&gt;global camera id&lt;/a&gt;: </source>
        <translation>根据&lt;a href=&quot;https://github.com/RoboCup-SSL/ssl-vision/wiki/camera-calibration&quot;&gt;全局相机 ID&lt;/a&gt; 更新控制点：</translation>
    </message>
    <message>
        <source>Use OpenCV calibration with separate intrinsic and extrinsic model</source>
        <translation>使用内参和外参分离的 OpenCV 标定模型</translation>
    </message>
    <message>
        <source>Update control points</source>
        <translation>更新控制点</translation>
    </message>
    <message>
        <source>Do initial calibration</source>
        <translation>执行初始标定</translation>
    </message>
    <message>
        <source>Do full calibration</source>
        <translation>执行完整标定</translation>
    </message>
    <message>
        <source>Detect additional calibration points</source>
        <translation>检测更多标定点</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>重置</translation>
    </message>
    <message>
        <source>Root Mean Squared Error (RMSE): </source>
        <translation>均方根误差 (RMSE)：</translation>
    </message>
    <message>
        <source>Calibration Parameters</source>
        <translation>标定参数</translation>
    </message>
    <message>
        <source>Line Search Corridor Width (in mm) </source>
        <translation>线条搜索走廊宽度 (mm) </translation>
    </message>
    <message>
        <source>Initial Camera Parameters</source>
        <translation>初始相机参数</translation>
    </message>
    <message>
        <source>Camera Height (in mm) </source>
        <translation>相机高度 (mm) </translation>
    </message>
    <message>
        <source>Distortion </source>
        <translation>畸变 </translation>
    </message>
</context>
<context>
    <name>CameraIntrinsicCalibrationWidget</name>
    <message>
        <source>Pattern type:</source>
        <translation>标定板类型：</translation>
    </message>
    <message>
        <source>Checkerboard</source>
        <translation>棋盘格</translation>
    </message>
    <message>
        <source>Circles</source>
        <translation>圆点阵列</translation>
    </message>
    <message>
        <source>Asymmetric Circles</source>
        <translation>非对称圆点阵列</translation>
    </message>
    <message>
        <source>Grid Dimensions (width x height):</source>
        <translation>网格尺寸（宽 x 高）：</translation>
    </message>
    <message>
        <source>x</source>
        <translation>x</translation>
    </message>
    <message>
        <source>Pattern Configuration</source>
        <translation>标定板配置</translation>
    </message>
    <message>
        <source>Enable pattern detection here and enable display in the VisualizationPlugin.
Verify that your pattern is detected properly.
If not detected double check the grid size and pattern type and verify that greyscale image has good contrast.</source>
        <translation>在此处启用标定板检测，并在可视化插件中启用显示。
确认标定板能够正确检测。
若未检测到，请检查网格尺寸和标定板类型，并确保灰度图像具有良好的对比度。</translation>
    </message>
    <message>
        <source>Detect Pattern</source>
        <translation>检测标定板</translation>
    </message>
    <message>
        <source>Do Corner Subpixel Correction:</source>
        <translation>执行角点亚像素优化：</translation>
    </message>
    <message>
        <source>When you can see a chessboard in the image, you can start capturing data.
After each new sample, a calibration will be done and the calibration error will be shown as RMS.
Make sure to capture enough images from different poses (like ~30).</source>
        <translation>当图像中可以看到棋盘格时，即可开始采集数据。
每采集一个新样本后都会执行一次标定，并以 RMS 显示标定误差。
请确保从不同姿态采集足够数量的图像（约 30 张）。</translation>
    </message>
    <message>
        <source>Capture</source>
        <translation>采集</translation>
    </message>
    <message>
        <source>Calibrate</source>
        <translation>标定</translation>
    </message>
    <message>
        <source>Images where a chessboard was detected are saved in &apos;test-data/intrinsic_calibration&apos;.
You can load all images again to redo or tune the calibration.</source>
        <translation>检测到棋盘格的图像保存在 &apos;test-data/intrinsic_calibration&apos; 目录中。
可重新加载全部图像以重做或微调标定。</translation>
    </message>
    <message>
        <source>Load saved images</source>
        <translation>加载已保存图像</translation>
    </message>
    <message>
        <source>Reset model</source>
        <translation>重置模型</translation>
    </message>
    <message>
        <source>Images loaded: </source>
        <translation>已加载图像：</translation>
    </message>
    <message>
        <source>%1 / %2</source>
        <translation>%1 / %2</translation>
    </message>
    <message>
        <source>0 / 0</source>
        <translation>0 / 0</translation>
    </message>
    <message>
        <source>Calibration Instructions</source>
        <translation>标定说明</translation>
    </message>
    <message>
        <source>Calibration Data</source>
        <translation>标定数据</translation>
    </message>
    <message>
        <source>Number of data points: </source>
        <translation>数据点数量：</translation>
    </message>
    <message>
        <source>%1</source>
        <translation>%1</translation>
    </message>
    <message>
        <source>Calibration RMS: </source>
        <translation>标定 RMS 误差：</translation>
    </message>
    <message>
        <source>-</source>
        <translation>-</translation>
    </message>
    <message>
        <source>The calibration result can be found under 
Camera Calibrator -&gt; Camera Parameters -&gt; Intrinsic Parameters</source>
        <translation>标定结果可在左侧配置树中查看：
相机标定 -&gt; 相机参数 -&gt; 内参</translation>
    </message>
    <message>
        <source>Clear Data</source>
        <translation>清除数据</translation>
    </message>
</context>
<context>
    <name>GLLUTWidget</name>
    <message>
        <source>Show keyboard shortcuts (Ctrl-h)</source>
        <translation>显示键盘快捷键 (Ctrl-h)</translation>
    </message>
    <message>
        <source>Zoom to 100% (Home)</source>
        <translation>缩放到 100% (Home)</translation>
    </message>
    <message>
        <source>Switch Mode</source>
        <translation>切换模式</translation>
    </message>
    <message>
        <source>Display Background</source>
        <translation>显示背景</translation>
    </message>
    <message>
        <source>Display All Channels</source>
        <translation>显示所有通道</translation>
    </message>
    <message>
        <source>Undo</source>
        <translation>撤销</translation>
    </message>
    <message>
        <source>Redo</source>
        <translation>重做</translation>
    </message>
    <message>
        <source>Exclusive Channel Mode</source>
        <translation>独占通道模式</translation>
    </message>
    <message>
        <source>Clear Sampler</source>
        <translation>清空采样器</translation>
    </message>
    <message>
        <source>Keyboard and Mouse shortcuts</source>
        <translation>键盘与鼠标快捷键</translation>
    </message>
    <message>
        <source>Left-Click: Draw
Right-Click: Fill
Shift-Modifier: Erase Current Channel
Ctrl-Modifier: 9 pixel stroke
a / z or MouseWheel: Move through slices
m: switch drawing (m)odes
b: toggle (b)ackground
i:  sample entire image
c: clear sampler
</source>
        <translation>左键点击：绘制
右键点击：填充
按住 Shift：擦除当前通道
按住 Ctrl：9 像素画笔
a / z 或鼠标滚轮：切换切片
m：切换绘制模式 (m)
b：切换背景显示 (b)
i：采样整幅图像
c：清空采样器
</translation>
    </message>
</context>
<context>
    <name>GLWidget</name>
    <message>
        <source>Save Image... (Ctrl-s)</source>
        <translation>保存图像... (Ctrl-s)</translation>
    </message>
    <message>
        <source>Flip image vertically</source>
        <translation>垂直翻转图像</translation>
    </message>
    <message>
        <source>Flip image horizontally</source>
        <translation>水平翻转图像</translation>
    </message>
    <message>
        <source>Show keyboard shortcuts (Ctrl-h)</source>
        <translation>显示键盘快捷键 (Ctrl-h)</translation>
    </message>
    <message>
        <source>Zoom to Fit (Space)</source>
        <translation>自适应缩放 (Space)</translation>
    </message>
    <message>
        <source>Zoom to 100% (Home)</source>
        <translation>缩放到 100% (Home)</translation>
    </message>
    <message>
        <source>Turn display on/off (Ctrl-p)</source>
        <translation>开启/关闭显示 (Ctrl-p)</translation>
    </message>
    <message>
        <source>Keyboard and Mouse shortcuts</source>
        <translation>键盘与鼠标快捷键</translation>
    </message>
    <message>
        <source>Left-Click: Pick RGB Color
Shift-Modifier: Erase pixel from LUT
Shift-Ctrl-Modifier: Add pixel to LUT
Arrow-Keys (or Right-Drag Mouse): Panning
Page Up/Down (or Mousewheel): Zooming
Home: Reset Zoom to 100%
Space: Reset Zoom to Best Fit
Ctrl-f: Toggle Fullscreen
Ctrl-w: Toggle Detach Window</source>
        <translation>左键点击：拾取 RGB 颜色
按住 Shift：从 LUT 中擦除像素
按住 Shift+Ctrl：向 LUT 添加像素
方向键（或右键拖动）：平移
Page Up/Down（或鼠标滚轮）：缩放
Home：重置缩放到 100%
Space：重置为自适应缩放
Ctrl-f：切换全屏
Ctrl-w：切换独立窗口</translation>
    </message>
    <message>
        <source>Export image to file...</source>
        <translation>导出图像到文件...</translation>
    </message>
    <message>
        <source>PNG (*.png)</source>
        <translation>PNG 图像 (*.png)</translation>
    </message>
    <message>
        <source>Success</source>
        <translation>成功</translation>
    </message>
    <message>
        <source>PNG was saved successfully.</source>
        <translation>PNG 图像已成功保存。</translation>
    </message>
    <message>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <source>Unknown error while saving PNG.</source>
        <translation>保存 PNG 图像时发生未知错误。</translation>
    </message>
</context>
<context>
    <name>LUTColor</name>
    <message>
        <source>&lt;Clear&gt;</source>
        <translation>&lt;清除&gt;</translation>
    </message>
    <message>
        <source>Black</source>
        <translation>黑色</translation>
    </message>
    <message>
        <source>Blue</source>
        <translation>蓝色</translation>
    </message>
    <message>
        <source>Cyan</source>
        <translation>青色</translation>
    </message>
    <message>
        <source>Field Green</source>
        <translation>场地绿</translation>
    </message>
    <message>
        <source>Green</source>
        <translation>绿色</translation>
    </message>
    <message>
        <source>Orange</source>
        <translation>橙色</translation>
    </message>
    <message>
        <source>Pink</source>
        <translation>粉色</translation>
    </message>
    <message>
        <source>Undefined</source>
        <translation>未定义</translation>
    </message>
    <message>
        <source>Unnamed</source>
        <translation>未命名</translation>
    </message>
    <message>
        <source>White</source>
        <translation>白色</translation>
    </message>
    <message>
        <source>Yellow</source>
        <translation>黄色</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source>Language</source>
        <translation>语言</translation>
    </message>
    <message>
        <source>SSL-Vision System, released as GPLv3</source>
        <translation>SSL-Vision System, released as GPLv3</translation>
    </message>
    <message>
        <source>[WARNING] You are running vision from a non-standard directory.
Please launch vision from the root of the repository so it can find its configuration and assets.
</source>
        <translation>[警告] 您当前正在非标准目录中运行 vision。
请从代码仓库根目录启动 vision，以便正确加载配置文件与资源。
</translation>
    </message>
</context>
<context>
    <name>MaskWidget</name>
    <message>
        <source>Draw a mask around the field to exclude the area outside of the mask. You can add points to the image with a left click.The points form a polygonal shape that builds up the mask.
Hold Shift to remove a point. Make sure to enable the visualization of the mask in the config tree.</source>
        <translation>围绕场地绘制遮罩以排除遮罩外部区域。左键点击图像添加顶点，这些顶点将构成多边形遮罩。
按住 Shift 点击可移除顶点。请确保在左侧配置树中启用了遮罩可视化。</translation>
    </message>
    <message>
        <source>Clear mask</source>
        <translation>清除遮罩</translation>
    </message>
    <message>
        <source>Vision Mask</source>
        <translation>视觉遮罩(Mask)</translation>
    </message>
</context>
<context>
    <name>PluginAutoColorCalibration</name>
    <message>
        <source>Samples Captured: %1</source>
        <translation>已采集样本数：%1</translation>
    </message>
    <message>
        <source>Triggered calibration</source>
        <translation>已触发标定</translation>
    </message>
</context>
<context>
    <name>PluginDVR</name>
    <message>
        <source>Warning! FPS limiter not enabled!</source>
        <translation>警告！未启用 FPS 限制器！</translation>
    </message>
    <message>
        <source>The FPS limiter is not enabled. Writing all frames could take a toll on your computer. You can enable the FPS limiter on the left under DVR Settings. Do you still want to continue?</source>
        <translation>尚未启用 FPS 限制器。写入所有帧可能会给计算机带来较大负载。您可以在左侧“DVR 设置”中启用 FPS 限制器。是否仍要继续？</translation>
    </message>
    <message>
        <source>Select Directory to store</source>
        <translation>选择存储目录</translation>
    </message>
    <message>
        <source>Select Directory to Load</source>
        <translation>选择加载目录</translation>
    </message>
    <message>
        <source>Loading Movie from Files...</source>
        <translation>正在从文件加载录像...</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>Select Directory to Save</source>
        <translation>选择保存目录</translation>
    </message>
    <message>
        <source>Saving Movie to PNG Files...</source>
        <translation>正在将录像保存为 PNG 文件...</translation>
    </message>
    <message>
        <source>Pausing.</source>
        <translation>已暂停。</translation>
    </message>
    <message>
        <source>Recording mode. %1 frames in buffer. </source>
        <translation>录制模式。缓冲区中已有 %1 帧。</translation>
    </message>
    <message>
        <source>Currently storing all frames. </source>
        <translation>当前正在存储所有帧。</translation>
    </message>
    <message>
        <source>Currently writing %1 frames per second to disk. </source>
        <translation>当前正以每秒 %1 帧写入磁盘。</translation>
    </message>
    <message>
        <source>Past Max Frame Limit! Now Shift-Recoding!</source>
        <translation>已超出最大帧数限制！正在滚动覆盖录制！</translation>
    </message>
    <message>
        <source>Past Max Frame Limit! Dropping Frames!</source>
        <translation>已超出最大帧数限制！正在丢弃帧！</translation>
    </message>
    <message>
        <source>Recorded %1 Frame(s)</source>
        <translation>已录制 %1 帧</translation>
    </message>
    <message>
        <source>Live Pass-Through.</source>
        <translation>实时直通模式。</translation>
    </message>
    <message>
        <source>Showing Live-View.</source>
        <translation>正在显示实时画面。</translation>
    </message>
    <message>
        <source>Paused Playback at Frame %1/%2 (%3%).</source>
        <translation>回放已暂停于第 %1/%2 帧 (%3%)。</translation>
    </message>
    <message>
        <source>Running Playback at Frame %1/%2 (%3%).</source>
        <translation>正在回放第 %1/%2 帧 (%3%)。</translation>
    </message>
</context>
<context>
    <name>PluginDVRWidget</name>
    <message>
        <source>Refresh Paused Image</source>
        <translation>刷新暂停画面</translation>
    </message>
    <message>
        <source>DVR Recorder Mode</source>
        <translation>DVR 录制模式</translation>
    </message>
    <message>
        <source>Pause Mode</source>
        <translation>暂停模式</translation>
    </message>
    <message>
        <source>Live Mode (DVR Off)</source>
        <translation>实时模式（关闭 DVR）</translation>
    </message>
    <message>
        <source>Mode Selection</source>
        <translation>模式选择</translation>
    </message>
    <message>
        <source>Record</source>
        <translation>录制</translation>
    </message>
    <message>
        <source>Continuously record and save</source>
        <translation>连续录制并保存</translation>
    </message>
    <message>
        <source>New Recording</source>
        <translation>新建录制</translation>
    </message>
    <message>
        <source>Load Recording</source>
        <translation>加载录像</translation>
    </message>
    <message>
        <source>Save Recording</source>
        <translation>保存录像</translation>
    </message>
    <message>
        <source>Seek to First Frame</source>
        <translation>跳至第一帧</translation>
    </message>
    <message>
        <source>Seek to Previous Frame</source>
        <translation>上一帧</translation>
    </message>
    <message>
        <source>Pause Playback</source>
        <translation>暂停回放</translation>
    </message>
    <message>
        <source>Seek to Next Frame</source>
        <translation>下一帧</translation>
    </message>
    <message>
        <source>Seek to Last Frame</source>
        <translation>跳至最后一帧</translation>
    </message>
    <message>
        <source>Play Recording</source>
        <translation>播放录像</translation>
    </message>
    <message>
        <source>Live View</source>
        <translation>实时视图</translation>
    </message>
    <message>
        <source>Loop Playback</source>
        <translation>循环播放</translation>
    </message>
    <message>
        <source>Manage Recordings</source>
        <translation>录像管理</translation>
    </message>
    <message>
        <source>Record and Playback</source>
        <translation>录制与回放</translation>
    </message>
</context>
<context>
    <name>PluginName</name>
    <message>
        <source>Auto Color Calibration</source>
        <translation>自动颜色标定</translation>
    </message>
    <message>
        <source>Camera Calibration</source>
        <translation>相机标定</translation>
    </message>
    <message>
        <source>Camera Intrinsic Calibration</source>
        <translation>相机内参标定</translation>
    </message>
    <message>
        <source>DVR</source>
        <translation>DVR 录像</translation>
    </message>
    <message>
        <source>DetectBalls</source>
        <translation>球检测</translation>
    </message>
    <message>
        <source>DetectRobots</source>
        <translation>机器人检测</translation>
    </message>
    <message>
        <source>Distribute</source>
        <translation>图像分发</translation>
    </message>
    <message>
        <source>FindBlobs</source>
        <translation>色块查找</translation>
    </message>
    <message>
        <source>Legacy Network Output</source>
        <translation>旧版网络输出</translation>
    </message>
    <message>
        <source>Mask</source>
        <translation>遮罩(Mask)</translation>
    </message>
    <message>
        <source>Network Output</source>
        <translation>网络输出</translation>
    </message>
    <message>
        <source>Publish Geometry</source>
        <translation>发布场地几何</translation>
    </message>
    <message>
        <source>RunlengthEncode</source>
        <translation>游程编码</translation>
    </message>
    <message>
        <source>Segmentation</source>
        <translation>颜色分割</translation>
    </message>
    <message>
        <source>Unnamed</source>
        <translation>未命名</translation>
    </message>
    <message>
        <source>Visualization</source>
        <translation>可视化</translation>
    </message>
    <message>
        <source>YUV Calibration</source>
        <translation>YUV 颜色标定</translation>
    </message>
</context>
<context>
    <name>TimeWidget</name>
    <message>
        <source>TimeControl</source>
        <translation>时间控制</translation>
    </message>
    <message>
        <source>No Info Available</source>
        <translation>暂无可用信息</translation>
    </message>
    <message>
        <source>No Time Selected</source>
        <translation>未选择时间</translation>
    </message>
</context>
<context>
    <name>VarTypes</name>
    <message>
        <source>Variable</source>
        <translation>变量</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>值</translation>
    </message>
    <message>
        <source>Vision System</source>
        <translation>视觉系统</translation>
    </message>
    <message>
        <source>Save Settings</source>
        <translation>保存设置</translation>
    </message>
    <message>
        <source>Save Settings!</source>
        <translation>保存设置</translation>
    </message>
    <message>
        <source>Search settings...</source>
        <translation>搜索设置...</translation>
    </message>
    <message>
        <source>AOI height</source>
        <translation>感兴趣区域高度 (AOI)</translation>
    </message>
    <message>
        <source>AOI left</source>
        <translation>感兴趣区域左边界 (AOI)</translation>
    </message>
    <message>
        <source>AOI top</source>
        <translation>感兴趣区域上边界 (AOI)</translation>
    </message>
    <message>
        <source>AOI width</source>
        <translation>感兴趣区域宽度 (AOI)</translation>
    </message>
    <message>
        <source>Acquisition</source>
        <translation>图像采集</translation>
    </message>
    <message>
        <source>Add</source>
        <translation>添加</translation>
    </message>
    <message>
        <source>Add Team...</source>
        <translation>添加队伍...</translation>
    </message>
    <message>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <source>Auto Color Calibration</source>
        <translation>自动颜色标定</translation>
    </message>
    <message>
        <source>Auto Expose</source>
        <translation>自动曝光</translation>
    </message>
    <message>
        <source>Auto Exposure</source>
        <translation>自动曝光</translation>
    </message>
    <message>
        <source>Auto Gain</source>
        <translation>自动增益</translation>
    </message>
    <message>
        <source>Auto Publish</source>
        <translation>自动发布</translation>
    </message>
    <message>
        <source>Auto White Balance</source>
        <translation>自动白平衡</translation>
    </message>
    <message>
        <source>Auto!</source>
        <translation>自动标定</translation>
    </message>
    <message>
        <source>Balance Ratio Blue</source>
        <translation>蓝通道白平衡比率</translation>
    </message>
    <message>
        <source>Balance Ratio Green</source>
        <translation>绿通道白平衡比率</translation>
    </message>
    <message>
        <source>Balance Ratio Red</source>
        <translation>红通道白平衡比率</translation>
    </message>
    <message>
        <source>Ball Color</source>
        <translation>球颜色</translation>
    </message>
    <message>
        <source>Ball Detection</source>
        <translation>球检测</translation>
    </message>
    <message>
        <source>Ball Properties</source>
        <translation>球属性</translation>
    </message>
    <message>
        <source>Ball Radius</source>
        <translation>球半径</translation>
    </message>
    <message>
        <source>Ball Z-Height</source>
        <translation>球 Z 轴高度</translation>
    </message>
    <message>
        <source>Ball-In-Field Extra Space (mm)</source>
        <translation>场内球检测外扩余量 (mm)</translation>
    </message>
    <message>
        <source>Ball-In-Field Filter</source>
        <translation>场内球过滤器</translation>
    </message>
    <message>
        <source>Ball-In-Goal Filter</source>
        <translation>球门内球过滤器</translation>
    </message>
    <message>
        <source>Basler GigE</source>
        <translation>Basler GigE 相机</translation>
    </message>
    <message>
        <source>Black</source>
        <translation>黑色</translation>
    </message>
    <message>
        <source>Black sample</source>
        <translation>黑色样本</translation>
    </message>
    <message>
        <source>Blob Finding</source>
        <translation>色块查找</translation>
    </message>
    <message>
        <source>Blue</source>
        <translation>蓝色</translation>
    </message>
    <message>
        <source>Blue Team</source>
        <translation>蓝队</translation>
    </message>
    <message>
        <source>Blue Value</source>
        <translation>蓝色值</translation>
    </message>
    <message>
        <source>Blue sample</source>
        <translation>蓝色样本</translation>
    </message>
    <message>
        <source>BlueFox2</source>
        <translation>BlueFox2 相机</translation>
    </message>
    <message>
        <source>BlueFox3</source>
        <translation>BlueFox3 相机</translation>
    </message>
    <message>
        <source>BottomTouchLine</source>
        <translation>下边线</translation>
    </message>
    <message>
        <source>Boundary Width Goal Line</source>
        <translation>球门线外边界宽度</translation>
    </message>
    <message>
        <source>Boundary Width Touch Line</source>
        <translation>边线外边界宽度</translation>
    </message>
    <message>
        <source>Brightness</source>
        <translation>亮度</translation>
    </message>
    <message>
        <source>Calibration Parameters</source>
        <translation>标定参数</translation>
    </message>
    <message>
        <source>Calibration Points</source>
        <translation>标定点</translation>
    </message>
    <message>
        <source>Calibration point</source>
        <translation>标定点</translation>
    </message>
    <message>
        <source>Calibration points</source>
        <translation>标定点列表</translation>
    </message>
    <message>
        <source>Cam Index</source>
        <translation>相机索引</translation>
    </message>
    <message>
        <source>Camera Calibrator</source>
        <translation>相机标定</translation>
    </message>
    <message>
        <source>Camera ID</source>
        <translation>相机 ID</translation>
    </message>
    <message>
        <source>Camera Intrinsic Calibration</source>
        <translation>相机内参标定</translation>
    </message>
    <message>
        <source>Camera Parameters</source>
        <translation>相机参数</translation>
    </message>
    <message>
        <source>Capture Control</source>
        <translation>采集控制</translation>
    </message>
    <message>
        <source>Capture Module</source>
        <translation>采集模块</translation>
    </message>
    <message>
        <source>Capture Settings</source>
        <translation>采集设置</translation>
    </message>
    <message>
        <source>Center Circle Radius</source>
        <translation>中圈半径</translation>
    </message>
    <message>
        <source>Center Line</source>
        <translation>中线</translation>
    </message>
    <message>
        <source>Center Marker Settings</source>
        <translation>中心色标设置</translation>
    </message>
    <message>
        <source>Center.x</source>
        <translation>圆心 X</translation>
    </message>
    <message>
        <source>Center.y</source>
        <translation>圆心 Y</translation>
    </message>
    <message>
        <source>CenterCircle</source>
        <translation>中圈</translation>
    </message>
    <message>
        <source>CenterLine</source>
        <translation>中线</translation>
    </message>
    <message>
        <source>Chip fix loss</source>
        <translation>挑球弹跳衰减模型</translation>
    </message>
    <message>
        <source>Color</source>
        <translation>颜色</translation>
    </message>
    <message>
        <source>Color Mode</source>
        <translation>色彩模式</translation>
    </message>
    <message>
        <source>Color Threshold</source>
        <translation>颜色阈值</translation>
    </message>
    <message>
        <source>Color Twist</source>
        <translation>色彩校正矩阵</translation>
    </message>
    <message>
        <source>Control Point 0</source>
        <translation>控制点 0</translation>
    </message>
    <message>
        <source>Control Point 1</source>
        <translation>控制点 1</translation>
    </message>
    <message>
        <source>Control Point 2</source>
        <translation>控制点 2</translation>
    </message>
    <message>
        <source>Control Point 3</source>
        <translation>控制点 3</translation>
    </message>
    <message>
        <source>Control point 0 field x</source>
        <translation>控制点 0 场地 X</translation>
    </message>
    <message>
        <source>Control point 0 field y</source>
        <translation>控制点 0 场地 Y</translation>
    </message>
    <message>
        <source>Control point 0 image x</source>
        <translation>控制点 0 图像 X</translation>
    </message>
    <message>
        <source>Control point 0 image y</source>
        <translation>控制点 0 图像 Y</translation>
    </message>
    <message>
        <source>Control point 0 name</source>
        <translation>控制点 0 名称</translation>
    </message>
    <message>
        <source>Control point 1 field x</source>
        <translation>控制点 1 场地 X</translation>
    </message>
    <message>
        <source>Control point 1 field y</source>
        <translation>控制点 1 场地 Y</translation>
    </message>
    <message>
        <source>Control point 1 image x</source>
        <translation>控制点 1 图像 X</translation>
    </message>
    <message>
        <source>Control point 1 image y</source>
        <translation>控制点 1 图像 Y</translation>
    </message>
    <message>
        <source>Control point 1 name</source>
        <translation>控制点 1 名称</translation>
    </message>
    <message>
        <source>Control point 2 field x</source>
        <translation>控制点 2 场地 X</translation>
    </message>
    <message>
        <source>Control point 2 field y</source>
        <translation>控制点 2 场地 Y</translation>
    </message>
    <message>
        <source>Control point 2 image x</source>
        <translation>控制点 2 图像 X</translation>
    </message>
    <message>
        <source>Control point 2 image y</source>
        <translation>控制点 2 图像 Y</translation>
    </message>
    <message>
        <source>Control point 2 name</source>
        <translation>控制点 2 名称</translation>
    </message>
    <message>
        <source>Control point 3 field x</source>
        <translation>控制点 3 场地 X</translation>
    </message>
    <message>
        <source>Control point 3 field y</source>
        <translation>控制点 3 场地 Y</translation>
    </message>
    <message>
        <source>Control point 3 image x</source>
        <translation>控制点 3 图像 X</translation>
    </message>
    <message>
        <source>Control point 3 image y</source>
        <translation>控制点 3 图像 Y</translation>
    </message>
    <message>
        <source>Control point 3 name</source>
        <translation>控制点 3 名称</translation>
    </message>
    <message>
        <source>Conversion Settings</source>
        <translation>格式转换设置</translation>
    </message>
    <message>
        <source>Convex Hull Points</source>
        <translation>凸包顶点</translation>
    </message>
    <message>
        <source>Copy LUT</source>
        <translation>复制 LUT</translation>
    </message>
    <message>
        <source>Cov corner measurement x</source>
        <translation>角点测量协方差 X</translation>
    </message>
    <message>
        <source>Cov corner measurement y</source>
        <translation>角点测量协方差 Y</translation>
    </message>
    <message>
        <source>Cov line segment measurement x</source>
        <translation>线段测量协方差 X</translation>
    </message>
    <message>
        <source>Cov line segment measurement y</source>
        <translation>线段测量协方差 Y</translation>
    </message>
    <message>
        <source>Cyan</source>
        <translation>青色</translation>
    </message>
    <message>
        <source>Cyan sample</source>
        <translation>青色样本</translation>
    </message>
    <message>
        <source>DC1394</source>
        <translation>DC1394 相机</translation>
    </message>
    <message>
        <source>DVR FPS Limit</source>
        <translation>DVR FPS 上限</translation>
    </message>
    <message>
        <source>DVR Record Continuous</source>
        <translation>DVR 连续录制</translation>
    </message>
    <message>
        <source>DVR Settings</source>
        <translation>DVR 设置</translation>
    </message>
    <message>
        <source>Daheng</source>
        <translation>大恒相机 (Daheng)</translation>
    </message>
    <message>
        <source>Damping (xy) on first hop</source>
        <translation>首次弹跳水平阻尼 (xy)</translation>
    </message>
    <message>
        <source>Damping (xy) on other hops</source>
        <translation>后续弹跳水平阻尼 (xy)</translation>
    </message>
    <message>
        <source>Damping (z)</source>
        <translation>垂直阻尼 (z)</translation>
    </message>
    <message>
        <source>Defaults</source>
        <translation>默认配置</translation>
    </message>
    <message>
        <source>Distance (mm)</source>
        <translation>距离 (mm)</translation>
    </message>
    <message>
        <source>Division A</source>
        <translation>A 组场地 (Division A)</translation>
    </message>
    <message>
        <source>Division B</source>
        <translation>B 组场地 (Division B)</translation>
    </message>
    <message>
        <source>Duplicate Merge Distance (mm)</source>
        <translation>重复目标合并距离 (mm)</translation>
    </message>
    <message>
        <source>Enable</source>
        <translation>启用</translation>
    </message>
    <message>
        <source>Enable DVR FPS Limiter</source>
        <translation>启用 DVR FPS 限制器</translation>
    </message>
    <message>
        <source>Enable Filter</source>
        <translation>启用过滤器</translation>
    </message>
    <message>
        <source>Enabled</source>
        <translation>已启用</translation>
    </message>
    <message>
        <source>End angle</source>
        <translation>结束角度</translation>
    </message>
    <message>
        <source>Expected Area Mean (sq-mm)</source>
        <translation>预期面积均值 (平方毫米)</translation>
    </message>
    <message>
        <source>Expected Area StdDev (sq-pixels)</source>
        <translation>预期面积标准差 (平方像素)</translation>
    </message>
    <message>
        <source>Expected Max Area (sq-pixels)</source>
        <translation>预期最大面积 (平方像素)</translation>
    </message>
    <message>
        <source>Expected Min Area (sq-pixels)</source>
        <translation>预期最小面积 (平方像素)</translation>
    </message>
    <message>
        <source>Expected StdDev</source>
        <translation>预期标准差</translation>
    </message>
    <message>
        <source>Expected StdDev (sq-mm)</source>
        <translation>预期标准差 (平方毫米)</translation>
    </message>
    <message>
        <source>Expose Overlapped</source>
        <translation>重叠曝光</translation>
    </message>
    <message>
        <source>Expose [us]</source>
        <translation>曝光时间 [μs]</translation>
    </message>
    <message>
        <source>Extrinsic Parameters</source>
        <translation>外参</translation>
    </message>
    <message>
        <source>Field Arcs</source>
        <translation>场地圆弧</translation>
    </message>
    <message>
        <source>Field Configuration</source>
        <translation>场地配置</translation>
    </message>
    <message>
        <source>Field Green</source>
        <translation>场地绿</translation>
    </message>
    <message>
        <source>Field Green sample</source>
        <translation>场地绿样本</translation>
    </message>
    <message>
        <source>Field Length</source>
        <translation>场地长度</translation>
    </message>
    <message>
        <source>Field Lines</source>
        <translation>场地线条</translation>
    </message>
    <message>
        <source>Field Lines/Arcs</source>
        <translation>场地线条/圆弧</translation>
    </message>
    <message>
        <source>Field Width</source>
        <translation>场地宽度</translation>
    </message>
    <message>
        <source>Fix focal length</source>
        <translation>固定焦距</translation>
    </message>
    <message>
        <source>Fix k1</source>
        <translation>固定畸变系数 k1</translation>
    </message>
    <message>
        <source>Fix k2</source>
        <translation>固定畸变系数 k2</translation>
    </message>
    <message>
        <source>Fix k3</source>
        <translation>固定畸变系数 k3</translation>
    </message>
    <message>
        <source>Fix principle point</source>
        <translation>固定主点</translation>
    </message>
    <message>
        <source>Fix tangential distortion</source>
        <translation>固定切向畸变</translation>
    </message>
    <message>
        <source>Flycapture</source>
        <translation>FlyCapture 相机</translation>
    </message>
    <message>
        <source>Frame Rate</source>
        <translation>帧率</translation>
    </message>
    <message>
        <source>Frame Rate [fps]</source>
        <translation>帧率 [fps]</translation>
    </message>
    <message>
        <source>Framerate (FPS)</source>
        <translation>帧率 (FPS)</translation>
    </message>
    <message>
        <source>Gain</source>
        <translation>增益</translation>
    </message>
    <message>
        <source>Gain [dB]</source>
        <translation>增益 [dB]</translation>
    </message>
    <message>
        <source>Gamma</source>
        <translation>伽马值</translation>
    </message>
    <message>
        <source>Gamma enabled</source>
        <translation>启用伽马校正</translation>
    </message>
    <message>
        <source>Gaussian Size Filter</source>
        <translation>高斯尺寸过滤器</translation>
    </message>
    <message>
        <source>Generate Color Test Image</source>
        <translation>生成彩色测试图</translation>
    </message>
    <message>
        <source>Generator</source>
        <translation>测试图生成器</translation>
    </message>
    <message>
        <source>Geometry Filters</source>
        <translation>几何过滤器</translation>
    </message>
    <message>
        <source>Global</source>
        <translation>全局设置</translation>
    </message>
    <message>
        <source>Goal Depth</source>
        <translation>球门深度</translation>
    </message>
    <message>
        <source>Goal Height</source>
        <translation>球门高度</translation>
    </message>
    <message>
        <source>Goal Line to Penalty Mark</source>
        <translation>球门线至点球点距离</translation>
    </message>
    <message>
        <source>Goal Substitution Area Width</source>
        <translation>球门换人区宽度</translation>
    </message>
    <message>
        <source>Goal Width</source>
        <translation>球门宽度</translation>
    </message>
    <message>
        <source>Green</source>
        <translation>绿色</translation>
    </message>
    <message>
        <source>Green sample</source>
        <translation>绿色样本</translation>
    </message>
    <message>
        <source>HDR Mode</source>
        <translation>HDR 模式</translation>
    </message>
    <message>
        <source>HalfwayLine</source>
        <translation>半场中线</translation>
    </message>
    <message>
        <source>Have Angles</source>
        <translation>包含角度信息</translation>
    </message>
    <message>
        <source>Height</source>
        <translation>高度</translation>
    </message>
    <message>
        <source>Height (pixels)</source>
        <translation>高度 (像素)</translation>
    </message>
    <message>
        <source>HikMvCam</source>
        <translation>海康威视 (HikMvCam)</translation>
    </message>
    <message>
        <source>Histogram Filter</source>
        <translation>直方图过滤器</translation>
    </message>
    <message>
        <source>Histogram Settings</source>
        <translation>直方图设置</translation>
    </message>
    <message>
        <source>Image Capture</source>
        <translation>图像采集</translation>
    </message>
    <message>
        <source>Image Height</source>
        <translation>图像高度</translation>
    </message>
    <message>
        <source>Image Mask</source>
        <translation>图像遮罩(Mask)</translation>
    </message>
    <message>
        <source>Image Offset X</source>
        <translation>图像 X 偏移</translation>
    </message>
    <message>
        <source>Image Offset Y</source>
        <translation>图像 Y 偏移</translation>
    </message>
    <message>
        <source>Image Width</source>
        <translation>图像宽度</translation>
    </message>
    <message>
        <source>Image boundary for edge detection</source>
        <translation>边缘检测图像边界</translation>
    </message>
    <message>
        <source>Image height</source>
        <translation>图像高度</translation>
    </message>
    <message>
        <source>Image width</source>
        <translation>图像宽度</translation>
    </message>
    <message>
        <source>Interval (seconds)</source>
        <translation>间隔 (秒)</translation>
    </message>
    <message>
        <source>Intrinsic Parameters</source>
        <translation>内参</translation>
    </message>
    <message>
        <source>LUT 3D</source>
        <translation>3D 颜色查找表 (LUT)</translation>
    </message>
    <message>
        <source>LUT Source</source>
        <translation>LUT 来源</translation>
    </message>
    <message>
        <source>LeftFieldLeftPenaltyStretch</source>
        <translation>左半场左侧禁区线</translation>
    </message>
    <message>
        <source>LeftFieldRightPenaltyStretch</source>
        <translation>左半场右侧禁区线</translation>
    </message>
    <message>
        <source>LeftGoalLine</source>
        <translation>左球门线</translation>
    </message>
    <message>
        <source>LeftPenaltyStretch</source>
        <translation>左禁区前沿线</translation>
    </message>
    <message>
        <source>Legacy Double-Size Field Multicast Port</source>
        <translation>旧版双倍场地组播端口</translation>
    </message>
    <message>
        <source>Legacy Network Output</source>
        <translation>旧版网络输出</translation>
    </message>
    <message>
        <source>Limit Frame Rate</source>
        <translation>限制帧率</translation>
    </message>
    <message>
        <source>Line Thickness</source>
        <translation>线宽</translation>
    </message>
    <message>
        <source>Line thickness</source>
        <translation>线宽</translation>
    </message>
    <message>
        <source>Load Image File</source>
        <translation>加载图像文件</translation>
    </message>
    <message>
        <source>Local Number of Cameras</source>
        <translation>本地相机数量</translation>
    </message>
    <message>
        <source>Marker Detect Mode</source>
        <translation>色标检测模式</translation>
    </message>
    <message>
        <source>Marker Image</source>
        <translation>色标图像</translation>
    </message>
    <message>
        <source>Marker Image Cols</source>
        <translation>色标图像列数</translation>
    </message>
    <message>
        <source>Marker Image File</source>
        <translation>色标图像文件</translation>
    </message>
    <message>
        <source>Marker Image Rows</source>
        <translation>色标图像行数</translation>
    </message>
    <message>
        <source>Marker4Image ratio</source>
        <translation>色标图像比例</translation>
    </message>
    <message>
        <source>Mask</source>
        <translation>遮罩(Mask)</translation>
    </message>
    <message>
        <source>Max Area (sq-pixels)</source>
        <translation>最大面积 (平方像素)</translation>
    </message>
    <message>
        <source>Max Ball Count</source>
        <translation>最大球数</translation>
    </message>
    <message>
        <source>Max Black/Whiteness</source>
        <translation>最大黑白度</translation>
    </message>
    <message>
        <source>Max Error</source>
        <translation>最大误差</translation>
    </message>
    <message>
        <source>Max Field-Greenness</source>
        <translation>最大场地绿度</translation>
    </message>
    <message>
        <source>Max Framerate</source>
        <translation>最大帧率</translation>
    </message>
    <message>
        <source>Max Frames</source>
        <translation>最大帧数</translation>
    </message>
    <message>
        <source>Max Height (pixels)</source>
        <translation>最大高度 (像素)</translation>
    </message>
    <message>
        <source>Max Marker Center Dist (mm)</source>
        <translation>最大色标中心距 (mm)</translation>
    </message>
    <message>
        <source>Max Markeryness</source>
        <translation>最大色标度</translation>
    </message>
    <message>
        <source>Max Num Markers To Detect</source>
        <translation>最大检测色标数</translation>
    </message>
    <message>
        <source>Max Query Distance</source>
        <translation>最大查询距离</translation>
    </message>
    <message>
        <source>Max Robot Radius</source>
        <translation>最大机器人半径</translation>
    </message>
    <message>
        <source>Max Robots</source>
        <translation>最大机器人数量</translation>
    </message>
    <message>
        <source>Max Width (pixels)</source>
        <translation>最大宽度 (像素)</translation>
    </message>
    <message>
        <source>Max angle</source>
        <translation>最大角度</translation>
    </message>
    <message>
        <source>Max distance</source>
        <translation>最大距离</translation>
    </message>
    <message>
        <source>Max distance of edge from camera</source>
        <translation>边缘距相机最大距离</translation>
    </message>
    <message>
        <source>Min Area (sq-pixels)</source>
        <translation>最小面积 (平方像素)</translation>
    </message>
    <message>
        <source>Min Black/Whiteness</source>
        <translation>最小黑白度</translation>
    </message>
    <message>
        <source>Min Field-Greenness</source>
        <translation>最小场地绿度</translation>
    </message>
    <message>
        <source>Min Greenness</source>
        <translation>最小绿度</translation>
    </message>
    <message>
        <source>Min Height (pixels)</source>
        <translation>最小高度 (像素)</translation>
    </message>
    <message>
        <source>Min Markeryness</source>
        <translation>最小色标度</translation>
    </message>
    <message>
        <source>Min Width (pixels)</source>
        <translation>最小宽度 (像素)</translation>
    </message>
    <message>
        <source>Mirror Left/Right</source>
        <translation>左右镜像</translation>
    </message>
    <message>
        <source>Mirror Top/Down</source>
        <translation>上下镜像</translation>
    </message>
    <message>
        <source>Mode</source>
        <translation>模式</translation>
    </message>
    <message>
        <source>Models</source>
        <translation>物理模型</translation>
    </message>
    <message>
        <source>Multicast Address</source>
        <translation>组播地址</translation>
    </message>
    <message>
        <source>Multicast Interface</source>
        <translation>组播网卡接口</translation>
    </message>
    <message>
        <source>Multicast Port</source>
        <translation>组播端口</translation>
    </message>
    <message>
        <source>Name</source>
        <translation>名称</translation>
    </message>
    <message>
        <source>Near Robot Filter</source>
        <translation>近机器人过滤器</translation>
    </message>
    <message>
        <source>Network Output</source>
        <translation>网络输出</translation>
    </message>
    <message>
        <source>Number of Arcs</source>
        <translation>圆弧数量</translation>
    </message>
    <message>
        <source>Number of Line Segments</source>
        <translation>线段数量</translation>
    </message>
    <message>
        <source>Orange</source>
        <translation>橙色</translation>
    </message>
    <message>
        <source>Orange sample</source>
        <translation>橙色样本</translation>
    </message>
    <message>
        <source>Other Markers Settings</source>
        <translation>辅助色标设置</translation>
    </message>
    <message>
        <source>P1.x</source>
        <translation>起点 P1.x</translation>
    </message>
    <message>
        <source>P1.y</source>
        <translation>起点 P1.y</translation>
    </message>
    <message>
        <source>P2.x</source>
        <translation>终点 P2.x</translation>
    </message>
    <message>
        <source>P2.y</source>
        <translation>终点 P2.y</translation>
    </message>
    <message>
        <source>Pattern</source>
        <translation>色标图案</translation>
    </message>
    <message>
        <source>Pattern Fitting</source>
        <translation>图案拟合</translation>
    </message>
    <message>
        <source>Penalty Area Depth</source>
        <translation>禁区深度</translation>
    </message>
    <message>
        <source>Penalty Area Width</source>
        <translation>禁区宽度</translation>
    </message>
    <message>
        <source>Pink</source>
        <translation>粉色</translation>
    </message>
    <message>
        <source>Pink sample</source>
        <translation>粉色样本</translation>
    </message>
    <message>
        <source>Pixel Clock</source>
        <translation>像素时钟</translation>
    </message>
    <message>
        <source>Pixel Format</source>
        <translation>像素格式</translation>
    </message>
    <message>
        <source>Points separation</source>
        <translation>采样点间距</translation>
    </message>
    <message>
        <source>Publish</source>
        <translation>发布</translation>
    </message>
    <message>
        <source>Publish Geometry</source>
        <translation>发布场地几何</translation>
    </message>
    <message>
        <source>Publish Legacy Geometry</source>
        <translation>发布旧版场地几何</translation>
    </message>
    <message>
        <source>Publish!</source>
        <translation>立即发布</translation>
    </message>
    <message>
        <source>Radius</source>
        <translation>半径</translation>
    </message>
    <message>
        <source>Read from files</source>
        <translation>从文件读取</translation>
    </message>
    <message>
        <source>Red Value</source>
        <translation>红色值</translation>
    </message>
    <message>
        <source>Refresh</source>
        <translation>刷新</translation>
    </message>
    <message>
        <source>Relative height</source>
        <translation>相对高度</translation>
    </message>
    <message>
        <source>Relative height offset</source>
        <translation>相对高度偏移</translation>
    </message>
    <message>
        <source>Relative width</source>
        <translation>相对宽度</translation>
    </message>
    <message>
        <source>Relative width offset</source>
        <translation>相对宽度偏移</translation>
    </message>
    <message>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <source>Reset</source>
        <translation>重置</translation>
    </message>
    <message>
        <source>Reset Parameters</source>
        <translation>重置参数</translation>
    </message>
    <message>
        <source>Resulting Frame Rate</source>
        <translation>实际帧率</translation>
    </message>
    <message>
        <source>RightFieldLeftPenaltyStretch</source>
        <translation>右半场左侧禁区线</translation>
    </message>
    <message>
        <source>RightFieldRightPenaltyStretch</source>
        <translation>右半场右侧禁区线</translation>
    </message>
    <message>
        <source>RightGoalLine</source>
        <translation>右球门线</translation>
    </message>
    <message>
        <source>RightPenaltyStretch</source>
        <translation>右禁区前沿线</translation>
    </message>
    <message>
        <source>RoboCup SSL Multi-Cam</source>
        <translation>RoboCup SSL Multi-Cam</translation>
    </message>
    <message>
        <source>Robot Detection</source>
        <translation>机器人检测</translation>
    </message>
    <message>
        <source>Robot Height (mm)</source>
        <translation>机器人高度 (mm)</translation>
    </message>
    <message>
        <source>Robot Tag</source>
        <translation>机器人标签</translation>
    </message>
    <message>
        <source>Rolling acceleration [m/s^2]</source>
        <translation>滚动加速度 [m/s²]</translation>
    </message>
    <message>
        <source>Run length encode</source>
        <translation>游程编码</translation>
    </message>
    <message>
        <source>Scan Radius (pixels)</source>
        <translation>扫描半径 (像素)</translation>
    </message>
    <message>
        <source>Sharpen</source>
        <translation>锐化</translation>
    </message>
    <message>
        <source>Shift Video On Exceeding</source>
        <translation>超出帧数时滚动覆盖</translation>
    </message>
    <message>
        <source>Shrink Ratio</source>
        <translation>收缩比例</translation>
    </message>
    <message>
        <source>Shutter</source>
        <translation>快门</translation>
    </message>
    <message>
        <source>Sliding acceleration [m/s^2]</source>
        <translation>滑动加速度 [m/s²]</translation>
    </message>
    <message>
        <source>Spinnaker</source>
        <translation>Spinnaker 相机</translation>
    </message>
    <message>
        <source>Splitter</source>
        <translation>画面分割器</translation>
    </message>
    <message>
        <source>Start</source>
        <translation>开始</translation>
    </message>
    <message>
        <source>Start angle</source>
        <translation>起始角度</translation>
    </message>
    <message>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <source>Straight Two-Phase</source>
        <translation>两阶段直线运动模型</translation>
    </message>
    <message>
        <source>Switch factor</source>
        <translation>切换系数</translation>
    </message>
    <message>
        <source>Target FPS</source>
        <translation>目标 FPS</translation>
    </message>
    <message>
        <source>Team</source>
        <translation>队伍</translation>
    </message>
    <message>
        <source>Team Name</source>
        <translation>队伍名称</translation>
    </message>
    <message>
        <source>Teams</source>
        <translation>队伍配置</translation>
    </message>
    <message>
        <source>TopTouchLine</source>
        <translation>上边线</translation>
    </message>
    <message>
        <source>Total Number of Cameras</source>
        <translation>总相机数量</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <source>Uniform</source>
        <translation>均匀采样</translation>
    </message>
    <message>
        <source>Unique Patterns</source>
        <translation>唯一图案</translation>
    </message>
    <message>
        <source>Update</source>
        <translation>更新</translation>
    </message>
    <message>
        <source>Use intrinsic guess</source>
        <translation>使用内参初值</translation>
    </message>
    <message>
        <source>Video</source>
        <translation>视频文件</translation>
    </message>
    <message>
        <source>Video 4 Linux</source>
        <translation>Video4Linux 相机</translation>
    </message>
    <message>
        <source>Visualization</source>
        <translation>可视化</translation>
    </message>
    <message>
        <source>WB Blue</source>
        <translation>白平衡蓝</translation>
    </message>
    <message>
        <source>WB Green</source>
        <translation>白平衡绿</translation>
    </message>
    <message>
        <source>WB Red</source>
        <translation>白平衡红</translation>
    </message>
    <message>
        <source>Webcam</source>
        <translation>网络摄像头</translation>
    </message>
    <message>
        <source>Weight Area</source>
        <translation>面积权重</translation>
    </message>
    <message>
        <source>Weight Center-Dist</source>
        <translation>中心距权重</translation>
    </message>
    <message>
        <source>Weight Next-Angle-Dist</source>
        <translation>相邻角度差权重</translation>
    </message>
    <message>
        <source>Weight Next-Dist</source>
        <translation>相邻距离权重</translation>
    </message>
    <message>
        <source>Weights</source>
        <translation>颜色权重</translation>
    </message>
    <message>
        <source>White</source>
        <translation>白色</translation>
    </message>
    <message>
        <source>White Balance</source>
        <translation>白平衡</translation>
    </message>
    <message>
        <source>White Balance Blue</source>
        <translation>蓝通道白平衡</translation>
    </message>
    <message>
        <source>White Balance Red</source>
        <translation>红通道白平衡</translation>
    </message>
    <message>
        <source>White sample</source>
        <translation>白色样本</translation>
    </message>
    <message>
        <source>Width</source>
        <translation>宽度</translation>
    </message>
    <message>
        <source>Width (pixels)</source>
        <translation>宽度 (像素)</translation>
    </message>
    <message>
        <source>X Offset</source>
        <translation>X 偏移</translation>
    </message>
    <message>
        <source>Y Offset</source>
        <translation>Y 偏移</translation>
    </message>
    <message>
        <source>YUV Calibrator</source>
        <translation>YUV 颜色标定</translation>
    </message>
    <message>
        <source>Yellow</source>
        <translation>黄色</translation>
    </message>
    <message>
        <source>Yellow Team</source>
        <translation>黄队</translation>
    </message>
    <message>
        <source>Yellow sample</source>
        <translation>黄色样本</translation>
    </message>
    <message>
        <source>absolute value</source>
        <translation>绝对值</translation>
    </message>
    <message>
        <source>auto</source>
        <translation>自动</translation>
    </message>
    <message>
        <source>auto balance</source>
        <translation>自动白平衡</translation>
    </message>
    <message>
        <source>auto exposure</source>
        <translation>自动曝光</translation>
    </message>
    <message>
        <source>auto gain</source>
        <translation>自动增益</translation>
    </message>
    <message>
        <source>auto refresh params</source>
        <translation>自动刷新参数</translation>
    </message>
    <message>
        <source>black level</source>
        <translation>黑电平</translation>
    </message>
    <message>
        <source>blobs</source>
        <translation>色块</translation>
    </message>
    <message>
        <source>brightness</source>
        <translation>亮度</translation>
    </message>
    <message>
        <source>calibration result</source>
        <translation>标定结果</translation>
    </message>
    <message>
        <source>calibration result pillars</source>
        <translation>标定结果立柱</translation>
    </message>
    <message>
        <source>calibration result pillars height</source>
        <translation>标定结果立柱高度</translation>
    </message>
    <message>
        <source>cam idx</source>
        <translation>相机索引</translation>
    </message>
    <message>
        <source>camera calibration</source>
        <translation>相机标定</translation>
    </message>
    <message>
        <source>camera calibration markers</source>
        <translation>相机标定标记</translation>
    </message>
    <message>
        <source>camera index</source>
        <translation>相机索引</translation>
    </message>
    <message>
        <source>capture format</source>
        <translation>采集格式</translation>
    </message>
    <message>
        <source>capture mode</source>
        <translation>采集模式</translation>
    </message>
    <message>
        <source>capture settings</source>
        <translation>采集设置</translation>
    </message>
    <message>
        <source>channel</source>
        <translation>通道</translation>
    </message>
    <message>
        <source>chessboard</source>
        <translation>棋盘格</translation>
    </message>
    <message>
        <source>chessboard capture dT</source>
        <translation>棋盘格采集间隔 dT</translation>
    </message>
    <message>
        <source>color mode</source>
        <translation>色彩模式</translation>
    </message>
    <message>
        <source>complete edge detection</source>
        <translation>完整边缘检测</translation>
    </message>
    <message>
        <source>contrast</source>
        <translation>对比度</translation>
    </message>
    <message>
        <source>convergence timeout (s)</source>
        <translation>收敛超时 (秒)</translation>
    </message>
    <message>
        <source>convert to mode</source>
        <translation>目标转换模式</translation>
    </message>
    <message>
        <source>corner sq_diff threshold</source>
        <translation>角点平方差阈值</translation>
    </message>
    <message>
        <source>corner sub pixel detection</source>
        <translation>角点亚像素检测</translation>
    </message>
    <message>
        <source>de-bayer</source>
        <translation>去拜耳 (De-Bayer)</translation>
    </message>
    <message>
        <source>de-bayer method</source>
        <translation>去拜耳方法</translation>
    </message>
    <message>
        <source>de-bayer pattern</source>
        <translation>拜耳阵列模式</translation>
    </message>
    <message>
        <source>de-bayer y16 bits</source>
        <translation>Y16 去拜耳位数</translation>
    </message>
    <message>
        <source>default</source>
        <translation>默认值</translation>
    </message>
    <message>
        <source>defulat</source>
        <translation>默认值</translation>
    </message>
    <message>
        <source>detected edges</source>
        <translation>检测到的边缘</translation>
    </message>
    <message>
        <source>directory</source>
        <translation>目录</translation>
    </message>
    <message>
        <source>dist_coeff_k1</source>
        <translation>畸变系数 k1</translation>
    </message>
    <message>
        <source>dist_coeff_k2</source>
        <translation>畸变系数 k2</translation>
    </message>
    <message>
        <source>dist_coeff_k3</source>
        <translation>畸变系数 k3</translation>
    </message>
    <message>
        <source>dist_coeff_p1</source>
        <translation>畸变系数 p1</translation>
    </message>
    <message>
        <source>dist_coeff_p2</source>
        <translation>畸变系数 p2</translation>
    </message>
    <message>
        <source>distortion</source>
        <translation>畸变系数</translation>
    </message>
    <message>
        <source>enable</source>
        <translation>启用</translation>
    </message>
    <message>
        <source>enable gamma correction</source>
        <translation>启用伽马校正</translation>
    </message>
    <message>
        <source>enabled</source>
        <translation>已启用</translation>
    </message>
    <message>
        <source>epsilon</source>
        <translation>收敛容差 (epsilon)</translation>
    </message>
    <message>
        <source>exposure</source>
        <translation>曝光</translation>
    </message>
    <message>
        <source>exposure time (μs)</source>
        <translation>曝光时间 (μs)</translation>
    </message>
    <message>
        <source>field_x</source>
        <translation>场地 X</translation>
    </message>
    <message>
        <source>field_y</source>
        <translation>场地 Y</translation>
    </message>
    <message>
        <source>field_z</source>
        <translation>场地 Z</translation>
    </message>
    <message>
        <source>file</source>
        <translation>文件</translation>
    </message>
    <message>
        <source>focal length</source>
        <translation>焦距</translation>
    </message>
    <message>
        <source>focal_length_x</source>
        <translation>焦距 fx</translation>
    </message>
    <message>
        <source>focal_length_y</source>
        <translation>焦距 fy</translation>
    </message>
    <message>
        <source>focus</source>
        <translation>对焦</translation>
    </message>
    <message>
        <source>frame rate</source>
        <translation>帧率</translation>
    </message>
    <message>
        <source>framerate</source>
        <translation>帧率</translation>
    </message>
    <message>
        <source>gain</source>
        <translation>增益</translation>
    </message>
    <message>
        <source>gamma</source>
        <translation>伽马值</translation>
    </message>
    <message>
        <source>global camera id</source>
        <translation>全局相机 ID</translation>
    </message>
    <message>
        <source>greyscale</source>
        <translation>灰度图</translation>
    </message>
    <message>
        <source>grid height</source>
        <translation>网格高度</translation>
    </message>
    <message>
        <source>grid width</source>
        <translation>网格宽度</translation>
    </message>
    <message>
        <source>height</source>
        <translation>高度</translation>
    </message>
    <message>
        <source>hue</source>
        <translation>色调</translation>
    </message>
    <message>
        <source>image</source>
        <translation>图像</translation>
    </message>
    <message>
        <source>image mask hull</source>
        <translation>图像遮罩凸包</translation>
    </message>
    <message>
        <source>image_x</source>
        <translation>图像 X</translation>
    </message>
    <message>
        <source>image_y</source>
        <translation>图像 Y</translation>
    </message>
    <message>
        <source>initial distortion</source>
        <translation>初始畸变</translation>
    </message>
    <message>
        <source>iris</source>
        <translation>光圈</translation>
    </message>
    <message>
        <source>left</source>
        <translation>左边界</translation>
    </message>
    <message>
        <source>limit mode</source>
        <translation>帧率限制模式</translation>
    </message>
    <message>
        <source>line search corridor width</source>
        <translation>线条搜索走廊宽度</translation>
    </message>
    <message>
        <source>manual exposure (μs)</source>
        <translation>手动曝光 (μs)</translation>
    </message>
    <message>
        <source>max iterations</source>
        <translation>最大迭代次数</translation>
    </message>
    <message>
        <source>max regions</source>
        <translation>最大区域数</translation>
    </message>
    <message>
        <source>max runs</source>
        <translation>最大游程数</translation>
    </message>
    <message>
        <source>maxAngle</source>
        <translation>最大角度</translation>
    </message>
    <message>
        <source>maxDistance</source>
        <translation>最大距离</translation>
    </message>
    <message>
        <source>min_blob_area</source>
        <translation>最小色块面积</translation>
    </message>
    <message>
        <source>min_blob_area ratio</source>
        <translation>最小色块面积比</translation>
    </message>
    <message>
        <source>number of threads</source>
        <translation>线程数</translation>
    </message>
    <message>
        <source>one-push</source>
        <translation>单次自动触发</translation>
    </message>
    <message>
        <source>pattern image dir</source>
        <translation>图案图像目录</translation>
    </message>
    <message>
        <source>pixel format</source>
        <translation>像素格式</translation>
    </message>
    <message>
        <source>point</source>
        <translation>标定点</translation>
    </message>
    <message>
        <source>principal point x</source>
        <translation>主点 X</translation>
    </message>
    <message>
        <source>principal point y</source>
        <translation>主点 Y</translation>
    </message>
    <message>
        <source>principal_point_x</source>
        <translation>主点 cx</translation>
    </message>
    <message>
        <source>principal_point_y</source>
        <translation>主点 cy</translation>
    </message>
    <message>
        <source>print stack timings</source>
        <translation>打印视觉栈耗时</translation>
    </message>
    <message>
        <source>print timings</source>
        <translation>打印耗时</translation>
    </message>
    <message>
        <source>q0</source>
        <translation>四元数 q0</translation>
    </message>
    <message>
        <source>q1</source>
        <translation>四元数 q1</translation>
    </message>
    <message>
        <source>q2</source>
        <translation>四元数 q2</translation>
    </message>
    <message>
        <source>q3</source>
        <translation>四元数 q3</translation>
    </message>
    <message>
        <source>raw height</source>
        <translation>原始高度</translation>
    </message>
    <message>
        <source>raw width</source>
        <translation>原始宽度</translation>
    </message>
    <message>
        <source>re-read params</source>
        <translation>重新读取参数</translation>
    </message>
    <message>
        <source>reduced image width for chessboard detection</source>
        <translation>棋盘格检测缩放图像宽度</translation>
    </message>
    <message>
        <source>reset bus</source>
        <translation>重置总线</translation>
    </message>
    <message>
        <source>ringbuffer size</source>
        <translation>环形缓冲区大小</translation>
    </message>
    <message>
        <source>robot tag</source>
        <translation>机器人标签</translation>
    </message>
    <message>
        <source>rvec x</source>
        <translation>旋转向量 X</translation>
    </message>
    <message>
        <source>rvec y</source>
        <translation>旋转向量 Y</translation>
    </message>
    <message>
        <source>rvec z</source>
        <translation>旋转向量 Z</translation>
    </message>
    <message>
        <source>saturation</source>
        <translation>饱和度</translation>
    </message>
    <message>
        <source>sharpness</source>
        <translation>锐度</translation>
    </message>
    <message>
        <source>shutter</source>
        <translation>快门</translation>
    </message>
    <message>
        <source>shutter/exposure</source>
        <translation>快门/曝光</translation>
    </message>
    <message>
        <source>start capture</source>
        <translation>开始采集</translation>
    </message>
    <message>
        <source>stop capture</source>
        <translation>停止采集</translation>
    </message>
    <message>
        <source>temperature</source>
        <translation>色温</translation>
    </message>
    <message>
        <source>thresholded</source>
        <translation>阈值分割图</translation>
    </message>
    <message>
        <source>top</source>
        <translation>上边界</translation>
    </message>
    <message>
        <source>trigger</source>
        <translation>触发</translation>
    </message>
    <message>
        <source>trigger delay</source>
        <translation>触发延迟</translation>
    </message>
    <message>
        <source>tvec x</source>
        <translation>平移向量 X</translation>
    </message>
    <message>
        <source>tvec y</source>
        <translation>平移向量 Y</translation>
    </message>
    <message>
        <source>tvec z</source>
        <translation>平移向量 Z</translation>
    </message>
    <message>
        <source>tx</source>
        <translation>平移 X (tx)</translation>
    </message>
    <message>
        <source>ty</source>
        <translation>平移 Y (ty)</translation>
    </message>
    <message>
        <source>type</source>
        <translation>类型</translation>
    </message>
    <message>
        <source>tz</source>
        <translation>平移 Z (tz)</translation>
    </message>
    <message>
        <source>u</source>
        <translation>U 分量</translation>
    </message>
    <message>
        <source>upscale</source>
        <translation>放大倍数</translation>
    </message>
    <message>
        <source>use</source>
        <translation>使用</translation>
    </message>
    <message>
        <source>use 1394B</source>
        <translation>使用 IEEE 1394B</translation>
    </message>
    <message>
        <source>use ISO800</source>
        <translation>使用 ISO800</translation>
    </message>
    <message>
        <source>use absolute</source>
        <translation>使用绝对值</translation>
    </message>
    <message>
        <source>use openCV camera model</source>
        <translation>使用 OpenCV 相机模型</translation>
    </message>
    <message>
        <source>v</source>
        <translation>V 分量</translation>
    </message>
    <message>
        <source>value</source>
        <translation>值</translation>
    </message>
    <message>
        <source>value B</source>
        <translation>B 分量值</translation>
    </message>
    <message>
        <source>value G</source>
        <translation>G 分量值</translation>
    </message>
    <message>
        <source>value R</source>
        <translation>R 分量值</translation>
    </message>
    <message>
        <source>value U</source>
        <translation>U 分量值</translation>
    </message>
    <message>
        <source>value V</source>
        <translation>V 分量值</translation>
    </message>
    <message>
        <source>was_read</source>
        <translation>已读取</translation>
    </message>
    <message>
        <source>weight</source>
        <translation>权重</translation>
    </message>
    <message>
        <source>white balance</source>
        <translation>白平衡</translation>
    </message>
    <message>
        <source>white shading</source>
        <translation>白场校正</translation>
    </message>
    <message>
        <source>width</source>
        <translation>宽度</translation>
    </message>
    <message>
        <source>window size</source>
        <translation>窗口大小</translation>
    </message>
    <message>
        <source>x</source>
        <translation>X 坐标</translation>
    </message>
    <message>
        <source>y</source>
        <translation>Y 坐标</translation>
    </message>
</context>
<context>
    <name>VideoWidget</name>
    <message>
        <source>Video Display</source>
        <translation>视频显示</translation>
    </message>
    <message>
        <source>TextLabel</source>
        <translation>文本标签</translation>
    </message>
    <message>
        <source>no stats</source>
        <translation>无统计信息</translation>
    </message>
    <message>
        <source>Toggle Separate Window</source>
        <translation>切换独立窗口</translation>
    </message>
    <message>
        <source>Ctrl+W</source>
        <translation>Ctrl+W</translation>
    </message>
    <message>
        <source>Toggle Fullscreen</source>
        <translation>切换全屏</translation>
    </message>
    <message>
        <source>Ctrl+F</source>
        <translation>Ctrl+F</translation>
    </message>
    <message>
        <source>Flip Vertically</source>
        <translation>垂直翻转</translation>
    </message>
    <message>
        <source>Flip Horizontally</source>
        <translation>水平翻转</translation>
    </message>
    <message>
        <source>Rendering On/Off</source>
        <translation>开启/关闭渲染</translation>
    </message>
    <message>
        <source>Toggle separate window (Ctrl-w)</source>
        <translation>切换独立窗口 (Ctrl-w)</translation>
    </message>
    <message>
        <source>Toggle Fullscreen (Ctrl-f)</source>
        <translation>切换全屏 (Ctrl-f)</translation>
    </message>
    <message>
        <source>Capture: %1 fps | Display: %2 fps | %3 its/s</source>
        <translation>采集：%1 fps | 显示：%2 fps | %3 次/秒</translation>
    </message>
</context>
</TS>
