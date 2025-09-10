#!/bin/bash
UP_B=${1:-100}
for ((iter=2; iter<=UP_B; iter++)); do
	facts=$(factor "$iter")
	if [[ $facts =~ ^[0-9]+:\ [0-9]+$ ]]; then
		echo "$iter"
	fi
done
