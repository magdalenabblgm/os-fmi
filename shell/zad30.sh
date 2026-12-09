#!/bin/bash

if [ "$#" -ne 2 ]; then
	echo "params"
	exit 1
fi
if ! [ -d "$1" ]; then
	echo "1"
	exit 1
fi

basename "$(find "$1" -maxdepth 1 -type f | grep -E "vmlinuz-[0-9]+\.[0-9]+\.[0-9]+-$2$" | sort -t'-' -k2 -n | head -n 1)"