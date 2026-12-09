#!/bin/bash

if [ "$#" -ne 1 ] || ! [ -d "$1" ];then
	echo "params"
	exit 1
fi

# hash-file -> sort
# uniq hash
# group = read uniq_hash -> grep"u_h" hash_file ->cut >> group
# ln group[0] "group[..]"


# counter of groups
#(stat -c "%s" group[0])*(ls -li group[0])

files=$(mktemp)
find "$1" -type f > "$files"
hash_file=$(mktemp)

while IFS= read -r file
do
	hash=$(sha256sum "$file" | cut -d' ' -f1)
	echo "$hash $file" >> "$hash_file"
done < "$files"

uniq_h=$(mktemp)
sort "$hash_file" | cut -d' ' -f1 | uniq > "$uniq_h"

group=$(mktemp)
counter=0
free=0
gr_size=0

while IFS= read -r hash
do
	grep "^$hash " "$hash_file" | cut -d' ' -f2- > "$group"
	if [ "$(cat "$group" | wc -l)" -eq 1 ];then
		continue
	fi

	original=$(head -n 1 "$group")
	gr_size=0
	curr_free=$(stat -c "%s" "$original")

	while IFS= read -r group_i
	do
		if [ "$group_i" == "$original" ];then
			continue
		fi
		rm "$group_i"
		ln "$original" "$group_i"
		gr_size=$(( gr_size + 1 ))
	done < "$group"

	free=$(( free + curr_free * gr_size ))
	counter=$(( counter + 1 ))
done < "$uniq_h"

echo "Number of groups: $counter."
echo "Free bytes: $free"

rm -f "$files" "$hash_file" "$uniq_h" "$group"