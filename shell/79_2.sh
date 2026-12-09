#!/bin/bash


if [ "$#" -ne 2 ];then
	echo "params"
	exit 1
fi
if [ ! -d "$1" ] || [ ! -d "$2" ];then
	exit 1
fi
temp=$(mktemp)

src=$(realpath "$1")
dest=$(realpath "$2")

while IFS= read -r filename; do
	dir=$(dirname "$filename") #$1/a/b/c/f
	name=$(basename "$filename") #f
	dir="${dir#$src/}" #a/b/c/f
	dir="${dir%/$name}" #a/b/c
	mkdir -p "$dest/$dir"
	touch "$dest/$dir/$name"2

	cut -d'=' -f1 "$filename"|sort|uniq > "$temp"
	while IFS= read -r key; do
		count=$(awk -F'=' -v key="$key" '$1 == key {count++} END {print count+0}' "$filename")

		if [ "$count" -gt 1 ]; then
			echo "$key:" >> "$dest/$dir/$name"2
			echo "" >> "$dest/$dir/$name"2
			awk -F'=' -v key="$key" '$1 == key {print "\t- " $2}' "$filename" >> "$dest/$dir/$name"2
			echo "" >> "$dest/$dir/$name"2
		else
			value=$(awk -F'=' -v key="$key" '$1 == key {print $2; exit}' "$filename")
			echo "$key: $value" >> "$dest/$dir/$name"2
			echo "" >> "$dest/$dir/$name"2
		fi 

	done < "$temp"

done < <(find "$src" -type f -name "*.bcf")

rm "$temp"