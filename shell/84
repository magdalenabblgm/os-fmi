#!/bin/bash

if [ "$#" -ne 1 ];then
	echo "params"
	exit 1
fi

visited=$(mktemp)
result=$(mktemp)

f()
{
	currfile=$(realpath "$1") || return 1

	if grep -Fxq "$currfile" "$visited";then
		echo "cycle"
		return 1
	fi
	echo "$currfile" >> "$visited"

	dir=$(dirname "$currfile")
	while IFS= read -r line; do
		if echo "$line"|grep -q "^!include";then
			filename="${line#!include: }"
			f "$dir/$filename" || return 1
		else
			echo "$line" >> "$result"
		fi
	done < "$currfile"

	# Премахваме файла от visited след приключване на обработката му
	sed -i "\|^$currfile\$|d" "$visited"
}


if ! f "$1"; then
	rm "$visited"
	rm "$result"
	exit 1
fi

cat "$result"
rm "$visited"
rm "$result"