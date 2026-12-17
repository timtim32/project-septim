#!/bin/sh
# Prints, as JSON, the last line of the current run's RHI.log (then game.log, the launcher's) that contains TEXT:
#   last_log_line.sh "Point shadows:"   ->   {"line": "Point shadows: original projected actor shadows"}
# For check files: sh sh toolchain/tools/checks/last_log_line.sh "Point shadows:" / expect sh.line contains ...
run=$(ls -td build/macos/runs/*/ | head -1)
line=$(grep -hF "$1" "${run}RHI.log" "${run}game.log" 2>/dev/null | tail -1 | sed 's/\\/\\\\/g; s/"/\\"/g')
printf '{"line": "%s"}\n' "$line"
