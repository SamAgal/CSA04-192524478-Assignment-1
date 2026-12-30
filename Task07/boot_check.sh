#!/bin/sh
cd "$(dirname "$0")"
{
  echo "== kernel"; uname -r
  echo "== PID 1"; ps -p 1 -o pid,comm
  echo "== dmesg (first 15 lines)"; (dmesg || sudo dmesg) 2>&1 | head -15 | cut -c1-160
  echo "== systemd-analyze"; systemd-analyze 2>&1
  systemd-analyze blame 2>/dev/null | head -10
} | tee boot_output.txt
