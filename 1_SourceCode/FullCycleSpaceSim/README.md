# FMU_QT — FMU 算法验证工具

> 基于 Qt + fmi4cpp 的 FMU (Functional Mock-up Unit) Co-Simulation 算法验证桌面工具。

---

## 目录

- [项目简介](#项目简介)
- [技术栈](#技术栈)
- [目录结构](#目录结构)
- [架构概览](#架构概览)
- [模块说明](#模块说明)
- [核心业务流程](#核心业务流程)
- [数据结构说明](#数据结构说明)
- [配置文件格式](#配置文件格式-xml)
- [编译说明](#编译说明)
- [已知问题--待优化项](#已知问题--待优化项)

---

## 项目简介

**FMU_QT** 是一款面向控制算法工程师的验证工具，支持加载符合 **FMI 2.0 Co-Simulation** 标准的 `.fmu` 文件，在图形界面中配置输入端口数值、触发仿真步进计算，并将输出结果以表格和曲线图的形式展示。

主要特性：

- 支持同时加载多个 FMU 算法，以 Tab 页形式管理。
- 支持算法间端口关联（一个算法的输出可自动作为另一算法的输入）。
- 支持批量/循环计算控制（步数、周期时间可配）。
- 支持 XML 格式的工程配置保存与加载。
- 支持输出数据曲线显示及导出至 Excel（`.xls`）。

---

## 技术栈

| 项目 | 版本/说明 |
|---|---|
| 语言标准 | C++17 |
| GUI 框架 | Qt (QWidget) |
| FMI 库 | [fmi4cpp](https://github.com/NTNU-IHB/FMI4cpp)（FMI 2.0 Co-Simulation） |
| 图表库 | [QCustomPlot](https://www.qcustomplot.com/) |
| Excel 导出 | 自封装 `QExcel`（基于 COM/ActiveX） |
| 构建系统 | qmake / Visual Studio vcxproj |

---

## 目录结构
FMU_QT/ ├── main.cpp                         # 程序入口 
├── widget.cpp / widget.h            # 主窗口 
├── operstionWidget.cpp / .h         # 单算法操作面板 
├── fum_thread.cpp / .h              # FMU 计算线程 
├── thread_pool.cpp / .h             # 线程池 & 调度器 
├── calculate_control_dialog.cpp/.h  # 计算控制弹窗 
├── graphdialog.cpp / .h             # 曲线图显示窗口（QCustomPlot） 
├── curveShowDialog.cpp / .h         # 曲线显示对话框（已被 graphDialog 取代） 
├── addValueDialog.cpp / .h          # 输入值 & 端口关联配置弹窗
├── appkey.cpp / .h                  # 应用授权/密钥验证 
├── qcustomplot.cpp / .h             # QCustomPlot 第三方图表库
├── qexcel.cpp / .h                  # Excel 导出封装
├── ChartView.cpp / .h               # 图表视图（扩展用） 
├── FMU.vcxproj                      # Visual Studio 项目文件 
└── *.ui                             # Qt Designer UI 文件