#!/bin/bash

echo -e "================================================"
echo -e "==  Running Beta-decaying Nuclei Database...  =="
echo -e "==  Inputting Errors...                       =="
echo -e "================================================"

if [ ! $# == 2 ]; then
	echo "Need Z and N values for this nucleus!"
else
	echo -e "Looking for database of z$1n$2..."

	FILE="z$1n$2.err"
    if [ -f $FILE ]; then
    echo "File $FILE exists."
    else
    echo "File $FILE not found! Now generating a new file..."
    touch "z$1n$2.err"

	# input detailed info.
	echo -e "error of halflife: "
	read halflife
	echo $halflife > $FILE
	#
	echo -e "== Use values in PERCENTAGE; Enter -1 to quit =="
	COUNTER=0
	while [ $COUNTER -lt 10 ]; do
		echo -e "ERROR of b-$COUNTER-neutron branching ratio = "
		read branch

		if (( $(echo "$branch > -1" | bc -l) )); then
			if (( $(echo "$branch > 100" | bc -l) )); then
				echo -e "The ERROR of branching ratio should be less than 100%...reduced to 0%"
				echo 0 >> $FILE
			else
				echo $branch >> $FILE
			fi
			let COUNTER=COUNTER+1
		else
			echo -e "$COUNTER branches recorded, rest $((10-$COUNTER)) branching ratios ERRORs will be set to 0"
			break
		fi
	done

	# auto fill error of branching ratio = 0 for the rest branches
	while [ $COUNTER -lt 10 ]; do
		echo 0 >> $FILE
		let COUNTER=COUNTER+1
	done

	fi

fi

#root -b MakeNucleiDataBase.C
