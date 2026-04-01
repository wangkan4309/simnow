@echo off
echo ========================================
echo OpenSSL 1.0.2u DLL 下载脚本
echo ========================================
echo.

set DLL_URL=https://github.com/zhuzhengjian/openssl-1.0.2u-win64/raw/master/openssl-1.0.2u/bin/libssl-1_1-x64.dll
set CRYPTO_URL=https://github.com/zhuzhengjian/openssl-1.0.2u-win64/raw/master/openssl-1.0.2u/bin/libcrypto-1_1-x64.dll

echo 正在下载 libssl-1_1-x64.dll...
powershell -Command "Invoke-WebRequest -Uri '%DLL_URL%' -OutFile 'libssl-1_1-x64.dll'"

echo 正在下载 libcrypto-1_1-x64.dll...
powershell -Command "Invoke-WebRequest -Uri '%CRYPTO_URL%' -OutFile 'libcrypto-1_1-x64.dll'"

echo.
echo 下载完成！请将 DLL 文件复制到以下目录：
echo   - Debug\
echo   - x64\Debug\ (如果存在)
echo.
pause
