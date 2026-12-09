#!/bin/bash

 if [ "$#" -ne 2 ];then
         echo "count of params"
         exit 1
 fi

if ! [ -f "$1" ];then
	echo "first param is not a file "
	exit 1
fi

if ! [ -f "$2" ];then
	echo "sec param "
	exit 1
fi

temp=$(mktemp)
sort -t',' -n -k1 "$1" > "$temp"

while IFS= read -r line
do
	cols=$(echo "$line" | cut -d',' -f2-)
	num=$(echo "$line" | cut -d',' -f1)
	if ! grep -Fxq "$line" "$2";then
		echo "$line" >> "$2"
	fi
done < "$temp"

rm -f "$temp"