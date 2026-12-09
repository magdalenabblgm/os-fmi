#!/bin/bash

# find jpg
# stat -c "%y" file = data za vs snimka
# cut datata samo d1 > file
# uniq file
# while read file data[0]=start
# .. if data[i+1]!=data[i]+1 -> krai ->nov start
# <- podskazkata date -d "$curr +1 day" +%F
# prev = curr curr=data[i++]
# <- if popdskazkata != curr prev=end , curr=start
# if data[kraen indeks] -> data[k i]=end

# mkdir -p "$2/.."


if [ "$#" -ne 2 ];then
	echo "params"
	exit 1
fi
if ! [ -d "$1" ];then
	echo "dir"
	exit 1
fi

if ! [ -d "$2" ];then
	mkdir -p "$2"
fi

dates=$(mktemp)
date_file=$(mktemp)

while IFS= read -r file
do
	date=$(stat -c "%y" "$file" | cut -d' ' -f1)
	echo "$date $file" >> "$date_file"

done < <(find "$1" -type f -name "*.jpg")


cut -d' ' -f1 "$date_file" | sort | uniq > "$dates"

if [ ! -s "$dates" ];then
	rm -f "$dates" "$date_file"
	exit 0
fi

start=$(head -n 1 "$dates")
prev="$start"
dirs=$(mktemp)
check=1

while IFS= read -r date
do
	if [ "$check" -eq 1 ];then
		check=0
		continue
	fi

	prev_plus1=$(date -d "$prev +1 day" +'%Y-%m-%d')
	if ! [ "$date" == "$prev_plus1" ];then
		echo "${start}_${prev}" >> "$dirs"
		start="$date"
	fi		
	prev="$date"
done < "$dates"

echo "${start}_${prev}" >> "$dirs"


while IFS= read -r dir
do
	mkdir -p "$2/$dir"
	start=$(echo "$dir" | cut -d'_' -f1)
	end=$(echo "$dir" | cut -d'_' -f2)

	while IFS=' ' read -r file_date file
	do
		if [[ "$file_date" == "$start" || "$file_date" > "$start" ]] && [[ "$file_date" < "$end" || "$file_date" == "$end" ]]; then
			cp "$file" "$2/$dir/"
		fi
	done < "$date_file"

done < "$dirs"

rm -f "$dates" "$date_file" "$dirs"