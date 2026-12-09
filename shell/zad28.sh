
#!/bin/bash

#if [ "$EUID" -ne 0 ];then
#	echo "you are not the root"
#	exit 1
#fi

users=$(mktemp)
user_rss=$(mktemp)
echo "$(cut -d':' -f1 /etc/passwd | sort | uniq | awk '{print $0, 0, 0}')" > "$users"
ps -e -o user=,rss= > "$user_rss"

while read -r user rss
do
	prev_rss_sum=$(grep "^$user " "$users" | cut -d' ' -f2)
	current_sum=$((prev_rss_sum + rss))
	sed -i -E "s/^$user [0-9]+ [0-9]+$/$user $current_sum 0/" "$users"
	
	current_f3=$(grep "^$user " "$users" | cut -d' ' -f3)
	if [ "$current_f3" -ne 0 ];then
		continue
	fi
	count_user_pcs=$(grep -c "^$user " "$user_rss")
	sed -i -E "s/^$user $current_sum 0$/$user $current_sum $count_user_pcs/" "$users"
done < "$user_rss"

while read -r user rss count
do
	echo "the user:$user has $count processes and $rss sum of rss"
done < "$users"

rm -f "$users" "$user_rss"
