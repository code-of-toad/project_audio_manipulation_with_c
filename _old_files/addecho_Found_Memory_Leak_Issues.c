#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define HEADER_SIZE 44

// NOTE: Currently missing error checks!

// Current Bugs with Section: User Input Handler (Updated Feb. 5, 2:58AM)
// NOTE: The test cases below assume that `input.wav` and `output.wav` exist.
// -------------------------------------
//     - Program crashes when user executes the following:
//           `$./a.out -d char input.wav output.wav`         //fixed
//           `$./a.out -v char input.wav output.wav`         //fixed
//           `$./a.out -d char -v char input.wav output.wav` //fixed
//           `$./a.out -d -v input.wav output.wav`           //fixed
//           `$./a.out -v -d input.wav output.wav`           //fixed
//       NEW `$./a.out -d h2h input.wav output.wav`
//       NEW `$./a.out -v h2h input.wav output.wav`
//
//     - Program does NOT crash, as long as option specified starts w/ a number:
//           `$./a.out -d 8000char input.wav output.wav` WORKS AS INTENDED.
//           `$./a.out -v 7char input.wav output.wav` WORKS AS INTENDED.
//           `$./a.out -v 7char input.wav output.wav` WORKS AS INTENDED.


int main(int argc, char *argv[]) {
    // ------------------- Declare Variables -------------------
    FILE *orig, *new_wav;
    short *echo;
    int i, x, option, i_echo, orig_length, delay, volume_scale, error_check, count;
    short sample_orig, sample_echo;

    // ------------------ User Input Handler -------------------
    delay = -1;
    volume_scale = -1;
    // This while loop allows user to input [-d delay] and [-v volume_scale] in either order.
    // If any other flags (like -f, -g, -a, etc.) are passed by user, print usage and return.
    while ((option = getopt(argc, argv, "d:v:")) != -1) {
        switch (option) {
            case 'd':
                // This for loop checks if the argument contains digits.
                count = 0;
                for (int i = 0; optarg[i] != '\0'; i++) {
                    if ('0' <= optarg[i] && optarg[i] <= '9') count = 1;
                }    
                if (count == 1) delay = strtol(optarg, NULL, 10);
                //else delay = -1;
                break;
            case 'v':
                // This for loop checks if the argument contains digits.
                count = 0;
                for (int i = 0; optarg[i] != '\0'; i++) {
                    if ('0' <= optarg[i] && optarg[i] <= '9') count = 1;
                }
                if (count == 1) volume_scale = strtol(optarg, NULL, 10);
                //else volume_scale = -1;
                break;
            case '?':
                fprintf(stderr, "Usage: addecho [-d delay] [-v volume_scale] source.wav dest.wav\n");
                return 1;
        }
    }
    // If the number of arguments, AFTER options, is not two, print usage and return.
    if (argc - optind != 2) {
        fprintf(stderr, "Usage: addecho [-d delay] [-v volume_scale] source.wav dest.wav\n");
        return 1;
    }

    if (delay == -1) {  // no delay option 
        printf("--DEBUG: default delay=8000 applied.\n");
        delay = 8000;
    }
    if (volume_scale == -1) {  // no volume_scale option
        printf("--DEBUG: default volume_scale=4 applied.\n");
        volume_scale = 4;
    }

    orig = fopen(argv[optind], "rb");         // input file
    if (orig == NULL) {
        fprintf(stderr, "Error: Could not open file to read \n");
        return 1;
    }
    new_wav = fopen(argv[optind + 1], "wb");  // output file
    if (new_wav == NULL) {
        fprintf(stderr, "Error: Could not open file to write \n");
        return 1;
    }

    // -------------------- Changing Header --------------------
    short header[22];  // 22 short integers = 44 bytes (for header)
    unsigned int *header_ptr;  // for pointer arithmetics in unsigned int

    if (fread(header, HEADER_SIZE, 1, orig) != 1) {
        fprintf(stderr, "Error: Header could not be read successfully \n");
        return 1;
    }
    // `header` now contains 44 bytes of header info.

    // locate byte position 4
    header_ptr = (unsigned int *)(header + 2);
    *header_ptr += (delay * 2);  // write 4 bytes of new info

    // locate byte position 40
    header_ptr = (unsigned int *)(header + 20);
    *header_ptr += (delay * 2);  // write 4 bytes of new info

    // Write new header to output file `new_wav`
    if (fwrite(header, HEADER_SIZE, 1, new_wav) != 1) {
        fprintf(stderr, "Error: Header could not be written successfully \n");
        return 1;
    }


    // ---------------------- Adding Echo ----------------------
    echo = malloc(sizeof(short) * delay);
    if (echo == NULL) {
        fprintf(stderr, "Fatal: failed to allocate %ld bytes.\n", sizeof(short) * delay);
        return 1;
    }
    i_echo = 0;
    orig_length = 0;
    while (fread(&sample_orig, sizeof(short), 1, orig) == 1) {
        orig_length++;
        if (orig_length <= delay) {
            if (fwrite(&sample_orig, sizeof(short), 1, new_wav) != 1) {
                fprintf(stderr, "Error: Data could not be written successfully \n");
                return 1;
                }
            echo[i_echo] = sample_orig / volume_scale;
        } else {
            if (i_echo == delay) i_echo = 0;
            sample_echo = sample_orig + echo[i_echo];
            if (fwrite(&sample_echo, sizeof(short), 1, new_wav) != 1) {
                fprintf(stderr, "Error: Data could not be written successfully \n");
                return 1;
            }
            echo[i_echo] = sample_orig / volume_scale;
        }
        i_echo++;
    }
    // ---------------------- Edge Cases -----------------------
    x = delay - orig_length;
    if (x > 0) {  // Case 1: Original sound is SHORTER than delay.
        short zero = 0;
        for (i = 0; i < x; i++) {  // insert 2-byte zeros until delay
            if (fwrite(&zero, sizeof(short), 1, new_wav) != 1) {
                fprintf(stderr, "Error: Data could not be written successfully \n");
                return 1;
            }
        }
        for (i = 0; i < orig_length; i++) {  // write the rest of `echo`
            sample_echo = echo[i];
            if (fwrite(&sample_echo, sizeof(short), 1, new_wav) != 1) {
                fprintf(stderr, "Error: Data could not be written successfully \n");
                return 1;
            }
        }
    } else {  // Case 2: Original sound is LONGER than delay.
        for (i = 0; i < delay; i++) {
            if (i_echo == delay) i_echo = 0;
            sample_echo = echo[i_echo];
            if (fwrite(&sample_echo, sizeof(short), 1, new_wav) != 1) {
                fprintf(stderr, "Error: Data could not be written successfully \n");
                return 1;
            }
            i_echo++;
        }
    }
    // -------- DEBUG -------- 
    // These are for confirming successful edge cases.
    printf("--DEBUG: orig_length = %d\n", orig_length);
    printf("--DEBUG: x = %d\n", x);
    // -------- DEBUG -------- 

    // ------------------ Clean Up & Return ------------------
    error_check = fclose(orig);
    if (error_check != 0) {
        fprintf(stderr, "Could not close input file \n");
    }
    error_check = fclose(new_wav);
    if (error_check != 0) {
        fprintf(stderr, "Error, file could not close input file \n");
    }
    free(echo);

    return 0;
}
