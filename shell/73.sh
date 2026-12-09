#!/bin/bash

path=""
if [ "$#" -ne 1 ];then
	echo "params! :"
	while read -r path_
	do
		path="$path_"
	done
else
	path="$1"
fi


while read -r line
do
	f1=$(echo "$line"| cut -d' ' -f1)
	f2=$(echo "$line"| cut -d' ' -f2)
	if [ -f "$f1" ] && [ "$f2" == "nonexistant" ];then
		rm "$f1"
	elif [ "$f2" == "dir" ];then
		if ! [ -d "$f1" ];then
			mkdir -p "$f1"
		fi

		f3=$(echo "$line"|cut -d' ' -f3)
		if echo "$f3"|grep -E "[^:]+:.+";then
			chown "$f3" "$f1"
			f4=$(echo "$line"| cut -d' ' -f4)
			chmod "$f4" "$f1"
		else
			chmod "$f3" "$f1"
		fi

	elif [ "$f2" == "file" ];then
		if ! [ -f "$f1" ];then
			dir=$(echo "$f1"|sed -E "s|/([^/])+$||g")
			if [ -n "$dir" ] && ! [ -d "$dir" ];then
				mkdir -p "$dir"
			fi
			touch "$f1"
		fi

		f3=$(echo "$line"|cut -d' ' -f3)
		if echo "$f3"|grep -E "[^:]+:.+";then
			chown "$f3" "$f1"
			f4=$(echo "$line"| cut -d' ' -f4)
			chmod "$f4" "$f1"
		else
			chmod "$f3" "$f1"
		fi
	elif [ "$f2" == "symlink" ];then
		if ! [ -L "$f1" ];then
			dir=$(echo "$f1"|sed -E "s|/([^/])+$||g")
			if [ -n "$dir" ] && ! [ -d "$dir" ];then
				mkdir -p "$dir"
			fi
			f3=$(echo "$line"| cut -d' ' -f3)
			ln -s "$f3" "$f1"
		fi
	fi

done < "$path"