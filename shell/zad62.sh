#!/bin/bash

if [ "$#" -ne 1 ];then
	echo "params"
	exit 1
fi
if ! [ -d "$1" ];then
	echo "dir"
	exit 1
fi

files=$(mktemp)
words=$(mktemp)

find "$1" -type f > "$files"
f_count=$(find "$1" -type f | wc -l)
avg=$(( f_count / 2 ))

while IFS= read -r file
do
	echo "$(grep -Eo "[A-Za-z]+" "$file" | sort | uniq)" >> "$words"

done < "$files"

u_words=$(mktemp)
sort "$words" | uniq > "$u_words"

count_w=$(mktemp)
while IFS= read -r word
do

	count=$(grep -Fx "$word" "$words" | wc -l)
	if [ "$count" -ge 3 ] && [ "$count" -ge "$avg" ]; then
		echo "$count $word" >> "$count_w"
	fi

done < "$u_words"

echo "Stop-word: $(sort -nr "$count_w" | head -n 10)"

rm -f "$files" "$words" "$u_words" "$count_w"