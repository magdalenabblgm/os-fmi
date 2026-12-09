#!/bin/bash

#if [ "$EUID" -ne 0 ];then
#	echo "root"
#	exit 1
#fi

#no home dir, not owner, no write
nohome=$(mktemp)
cut /etc/passwd -d: -f1,6 > "$nohome"
users=$(mktemp)

while IFS=: read -r user dir
do

	if ! [ -d "$dir" ] || [ "$(stat -c %U "$dir" 2>/dev/null)" != "$user" ] || ! [ -w "$dir" ];then
		echo "$user" >> "$users"
	fi

done < "$nohome"

ps_file=$(mktemp)
user_rss=$(mktemp)
ps -e -o user=,rss= > "$ps_file"

while read -r user
do
	sum=0
	while read -r user_ps rss
	do
		if [ "$user" == "$user_ps" ];then
			sum=$(( rss + sum ))
		fi
	done < "$ps_file"
	echo "$user $sum" >> "$user_rss"
done < "$users"

#root rss sum
root_sum=0
while read -r user rss
do
	if [ "$user" == "root" ];then
		root_sum=$(( root_sum + rss ))
	fi
done < "$ps_file"

while IFS=" " read -r user rss
do
	if [ "$rss" -gt "$root_sum" ];then
		# kill user's processes
		# pkill -u "$user"
		echo "$user's processes will be killed"
	fi
done < "$user_rss"

rm -f "$nohome" "$users" "$ps_file" "$user_rss"