# build.ps1 - 用于修复 VS2026 + xmake 环境问题
$env:_CL_ = '/I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\ucrt" /I"C:\Program Files (x86)\Windows Kits\10\Include\10.0.26100.0\shared" /std:c++17'
$env:_LINK_ = '/LIBPATH:"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\um\x64" /LIBPATH:"C:\Program Files (x86)\Windows Kits\10\Lib\10.0.26100.0\ucrt\x64"'

# 执行 xmake 命令（支持传参，如 clean, -v 等）
xmake $args