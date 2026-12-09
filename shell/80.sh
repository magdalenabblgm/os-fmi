#!/bin/bash

if [ "$#" -ne 1 ]; then
	echo "params"
	exit 1
fi
if [ ! -d "$1" ]; then
	echo "dir"
	exit 1
fi

group=$(stat -c "%G" "$1")
if ! groups | grep -qw "$group"; then
	echo "YOU ARE NOT AN OWNER or in the group"
	exit 1
fi


if [ "$EUID" -eq 0 ]; then
	while IFS= read -r filename; do
		if [ -d "$filename" ]; then
			chmod g+rwx,o-rwx "$filename" 
		elif [ -f "$filename" ]; then
			chmod g+rw,o-rwx "$filename"
		fi
	done < <(find "$1")
else
	umask 007
fi