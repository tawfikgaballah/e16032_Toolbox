#!/bin/bash

echo -e "================================================"
echo -e "==  Running Beta-decaying Nuclei Database...  =="
echo -e "================================================"

if [ ! $# == 2 ]; then
	echo "Need Z and N values for this nucleus!"
else
	echo -e "Looking for database of z$1n$2..."

	FILE="z$1n$2.dat"
    if [ -f $FILE ]; then
    echo "File $FILE exists."
    else
    echo "File $FILE not found! Now generating a new file..."
    touch "z$1n$2.dat"

	# input detailed info.
	echo -e "halflife: "
	read halflife
	echo $halflife > $FILE
	#
	echo -e "== Use values in percentage; Enter -1 to quit =="
	COUNTER=0
	while [ $COUNTER -lt 10 ]; do
		echo -e "b $COUNTER neutron branching ratio = "
		read branch

		if (( $(echo "$branch > 0" | bc -l) )); then
			if (( $(echo "$branch > 100" | bc -l) )); then
				echo 1 >> $FILE
				echo -e "The branching ratio should be less than 100%...normalized to 100%"
			else
				echo $branch >> $FILE
			fi
			let COUNTER=COUNTER+1
		else
			echo -e "$COUNTER branches recorded, rest $((10-$COUNTER)) branching ratios will be set to 0"
			break
		fi
	done

	# auto fill branching ratio = 0 for the rest branches
	while [ $COUNTER -lt 10 ]; do
		echo 0 >> $FILE
		let COUNTER=COUNTER+1
	done

	fi

fi

#root -b MakeNucleiDataBase.C
