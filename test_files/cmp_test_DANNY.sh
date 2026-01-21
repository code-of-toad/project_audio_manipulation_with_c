#!/bin/bash

# This testing script assumes that `addecho.c` has already been
# compiled into the executable file `addecho`.


./addecho -d 12000 -v 2 door.wav test.wav
error=`cmp -l test.wav door_12000_2.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_12000_2.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_12000_2.wav'"
fi
rm test.wav


./addecho -v 2 -d 12000 door.wav test.wav
error=`cmp -l test.wav door_12000_2.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_12000_2.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_12000_2.wav'"
fi
rm test.wav


./addecho -v 4 -d 12000 door.wav test.wav
error=`cmp -l test.wav door_12000_4.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_12000_4.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_12000_4.wav'"
fi
rm test.wav


./addecho -d 12000 -v 4 door.wav test.wav
error=`cmp -l test.wav door_12000_4.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_12000_4.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_12000_4.wav'"
fi
rm test.wav


./addecho -d 12000 door.wav test.wav
error=`cmp -l test.wav door_12000_4.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_12000_4.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_12000_4.wav'"
fi
rm test.wav


./addecho -d 20000 -v 4 door.wav test.wav
error=`cmp -l test.wav door_20000_4.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_20000_4.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_20000_4.wav'"
fi
rm test.wav


./addecho -v 4 -d 20000 door.wav test.wav
error=`cmp -l test.wav door_20000_4.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_20000_4.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_20000_4.wav'"
fi
rm test.wav


./addecho -d 20000 door.wav test.wav
error=`cmp -l test.wav door_20000_4.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_20000_4.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_20000_4.wav'"
fi
rm test.wav


./addecho -d 60000 -v 1 door.wav test.wav
error=`cmp -l test.wav door_60000_1.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_60000_1.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_60000_1.wav'"
fi
rm test.wav


./addecho -v 1 -d 60000 door.wav test.wav
error=`cmp -l test.wav door_60000_1.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'door_60000_1.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'door_60000_1.wav'"
fi
rm test.wav


./addecho -v 2 -d 3 short.wav test.wav
error=`cmp -l test.wav short_3_2.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'short_3_2.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'short_3_2.wav'"
fi
rm test.wav


./addecho -d 3 -v 2 short.wav test.wav
error=`cmp -l test.wav short_3_2.wav | wc -l`
if (( error == 0 )); then
    echo "EXPECTED: 'test.wav' matches 'short_3_2.wav'"
else
    echo "^ UNEXPECTED: 'test.wav' does NOT match 'short_3_2.wav'"
fi
rm test.wav


#./addecho -d 2 -v 2 short.wav test.wav
#error=`cmp -l test.wav short_3_2.wav | wc -l`
#if (( error == 0 )); then
#    echo "EXPECTED: 'test.wav' matches 'short_3_2.wav'"
#else
#    echo "^ UNEXPECTED: 'test.wav' does NOT match 'short_3_2.wav'"
#fi
#rm test.wav
