#!/bin/bash

if [ "$#" -ne 2 ] || ! [ -d "$1" ];then
	echo "params"
	exit 1
fi


while IFS= read -r name
do

	zaglavie=$(basename "$name" .jpg | sed -E 's/\(    .*\)//' | sed -E 's/( )+/ /')
	album=""
	if [ "$(echo "$name" | grep -E ".*\(.*\).*" | wc -l)" -eq 0 ]; then
		album="misk"
	else
		album=$(basename "$name" | sed -E 's/(.*    *)(\(.*\)).*$/\2/')
	fi
	#date
	date=$(stat -c %y "$name" | cut -d' ' -f1)
	#links
	mkdir -p "$1/by-date/$date/by-album/$album/by-title"
	ln -s "$name" "$1/by-date/$date/by-album/$album/by-title/$zaglavie.jpg"

done < <(find "$1" -type f -iname "*.jpg")