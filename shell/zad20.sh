#!/bin/bash

num1="$1"
num2="$2"

if [ "$#" -ne 2 ]; then
	echo "invalid number of parameters"
	exit 1
fi

if ! [[ "$1" =~ ^-?[0-9]+$ && "$2" =~ ^-?[0-9]+$ ]]; then
	echo "parameters are not numbers"
	exit 1
fi

current_dir="$(pwd)"
for file in "$current_dir"/*
do
	if [ -d "$file" ]; then
		echo "The dir has dirs"
		exit 1
	fi
done

if ! [ -d "$current_dir/a" ]; then
	mkdir "$current_dir/a"
fi
if ! [ -d "$current_dir/b" ]; then
	mkdir "$current_dir/b"
fi
if ! [ -d "$current_dir/c" ]; then
	mkdir "$current_dir/c"
fi

for file in "$current_dir"/*
do
	if ! [ -f "$file" ]; then
		continue
	fi
	count_lines="$(wc -l < "$file")"
	if [ "$count_lines" -lt "$num1" ]; then
		mv "$file" "$current_dir/a"
	
	elif [[ "$count_lines" -ge "$num1" && "$count_lines" -le "$num2" ]] || [[ "$count_lines" -le "$num1" && "$count_lines" -ge "$num2" ]]; then
                mv "$file" "$current_dir/b"
        
	else
	
                mv "$file" "$current_dir/c"
        fi	
done
