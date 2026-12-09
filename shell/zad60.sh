#!/bin/bash

if [ "$#" -ne 2 ] || ! [ -f "$1" ] || ! [ -d "$2" ];then
	echo "params"
	exit 1
fi

while IFS= read -r file
do
	while IFS= read -r word
	do
		size=${#word}
		stars=""
		for ((i=0; i<size; i++))
		do
			stars="$stars*"
		done
		sed -i "s/\\<$word\\>/$stars/g" "$file"

	done < "$1"
done < <(find "$2" -type f -name "*.txt")