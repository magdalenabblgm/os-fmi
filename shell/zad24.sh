
#!/bin/bash


if ! [ "$#" -eq 1 ]; then
	echo "invalid number of parameters"
	exit 1
fi
if ! id "$1" &>/dev/null; then
	echo "parameter is not user"
	exit 1
fi

#if [ "$EUID" -ne 0 ]; then
#	echo "current user is not the root"
#	exit 1
#fi
users=$(mktemp)
foo_count=0
ps -e -o user= | sort > "$users"
users_proc=$(mktemp)

while read -r user
do
	if [ "$user" == "$1" ]; then
		foo_count=$((foo_count + 1))
	fi
done < "$users"

while read -r user
do
	if [ "$user" != "$1" ] && ! grep -q "^$user " "$users_proc"; then
		echo "$user $(grep -c "^$user$" "$users")" >> "$users_proc"
	fi
done < "$users"

while IFS=' ' read -r user proc_count
do
	if [[ -z "$proc_count" ]]; then
		continue
	fi
	if [ "$proc_count" -gt "$foo_count" ]; then
		echo "$user"
	fi
done < "$users_proc"


# b)
#
time=$(mktemp)
ps -e -o time= | awk '{print $1}' >> "$time"

seconds=0
while IFS=: read -r h m s
do
	seconds=$((seconds + 10#$h*3600 + 10#$m*60 + 10#$s))

done < "$time"
user_count=$(wc -l < "$time")
if [ "$user_count" -eq 0 ];then
	user_count=1
fi
seconds=$((seconds / user_count))
echo "$seconds"

# v)

foo_proc=$(mktemp)
ps -e -o user=,pid=,time= | grep "^$1 " > "$foo_proc"
current_time=0
while read -r user pid time
do
	IFS=: read -r h m s <<< "$time"

	current_time=$((10#$h*3600 + 10#$m*60 + 10#$s))
	if [ "$current_time" -gt "$seconds" ]; then
		echo "kill -9 $pid"
	fi
done < "$foo_proc"
rm -f "$foo_proc" "$users_proc" "$time" "$users"
