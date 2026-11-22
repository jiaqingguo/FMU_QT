@echo off
rem =====================================================================
rem  FullCycleSpaceSim 一键编译脚本（Release / x64 / MSVC v143）
rem  步骤：1) qmake 生成 VS 工程   2) MSBuild 编译 Release
rem        3) 拷贝 SoftData 内容到 exe 目录
rem        4) 拷贝 fmu\bin 运行时 DLL（fmi4cpp 及其依赖，release 版）
rem  说明：脚本以自身所在目录为工程根目录，双击或在命令行运行均可
rem =====================================================================
setlocal

rem ---------- 工具路径配置（环境变化时修改这里） ----------
set "QTDIR=D:\Qt\Qt5.14.2\5.14.2\msvc2017_64"
set "QMAKE=%QTDIR%\bin\qmake.exe"
set "MSBUILD=C:\Program Files\Microsoft Visual Studio\2022\Professional\MSBuild\Current\Bin\MSBuild.exe"

rem ---------- 自动探测本机已安装的最新 Windows SDK 版本 ----------
set "SDKVER="
for /f "delims=" %%v in ('dir /b /ad /o-n "C:\Program Files (x86)\Windows Kits\10\Include" 2^>nul') do if not defined SDKVER set "SDKVER=%%v"
if not defined SDKVER set "SDKVER=10.0.26100.0"

set "PROJ_DIR=%~dp0"
set "BUILD_DIR=%PROJ_DIR%build_vs"
set "OUT_DIR=%BUILD_DIR%\release"

echo ============================================================
echo  开始构建 FullCycleSpaceSim（Release / x64）
echo ============================================================

rem ---------- 第 1 步：生成 VS 工程 ----------
echo [1/4] 生成 VS 工程到 build_vs ...
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
pushd "%BUILD_DIR%"
"%QMAKE%" -tp vc "..\FullCycleSpaceSim.pro"
if errorlevel 1 goto :error
popd

rem ---------- 第 2 步：MSBuild 编译 Release ----------
echo [2/4] 编译 Release 版本 ...
"%MSBUILD%" "%BUILD_DIR%\FullCycleSpaceSim.vcxproj" -p:Configuration=Release -p:Platform=x64 -p:PlatformToolset=v143 -p:WindowsTargetPlatformVersion=%SDKVER% -m -nologo -v:m
if errorlevel 1 goto :error

if not exist "%OUT_DIR%\FullCycleSpaceSim.exe" goto :error

rem ---------- 第 3 步：拷贝 SoftData 内容到 exe 目录 ----------
echo [3/4] 拷贝 SoftData 内容到 exe 目录 ...
if exist "%PROJ_DIR%SoftData" xcopy /E /I /Y "%PROJ_DIR%SoftData\*" "%OUT_DIR%\" >nul

rem ---------- 第 4 步：拷贝 FMU 运行时 DLL（release 版）到 exe 目录 ----------
echo [4/4] 拷贝 FMU 运行时依赖 dll 到 exe 目录 ...
for %%d in (bz2.dll fmi4cpp.dll pugixml.dll zip.dll zlib1.dll) do (
    if exist "%PROJ_DIR%fmu\bin\%%d" copy /Y "%PROJ_DIR%fmu\bin\%%d" "%OUT_DIR%\" >nul
)


echo ============================================================
echo  构建完成：%OUT_DIR%\FullCycleSpaceSim.exe
echo  （未部署 Qt 运行库：运行 exe 需将 Qt 的 bin 目录加入 PATH）
echo ============================================================
pause
exit /b 0

:error
echo ============================================================
echo  构建失败，请检查上方错误信息
echo ============================================================
pause
exit /b 1
