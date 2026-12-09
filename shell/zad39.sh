#!/bin/bash

if [ "$#" -ne 1 ] || ! [ -f "$1" ];then
	echo "params"
	exit 1
fi 

sites=$(mktemp)
cut -d' ' -f2 "$1" | sort | uniq > "$sites"
top3=$(mktemp)
num_site=$(mktemp)

while read -r site
do
	echo "$(grep -F "$site" "$1" | wc -l) $site" >> "$num_site"
done < "$sites"

sort -nr "$num_site" | head -n 3 > "$top3"

while read -r count site
do
	num=$(grep -F "$site" "$1" | grep -F "HTTP/2.0" | wc -l)
	not_num=$(grep -F "$site" "$1" | grep -F -v "HTTP/2.0" | wc -l)
	echo "$site HTTP/2.0: $num non-..: $not_num"
done < "$top3"

rm -f "$sites" "$top3" "$num_site"