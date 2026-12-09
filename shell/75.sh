#!/bin/bash


if [ "$#" -ne 2 ]; then
	exit 1
fi
if [ ! -f "$2" ]; then
	exit 1
fi


while IFS= read -r currteam; do
	comp_host=$(mktemp)
	grep  "$currteam" "$2"|awk '{print $2,$1}' > "$comp_host" # haydn alfa
	echo "; team $currteam"
	sort "$comp_host"
	while read -r comp host; do
		echo "$comp IN NS $host.$1."
	done < "$comp_host"

	rm "$comp_host"
done < <(awk '{print $3}' "$2" | sort | uniq)