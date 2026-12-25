# UpMonitor 监控系统

UpMonitor 是一个基于 Qt/C++ 以 [镜片检测设备] 为例子的上位机程序。程序通过 Modbus TCP 与 PLC 通信，实时采集并显示轴、夹爪、吸嘴、相机等设备的数据与状态，并提供历史数据查询、报警/参数日志和系统设置功能。该项目作为一个大框架，可拓展性强，自行添加其他功能。

## 界面预览

![系统监控](docs/images/system-monitor.png)

![数据查询](docs/images/data-query.png)

## 主要功能

- **系统监控**：显示轴的位置、速度、跟随误差、限位/原点状态、驱动器故障码，以及夹爪、吸嘴、相机等设备状态；提供汇总卡片和曲线/表格展示。
- **数据查询**：按设备号、时间范围查询轴、夹爪、吸嘴、相机的历史数据，支持分页。
- **日志查看**：报警日志、参数日志。
- **系统设置**：PLC 通信参数、界面刷新设置、数据缓存上限等。

## 技术栈

- C++11 / Qt 5（Widgets、Svg、PrintSupport、SQL）
- Modbus TCP（libmodbus）
- QCustomPlot 曲线绘制、spdlog 日志
- SQLite 本地数据存储

## 目录结构

```text
UpMonitor/
├── main.cpp                 # 程序入口
├── UpMonitor.pro            # qmake 工程文件
├── config/config.ini        # 配置文件
├── core/                    # 配置、日志、数据库
├── dao/                     # 数据访问
├── model/                   # 数据模型
├── datamanager/             # 数据管理
├── modbustcpclient/         # Modbus TCP 客户端
├── workers/                 # 采集/数据库工作线程
├── ui/                      # 界面与各功能页面
├── resource/                # 样式和图标资源
├── sql/                     # 数据库建表脚本
└── 3rdparty/                # libmodbus、QCustomPlot、spdlog
```

## 配置与运行

1. 使用 Qt Creator 打开 `UpMonitor.pro`，选择可用的 Qt 5 64 位构建套件，构建并运行。
2. 按现场修改 `config/config.ini`：默认 PLC 为 `192.168.1.25:502`，从站号 `1`，采集周期 `200 ms`；界面刷新间隔和缓存上限也在此配置。
3. 运行时配置位于可执行文件目录的 `config/config.ini`，历史数据保存在同目录下的 `db/upmonitor.db`（SQLite）。

> 需要已安装 Qt 5 及对应编译器。当前虚拟机直接执行 `qmake` 可能提示未找到 Qt 安装，请先在 Qt Creator 中配置好 Qt 5 套件。
