#!/bin/bash

if [ "$#" -ne 1 ] || [ ! -d "$1" ]; then
	exit 1
fi

realdir=$(realpath "$1")
if [ ! -d "$realdir/.data" ]; then
	mkdir "$realdir/.data"
fi

while IFS= read -r -d '' filename; do

	hashsum=$(sha256sum "$filename" | cut -d' ' -f1)
	if [ -f "$realdir/.data/$hashsum" ];then
		rm "$filename"
		ln -s "$realdir/.data/$hashsum" "$filename"
		continue
	fi

	cp "$filename" "$realdir/.data/$hashsum"

	rm "$filename"
	ln -s "$realdir/.data/$hashsum" "$filename"

done < <(find "$realdir" -type f ! -path "$realdir/.data/*" -print0)