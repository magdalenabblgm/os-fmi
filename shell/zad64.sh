#!/bin/bash


counter=0
comm_sum=$(mktemp)
coms=$(mktemp)
c_over=$(mktemp)

while true
do
	> "$comm_sum"
	ps -eo comm=,rss= | awk '{print $1}' | sort | uniq > "$coms"

	while read -r comm
	do
		sum=0
		while read -r comm_ps rss
		do
			sum=$(( sum + rss ))	
		done < <(ps -eo comm=,rss= | awk -v c="$comm" '$1 == c {print $1, $2}')
		echo "$comm $sum" >> "$comm_sum"
	done < "$coms"

	max_rss=$(ps -eo rss= | sort -nr | head -n 1)

	if [ "$max_rss" -le 65536 ];then
		break
	fi

	counter=$(( counter + 1 ))

	# comms over 65..
	while read -r comm sum 
	do
		if [ "$sum" -gt 65536 ];then
			echo "$comm" >> "$c_over"
		fi
	done < "$comm_sum"

	sleep 1
done 

uniq_comm=$(mktemp)
cut -d' ' -f1 "$c_over" | sort | uniq > "$uniq_comm"

mid=$(( counter / 2 ))
while read -r cmd
do
	times=$(grep -Fx "$cmd" "$c_over" | wc -l)
	if [ "$times" -ge "$mid" ] && [ "$mid" -gt 0 ];then
		echo "$cmd"
	fi
done < "$uniq_comm"

rm -f "$comm_sum" "$uniq_comm" "$coms" "$c_over"