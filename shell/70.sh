#!/bin/bash

if [ "$#" -ne 1 ];then
	echo "param"
	exit 1
fi

n="$1"
chars=$(mktemp)
echo -e "A\nBb\nB\nC\nDb\nD\nEb\nE\nF\nGb\nG\nAb" > "$chars"

akordi=$(mktemp)
while IFS= read -r line
do
	echo "$line" | grep -oE "\[[^]]+\]" | sed -E "s/(\[)([^]]+)(\])/\2/g" >> "$akordi"
done

akordi2=$(mktemp)
while IFS= read -r akord
do
	c1=$(echo "${akord:0:1}")
	c2=$(echo "${akord:1:1}")
	cn=""
	b=$(echo "b")
	if [ "$c2" == "$b" ];then
		cn="${akord:2}"
		echo "$c1$c2 $cn" >> "$akordi2"
	else
		cn="${akord:1}"
		echo "$c1 $cn" >> "$akordi2"
	fi

done < "$akordi"

new_akordi=$(mktemp)
while read -r akord ostatyk
do
	old_pos=0
	while read -r char
	do
		if [ "$akord" == "$char" ];then
			break
		fi
		old_pos=$(( old_pos + 1 ))
	done < "$chars"

	new_pos=$(( (old_pos + n) % 12 ))
	prev=""
	pos=0
	while read -r char
	do
		if [ "$new_pos" -eq "$pos" ];then
			prev="$char"
			break
		fi
		pos=$(( pos + 1 ))
	done < "$chars"

	echo "$prev$ostatyk" >> "$new_akordi"
done < "$akordi2"

# zamqnata
result=$(mktemp)
while IFS= read -r line
do
	old=$(echo "$line" | grep -Eo "\[[^]]+\]")
	while read -r new
	do
		echo "$line" | sed "s|$old|[$new]|g" >> "$result"
	done < "$new_akordi"
done

cat "$result"

rm -f "$result" "$new_akordi" "$akordi" "$akordi2" "$chars"