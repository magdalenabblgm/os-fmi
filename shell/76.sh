#!/bin/bash

if [ "$#" -ne 2 ]; then
	exit 1
fi

if [ ! -f "$1" ] || [ ! -f "$2" ]; then
	exit 1
fi

dir2=$(basename "$2" | sed -e "s/\..*$//g")

while IFS= read -r line; do
	dir1=$(echo "$line"|grep -o -E "'[^']+'$")
	dir1="${dir1#\'}"
	dir1="${dir1%\'}"
	dir="$dir1/$dir2"
	lng=$(echo "$line"|grep -o -E "^[^ ]+")
	types=$(echo "$line"|sed -E "s/^[^ ]+ //; s/ '[^']+'$//")
	flag_l=""
	flag_v=""

	if ! echo "$types"|grep -qF "listener"; then
		flag_l="-no-listener"
	fi
	if echo "$types"|grep -qF "visitor";then
		flag_v="-visitor"
	fi

	antlr4 -Dlanguage="$lng" $flag_l $flag_v -o "$dir" "$2"
done < "$1"