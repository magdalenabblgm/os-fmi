
#!/bin/bash
if [ "$#" -ne 3 ]; then
	echo "wrong number of parameters"
	exit 1
fi
if ! [ -d "$1" ] || ! [ -d "$2" ]; then
	echo "1 or 2 parameter is not a dir"
	exit 1
fi
if find "$2" -mindepth 1 -type f | grep -q .; then
	echo "2-nd dir contains files"
	exit 1
fi

#if [ "$EUID" -ne 0 ]; then
#	echo "you are not root, bye"
#	exit 1
#fi

files=$(mktemp)
find "$1" -type f | grep ".*/$3$" > "$files"
while IFS= read -r file
do
	# Remove the SRC directory from the file path /SRC/1/2/file
	src="$1"
	dest_no_src="${file#$src/}"
	dest_no_filename=$(dirname "$dest_no_src")
	# Create directories that do not exist:
	mkdir -p "$2/$dest_no_filename"
	mv "$file" "$2/$dest_no_filename/"
done < "$files"

rm -f "$files"
