@echo off
echo ========================================
echo    清理 Keil 编译输出文件
echo ========================================
echo.

cd /d "C:\卓工\智慧电子钟与计算器\STM32\大作业\Calculator"

echo 清理 Project 目录...
del /q "Project\*.uvguix.*" 2>nul
del /q "Project\*.bak" 2>nul
del /q "Project\*.dep" 2>nul

echo 清理 Objects 目录...
if exist "Project\Objects" (
    del /q "Project\Objects\*.*" 2>nul
)

echo 清理 Listings 目录...
if exist "Project\Listings" (
    del /q "Project\Listings\*.*" 2>nul
)

echo.
echo ========================================
echo    清理完成！
echo ========================================
echo.
echo 请在 Keil 中执行：
echo   1. Project -^> Clean Targets
echo   2. Project -^> Rebuild all target files
echo.
pause
