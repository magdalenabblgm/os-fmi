#!/bin/bash
if ! [ -f "$1" ]; then
	echo "parameter is not a file"
	exit 1
fi
if [ "$#" -ne 1 ]; then
	echo "invalid number of parameters"
	exit 1
fi
count=0
tempf=$(mktemp)
while read -r line
do
	echo "$count. $line">>"$tempf"
	count=$((count + 1))	
done < "$1"
cut -d' ' -f1,5- "$tempf"|sort -t' ' -k2

rm "$tempf"

