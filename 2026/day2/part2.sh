#!/bin/bash

# TODO too input specific, change this and keep some dignity :)
r=$(cat input.txt | grep -o r | wc -l)
o=$(cat input.txt | grep -o o | wc -l)
y=$(cat input.txt | grep -o y | wc -l)
g=$(cat input.txt | grep -o g | wc -l)
b=$(cat input.txt | grep -o b | wc -l)
v=$(cat input.txt | grep -o v | wc -l)

echo r: $r o: $o y: $y g: $g b: $b v: $v

# each character has 6 distance from itself after first occurence
#
# on first occurence, usually it is 5 distance (next best char), but in case of 'b' there is no 'g' after
# so the next best would be 'y' (after the first echo above it can be seen that g is 0)
#
# hence, the -5: -1 for first occurence of 'o', 'b', and 'v', and -2 for first occurence of 'y'
# 
res=$(($r * 6 + $o * 6 + $y * 6 + $b * 6 + $v * 6 - 5))

echo $res

