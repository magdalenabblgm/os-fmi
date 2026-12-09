
#!/bin/bash

if [ "$#" -gt 2 ] || [ "$#" -eq 0 ]; then
	echo "wrong number of parameters"
	exit 1
fi
if ! [ -d "$1" ]; then
	echo "first param should be a dir"
	exit 1
fi
if [ "$#" -eq 2 ]; then
	if ! [[ "$2" =~ ^[0-9]+$ ]]; then
		echo "second parameter is not a number"
		exit 1
	fi
	count_links=$(mktemp)
	find "$1" -type f -exec ls -l {} + | awk '{print $2, $9}' > "$count_links"
	while read -r count name
	do
		if [ "$count" -ge "$2" ]; then
			basename "$name"
		fi
	done < "$count_links"
	rm -f "$count_links"
else
	find "$1" -xtype l
fi
