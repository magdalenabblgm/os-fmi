
#!/bin/bash

dirs=$(mktemp)
cut -d: -f1,6 "/etc/passwd" | tr ':' ' ' > "$dirs"
times=$(mktemp)
while IFS= read -r line
do
	read -r user dir <<< "$line"
	if ! [ -d "$dir" ]; then
		echo "dir does not exist"
		continue
	fi
	find "$dir" -type f -exec stat -c "%Y $user %n" {} + 2>/dev/null | sort -nr | head -n 1 >> "$times"

done < "$dirs"

if [ ! -s "$times" ]; then
	echo "no files found"
	rm -f "$times" "$dirs"
	exit 1
fi

sort -nr "$times" | head -n 1 > tmp && mv tmp "$times"
recent_file=$(cut -d' ' -f3- "$times")
recent_user=$(cut -d' ' -f2 "$times")
echo "the most recently modified file is $recent_file and user is $recent_user "
rm -f "$times" "$dirs"
exit 0
