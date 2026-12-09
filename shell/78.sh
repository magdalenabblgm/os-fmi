#!/bin/bash

if [ "$#" -lt 1 ]; then
	exit 1
fi

if [ -z "$REGISTRY_FILE" ] || [ -z "$REPORTS_DIR" ]; then
	exit 1
fi

if [ ! -f "$REGISTRY_FILE" ];then
 	touch "$REGISTRY_FILE"
fi
if [ ! -d "$REPORTS_DIR" ]; then
	mkdir -p "$REPORTS_DIR"
fi

files=$(mktemp)
for dirr in "$@"; do
	if [ ! -d "$dirr" ]; then
		continue
	fi
	dir=$(realpath "$dirr")
	find "$dir" -type f >> "$files"
done

new=$(mktemp)
unchanged=$(mktemp)
modified=$(mktemp)

while IFS= read -r filename; do
	hashsum=$(sha256sum "$filename" | cut -d' ' -f1)

	oldsum=""
	found=0

	while read -r stored_hash stored_file; do
		if [ "$stored_file" = "$filename" ]; then
			oldsum="$stored_hash"
			found=1
			break
		fi
	done < "$REGISTRY_FILE"

	if [ "$found" -eq 0 ]; then
		echo "$hashsum  $filename" >> "$REGISTRY_FILE"
		echo "$filename" >> "$new"

	elif [ "$oldsum" != "$hashsum" ]; then
		echo "$filename" >> "$modified"

		registry_tmp=$(mktemp)
		while read -r stored_hash stored_file; do
			if [ "$stored_file" = "$filename" ]; then
				echo "$hashsum  $filename"
			else
				echo "$stored_hash  $stored_file"
			fi
		done < "$REGISTRY_FILE" > "$registry_tmp"

		mv "$registry_tmp" "$REGISTRY_FILE"

	else
		echo "$filename" >> "$unchanged"
	fi
done < "$files"

r_date=$(date +"%Y-%m-%d-%H-%M-%S")
report="$REPORTS_DIR/$r_date.report"
touch "$report"

echo "new:" >> "$report"
while IFS= read -r filename; do
	printf '\t%s\n' "$filename" >> "$report"
done < "$new"

echo "unchanged:" >> "$report"
while IFS= read -r filename; do
	printf '\t%s\n' "$filename" >> "$report"
done < "$unchanged"

echo "modified:" >> "$report"
while IFS= read -r filename; do
	printf '\t%s\n' "$filename" >> "$report"
done < "$modified"

rm -f "$new" "$unchanged" "$modified" "$files"