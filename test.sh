#!/bin/bash
# 测试 layer-shell 是否工作

echo "启动屏保..."
./build/bin/cscreensaver --windowed --config config.toml &
PID=$!

sleep 2

echo ""
echo "检查 layer-shell surfaces:"
niri msg layers

echo ""
echo "按 Ctrl+C 结束测试，然后按 ESC 退出屏保..."
wait $PID
