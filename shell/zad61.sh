#!/bin/bash

if [ "$#" -lt 2 ]; then
	echo "params"
	exit 1
fi

limit="$1"
start=$(date +%s)
count=0

shift # removes $1 to get all remaining arguments in $@

while true
do
	"$@" 1>/dev/null 2>/dev/null
	count=$(( count + 1 ))
	passed=$(( $(date +%s) - start ))
	if [ "$passed" -ge "$limit" ];then
		echo "Ran the command '$1' $count times for $passed seconds."
		avg=$(echo "scale=2; $passed / $count" | bc)
		echo "Avg runtime: $avg seconds."
		break
	fi
done