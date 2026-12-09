#!/bin/bash

if [ "$#" -lt 1 ] || [ -z "$SVC_DIR" ] || [ ! -d "$SVC_DIR" ]; then
	exit 1
fi

if { [ "$1" = "start" ] || [ "$1" = "stop" ]; } && [ "$#" -ne 2 ]; then
	exit 1
fi

file_svc=$(mktemp)
trap 'rm -f "$file_svc"' EXIT

while IFS= read -r filename; do
	name=$(grep "^name: " "$filename" | cut -d' ' -f2-)
	echo "$filename $name" >> "$file_svc"
done < <(find "$SVC_DIR" -type f)

if [ "$1" = "start" ]; then
	filename=$(awk -v svc="$2" '$2 == svc {print $1; exit}' "$file_svc")
	if [ -z "$filename" ]; then
		exit 1
	fi

	comm=$(grep "^comm: " "$filename" | cut -d' ' -f2-)
	pidfile=$(grep "^pidfile: " "$filename" | cut -d' ' -f2-)
	outfile=$(grep "^outfile: " "$filename" | cut -d' ' -f2-)

	if [ -f "$pidfile" ];then
		pid=$(cat "$pidfile")
		if kill -0 "$pid" 2>/dev/null; then
			exit 0
		fi
	fi

	sh -c "$comm" > "$outfile" 2>&1 &
	pid="$!"
	echo "$pid" > "$pidfile"

elif [ "$1" = "stop" ]; then
	filename=$(awk -v svc="$2" '$2 == svc {print $1; exit}' "$file_svc")
	if [ -z "$filename" ]; then
		exit 1
	fi

	pidfile=$(grep "^pidfile: " "$filename" | cut -d' ' -f2-)
	if [ ! -f "$pidfile" ]; then
		exit 1
	fi

	pid=$(cat "$pidfile")
	if kill -0 "$pid" 2>/dev/null; then
		kill -15 "$pid"
	fi

elif [ "$1" = "running" ]; then
	big_pidfile=$(mktemp)
	while read -r file svc; do
		pidfile=$(grep "^pidfile: " "$file" | cut -d' ' -f2-)
		if [ -f "$pidfile" ]; then
			currpid=$(cat "$pidfile")
			if kill -0 "$currpid" 2>/dev/null; then
				echo "$svc" >> "$big_pidfile"
			fi
		fi
	done < "$file_svc"

	sort "$big_pidfile"
	rm "$big_pidfile"

elif [ "$1" = "cleanup" ];then

	while read -r file svc; do
		pidfile=$(grep "^pidfile: " "$file" | cut -d' ' -f2-)
		if [ -f "$pidfile" ]; then
			currpid=$(cat "$pidfile")
			if ! kill -0 "$currpid" 2>/dev/null; then
				rm "$pidfile"
			fi
		fi
	done < "$file_svc"

else
	exit 1
fi