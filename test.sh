#!/bin/bash
make
for file in example-code/*.chetona; do
    echo "Running $file"
    ./chetona "$file" < /dev/null
done
