#!/bin/bash

if [ "$#" -ne 1 ];then
	echo "params"
	exit 1
fi

cmd=""
workdir=""
args=""
env=""

while IFS= read -r line; do
	line=$(echo "$line"| sed 's/#.*//g')
	if [ -z "$line" ]; then
		continue
	fi
	if echo "$line"|grep -q "^CMD " ; then
		cmd="${line#CMD }"
	fi
	if echo "$line"|grep -q "^ARGS " ; then
		args="${line#ARGS [}"
		args="${args%]}"
		args=$(echo "$args"| sed "s/, /\n/g")
	fi
	if echo "$line"|grep -q "^ENV " ; then
		env="${line#ENV \{}"
		env="${env%\}}"
		env=$(echo "$env"|sed "s/, /\n/g; s/: /=/g")
	fi
	if echo "$line"|grep -q "^WORKDIR " ; then
		workdir="${line#WORKDIR }"
	fi

done < "$1"

cd "$workdir" || exit 1

while IFS= read -r variable; do
	export "$variable"
done <<< "$env"

eval "$cmd $args"