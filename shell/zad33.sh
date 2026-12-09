#!/bin/bash

if [ "$#" -ne 2 ];then
	echo "params"
	exit 1
fi

if ! [ -f "$1" ];then
	echo "1st is not a file"
	exit 1
fi

if ! [ -d "$2" ]; then
	echo "2nd is not a dir"
	exit 1
fi

if [ "$(find "$2" -mindepth 1 -type f | wc -l)" -ne 0 ] ; then
	echo "the dir is not empty"
	exit 1
fi


while IFS= read -r line
do
	if ! echo "$line" | grep -Eq "^[A-Z][a-zA-Z-]+( )+[A-Z][a-zA-Z-]+( \(.+\))?:.*"; then
		echo "not a valid file"
		exit 1
	fi
done < "$1"

touch "$2/dict.txt"
count=1
while IFS= read -r line
do
	var=$(echo "$line" | cut -d':' -f1 | sed -E 's/(^[A-Za-z-]+ +[A-Za-z-]+)( *(\(.*\))*)/\1/')

	if ! grep -q "^$var;" "$2/dict.txt"; then
		touch "$2/$count.txt"
		echo "$var;$count" >> "$2/dict.txt"
		echo "$line" >> "$2/$count.txt"
	else
		curr_count=$(grep "^$var;" "$2/dict.txt" | cut -d';' -f2)
		echo "$line" >> "$2/$curr_count.txt"
	fi

	count=$(( count + 1 ))

done < "$1"