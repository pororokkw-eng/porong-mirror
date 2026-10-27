#!/bin/sh

for md in docs/manual/orig/*.md; do
	filename=$(basename $md .md)
	pandoc $md -s -t man -o docs/manual/$filename
done
