@echo off
setlocal

echo === 1. Verification de JUCE ===
if not exist "JUCE" (
    echo Clonage de JUCE 8.0.4...
    git clone --depth 1 --branch 8.0.4 https://github.com/juce-framework/JUCE.git JUCE
)

echo === 2. Configuration CMake (Windows x64) ===
cmake -B build_win -G "Visual Studio 17 2022" -A x64
if %errorlevel% neq 0 exit /b %errorlevel%

echo === 3. Compilation VST3 et Standalone (Release) ===
cmake --build build_win --config Release --parallel
if %errorlevel% neq 0 exit /b %errorlevel%

echo === 4. Creation du package ZIP v1.0.0 ===
if exist "win_release" rmdir /s /q "win_release"
mkdir "win_release"

xcopy /E /I /Y "build_win\AccessitCompressor_artefacts\Release\VST3\Accessit Compressor.vst3" "win_release\Accessit Compressor.vst3"
copy /Y "build_win\AccessitCompressor_artefacts\Release\Standalone\Accessit Compressor.exe" "win_release\"
copy /Y "LICENSE" "win_release\LICENSE.txt"

(
echo Accessit Compressor v1.0.0 ^(Windows PC 64-bit^) - Licence GNU GPLv3
echo.
echo Installation :
echo 1. Copiez le dossier "Accessit Compressor.vst3" dans :
echo    C:\Program Files\Common Files\VST3\
echo 2. Lancez "Accessit Compressor.exe" pour utiliser la version autonome.
) > "win_release\LISEZ-MOI.txt"

powershell -Command "Compress-Archive -Path 'win_release\*' -DestinationPath 'Accessit_Compressor_v1.0.0_GPLv3_Windows_x64.zip' -Force"
rmdir /s /q "win_release"

echo === Termine : Accessit_Compressor_v1.0.0_GPLv3_Windows_x64.zip ===
pause
