#!/bin/bash


alphabet="ABCDEFGHIJKLMNOPQRSTUVWXYZ"
k=$(( $2 % 26 ))

changed=$(echo "$alphabet" | cut -c "$((k + 1))"-)
left_len=$(( k ))
leftpart=$(echo "$alphabet" | cut -c 1-"$left_len")
alph2="$changed$leftpart"

temp=$(mktemp)
paste -d ' ' <(echo "$alphabet" | fold -w1) <(echo "$alph2" | fold -w1) > "$temp"

words=$(mktemp)

while IFS= read -r word; do
	word=$(echo "$word" | sed "s/[^A-Z]//g")
	letters=$(mktemp)
	echo "$word" | fold -w1 > "$letters"
	newword=""
	while IFS= read -r letter; do
		newword="$newword$(grep "^$letter " "$temp" | cut -d' ' -f2)"
	done < "$letters"

	echo "$newword" >> "$words"
	rm "$letters"
done < <(cat "$1" | tr ' ' '\n')

words2=$(mktemp)
sort -u "$words" > "$words2"

transformed_dict=$(mktemp)
cat "/usr/share/dict/words" | tr 'a-z' 'A-Z' > "$transformed_dict"

count=0
while IFS= read -r word; do
	if grep -qFx "$word" "$transformed_dict"; then
		count=$(( count + 1 ))
	fi
done < "$words2"

echo "$count"

rm "$words" "$words2" "$temp" "$transformed_dict"