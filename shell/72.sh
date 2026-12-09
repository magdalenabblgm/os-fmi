#!/bin/bash

if [ "$#" -ne 2 ];then
	echo "params"
	exit 1
fi

curr_num=$("$1")
status=$?
curr_date=$(date "+%F %H:%M:%S")

if [ "$status" -ne 0 ];then 
	exit 3
fi

echo "$curr_num $curr_date" >> "$2"

target_day=$(date -d "$curr_date" +%A)
from_hour=$(date -d "$curr_date" +%H)
sum=0
count=0

while read -r num date_
do
	day=$(date -d "$date_" +%A)
	from=$(date -d "$date_" +%H)
	if [ "$day" == "$target_day" ] && [ "$from" -eq "$from_hour" ]; then
		sum=$(( sum + num ))
		count=$(( count + 1 ))
	fi		
done < "$2"

if [ "$count" -gt 1 ];then
	A=$(echo "scale=2; $sum / $count / 2" | bc)
	B=$(( sum * 2 / count ))

	if ! [ "$(echo "$A <= $curr_num" | bc)" -eq 1 ] || ! [ "$curr_num" -le "$B" ]; then
		echo "$curr_date: $curr_num abnormal"
	fi
fi