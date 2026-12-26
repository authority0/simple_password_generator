#!/bin/bash

shopt -s nullglob

for c_file in *.c; do
	gcc $c_file -o ${c_file%??}
done
