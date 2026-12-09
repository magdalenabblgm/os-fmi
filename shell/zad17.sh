#!/bin/bash

dir="$1"
if [ "$#" -ne 1 ]; then
	echo "invalid number of parameters"
	exit 1
fi

if [[ -d "${dir}" ]]
then
	links=$(find "${dir}" -xtype l)
	if [[ -z "${links}" ]]
	then
		echo "no broken links in ${dir}"
	else
		echo "${links}"
	fi
else
	echo "directory does not exist: ${dir}"
	exit 1
fi
