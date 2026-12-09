
#!/bin/bash

if [ "$#" -ne 1 ] && [ "$#" -ne 2 ];then
	echo "wrong number of parameters"
	exit 1
fi

if ! [ -d "$1" ];then
	echo "not a dir"
	exit 1
fi

links=$(mktemp)
if [ "$#" -eq 1 ]; then
	result=$(mktemp)
else
	result="$2"
fi

> "$result"
find "$1" -type l > "$links"

while IFS= read -r link
do
	dest=$(readlink -f "$link")
	name_dest=$(basename "$dest")
	link_name=$(basename "$link")
	echo "$link_name -> $name_dest" >> "$result"
done < "$links"

count=$(find "$1" -xtype l | wc -l)
echo "Broken symlinks: $count" >> "$result"

cat "$result"
if [ "$#" -eq 1 ];then
	rm -f "$result"
fi

rm -f "$links"
