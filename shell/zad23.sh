#!/bin/bash

if [ "$#" -ne 3 ]; then
	echo "invalid number of parameters"
	exit 1
fi

if ! [ -f "$1" ]; then
	echo "its not a file"
	exit 1
fi 

params1=$(grep "^$2=" "$1" | cut -d'=' -f2-)
params2=$(grep "^$3=" "$1" | cut -d'=' -f2-)

new_val=$(comm -13 <(echo "$params1" | tr ' ' '\n' | grep -v '^$' | sort) <(echo "$params2" | tr ' ' '\n' | grep -v '^$' | sort) | tr '\n' ' ' | sed 's/ $//')

sed -i '' "s/^$3=.*/$3=$new_val/" "$1"
cat "$1"
