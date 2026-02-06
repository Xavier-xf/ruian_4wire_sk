#!/bin/sh
# 守护进程
while test "1" = "1"
do
    sleep 1
    value=$(ps aux | grep MO_SK.BIN | grep -v grep | wc -l)
    if [ $value -ne 1 ]
    then
        killall MO_SK.BIN
        /app/app/MO_SK.BIN leo &
    fi
done
