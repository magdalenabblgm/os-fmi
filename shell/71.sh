#!/bin/bash

build()
{

	local bakefile="$1"
	local file="$2"

	if ! grep -q "^$file:" "$bakefile"; then
		if [ -f "$file" ];then
			return
		else
			echo "error"
			exit 1
		fi
	else
		line=$(grep -E "^$file:" "$bakefile")
		f2=$(echo "$line" | cut -d':' -f2)
		com=$(echo "$line" | cut -d':' -f3)

		for f in $f2; do
			if [ "$f" -nt "$file" ]; then
				build "$bakefile" "$f"
			fi
		done

		if [ ! -f "$file" ] || [ "$f2" -nt "$file" ]; then
			echo "$com"
			eval "$com"
		fi
	fi
}

if [ "$#" -ne 2 ] || ! [ -f "$1" ]; then
	echo "params"
	exit 1
fi

build "$1" "$2"