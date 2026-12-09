#!/bin/bash

if [ "$#" -lt 2 ];then
	echo "params"
	exit 1
fi

if ! [ -f "$1" ];then
	echo "file"
	exit 1
fi

file="$1"
shift # vs sled $1 ostava v $@

params=$(mktemp)

for arg in "$@"
do
	if ! [[ "$arg" =~ ^-R[^=]+=.+$ ]];then
		echo "invalid param"
		rm -f "$params"
		exit 1
	fi

	fake=$(pwgen -1 20)
	r1=$(echo "$arg" | sed -E 's/^-R([^=]+)=([^=]+)$/\1/')
	r2=$(echo "$arg" | sed -E 's/^-R([^=]+)=([^=]+)$/\2/')
	echo "$r1 $r2 $fake" >> "$params"

done

new_file=$(mktemp)
# r1->fake
while IFS= read -r line
do
	while read -r r1 r2 fake
	do
		new_line=$(echo "$line" | sed -E "s/\\<$r1\\>/$fake/g")
		line="$new_line"
	done < "$params"
	echo "$line" >> "$new_file"
done < "$file"

result=$(mktemp)
# fake->r2
while IFS= read -r line
do
	while read -r r1 r2 fake
	do
		line=$(echo "$line" | sed "s|$fake|$r2|g")
	done < "$params"
	echo "$line" >> "$result"
done < "$new_file"

mv "$result" "$file"

rm -f "$result" "$new_file" "$params"