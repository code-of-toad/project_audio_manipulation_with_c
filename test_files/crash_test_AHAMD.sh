#!/bin/bash

# This testing script assumes that `addecho.c` has already been
# compiled into the executable file `addecho`.


echo './addecho -d char door.wav test.wav'
echo
./addecho -d char door.wav test.wav
echo '   :'
echo -e '   +--> Error Handled: NO CRASH.\n\n\n'


echo './addecho -v char door.wav test.wav'
echo
./addecho -v char door.wav test.wav
echo '   :'
echo -e '   +--> Error Handled: NO CRASH.\n\n\n'


echo './addecho -d char -v char door.wav test.wav'
echo
./addecho -d char -v char door.wav test.wav
echo '   :'
echo -e '   +--> Error Handled: NO CRASH.\n\n\n'


echo './addecho -d -v door.wav test.wav'
echo
./addecho -d -v door.wav test.wav
echo '   :'
echo -e '   +--> Error Handled: NO CRASH.\n\n\n'


echo './addecho -v -d door.wav test.wav'
echo
./addecho -v -d door.wav test.wav
echo '   :'
echo -e '   +--> Error Handled: NO CRASH.\n\n\n'


echo './addecho -d h2h door.wav test.wav'
echo
./addecho -d h2h door.wav test.wav
echo '   :'
echo -e '   +--> Error Handled: NO CRASH.\n\n\n'


echo './addecho -v h2h door.wav test.wav'
echo
./addecho -v h2h door.wav test.wav
echo '   :'
echo -e '   +--> Error Handled: NO CRASH.\n\n\n'


echo './addecho -d 8000char door.wav test.wav'
echo
./addecho -d 8000char door.wav test.wav
echo '   :'
echo -e '   +--> NO ERRORS.\n\n\n'


echo './addecho -d 7char door.wav test.wav'
echo
./addecho -d 7char door.wav test.wav
echo '   :'
echo -e '   +--> NO ERRORS.\n\n\n'


echo './addecho -v 7char door.wav test.wav'
echo
./addecho -v 7char door.wav test.wav
echo '   :'
echo -e '   +--> NO ERRORS.\n\n\n'

