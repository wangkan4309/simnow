# 下载 OpenSSL 1.0.2u DLL (64 位)
# 这些 DLL 用于 Qt 5.9.9 的 SSL 支持

$outputDir = ".\Debug"
New-Item -ItemType Directory -Force -Path $outputDir | Out-Null

Write-Host "正在下载 OpenSSL 1.0.2u DLL..."

# 下载地址（使用 GitHub 镜像）
$baseUrl = "https://github.com/openssl/openssl/releases/download/OpenSSL_1_0_2u/"

# 尝试从多个源下载
$sources = @(
    "https://indy.fulgan.com/SSL/openssl-1.0.2u-x64_8664.zip",
    "https://slproweb.com/download/Win64OpenSSL_Light-1.0.2u.exe"
)

Write-Host "请手动下载 OpenSSL 1.0.2u："
Write-Host "1. 访问：https://slproweb.com/products/Win32OpenSSL.html"
Write-Host "2. 下载 'Win64 OpenSSL v1.0.2u' Light 版本"
Write-Host "3. 安装后复制以下文件到 Debug 目录："
Write-Host "   - ssleay32-x64.dll"
Write-Host "   - libeay32-x64.dll"
Write-Host ""
Write-Host "或者从旧版 Qt 目录复制："
Write-Host "   - C:\Qt\Tools\OpenSSL\Win_x64\bin\libssl-1_1-x64.dll (如果版本匹配)"

# 检查 Qt Tools OpenSSL 目录
$qtOpenSslDir = "C:\Qt\Tools\OpenSSL\Win_x64\bin"
if (Test-Path $qtOpenSslDir) {
    Write-Host ""
    Write-Host "发现 Qt Tools OpenSSL 目录：$qtOpenSslDir"
    Get-ChildItem $qtOpenSslDir -Filter "*.dll" | ForEach-Object {
        Write-Host "  - $($_.Name)"
    }
}

Write-Host ""
Read-Host "按回车键退出"
