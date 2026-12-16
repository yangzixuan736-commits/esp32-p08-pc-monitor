# ESP32 电脑性能监视器 · P08

电脑每秒经 USB 串口发送一次 CPU 和内存占用率。板子开独立局域网，手机端只读，不需要联网。四位数码管、按键和彩灯的参考接线见 Board.h，只有核心板也能看手机页面。

> 电脑采样 → USB 串口传输 → ESP32 校验 → 手机浏览器显示

[主程序](P08_PCMonitor/P08_PCMonitor.ino) · [完整工程](P08_PCMonitor/) · [PlatformIO 配置](P08_PCMonitor/platformio.ini) · [编译方式](#编译方式)

## 工作原理

1. **把电脑负载写成一行文本**　电脑端的 `sample()` 用 `psutil` 统计一秒内的处理器占用率，再读取内存占用率。两个百分数取整后组成类似 `PC,45,63` 的文本。末尾的换行符标记一条记录结束，方便开发板分辨连续到达的数据。
2. **收到完整记录再更新**　`receiveSample()` 逐个接收字符，遇到换行才解析。程序检查开头的 `PC`、两个数值的范围和末尾是否有多余字符。只有合格的记录才会刷新 `lastSample`，因此一行错误数据不会覆盖上一次有效读数。
3. **区分零负载和失去联系**　网页从 `/data` 读取占用率和在线标记。超过 4.5 秒没有有效记录时，程序把 `haveData` 设为假。网页下一次刷新就会隐藏旧数字，避免让人误以为电脑仍在发送数据。

**动手验证**　先关闭电脑端脚本，用串口监视器逐行发送带换行的 `PC,0,50` 和 `PC,101,50`。第一行应让网页显示处理器占用率为 0%。第二行超出范围，页面不会显示 101%。停止发送几秒后，数字应变为横线。

## 连接与操作

1. 把 Settings.h 的热点密码改成自己的 8 至 63 位密码，上传程序并关闭 Arduino 串口监视器。
2. 在此目录打开 PowerShell，运行 `python -m pip install -r requirements.txt`，再运行 `python -m serial.tools.list_ports` 查本次端口，最后运行 `python monitor.py COM16`。若端口变了，替换 COM16。Ctrl+C 退出。
3. 手机连 Desk-Meter，浏览器输入 http://192.168.4.1/ 查看两项读数。页面每秒轮询一次。
4. 数码管默认显示 CPU，K1（GPIO32）按下切换内存，高音为内存，低音为 CPU。GPIO13 的五颗 WS2812B 从绿转红，CPU 首次达到 90% 时 GPIO27 蜂鸣一次，降到 85% 以下再允许提醒。

电脑端输出可和任务管理器趋势比较。停止脚本，约 5 秒后面板应提示等待数据。若串口被占用，关闭其他串口工具。也可通过串口手发 `PC,45,63` 加换行测试。

## 编译方式

下载仓库并解压，保留 [P08_PCMonitor](P08_PCMonitor/) 目录名和内部结构。本文中的工程目录均指这个子目录。

配套文件　[Board.h](P08_PCMonitor/Board.h) · [Dashboard.h](P08_PCMonitor/Dashboard.h) · [monitor.py](P08_PCMonitor/monitor.py) · [requirements.txt](P08_PCMonitor/requirements.txt) · [Settings.h](P08_PCMonitor/Settings.h)

- **Arduino IDE**　在开发板管理器安装 Espressif 的 esp32 4.0.0，打开 [P08_PCMonitor.ino](P08_PCMonitor/P08_PCMonitor.ino)，选择 ESP32 Dev Module、4 MB Flash 和 Huge APP 分区，点击“验证”。
- **PlatformIO**　在 VS Code 单独打开含有 [platformio.ini](P08_PCMonitor/platformio.ini) 的工程目录并点击 Build，或在该目录执行 `pio run`。[pio/main.cpp](P08_PCMonitor/pio/main.cpp) 引入同一份主程序。
- **串口**　选择本次识别的 USB 串口，波特率为 115200。同一时刻只允许一个程序占用串口。

首次使用前请替换示例热点密码。个人配置只在本机填写，提交代码前请移除真实凭据。

本项目已按经典 ESP32-WROOM-32 的目标配置完成编译检查，尚未在具体底板上完整实测。烧录会替换当前应用。接线前请断电，按实物确认引脚和驱动型号，ESP32 的 GPIO 使用 3.3 V 逻辑。
