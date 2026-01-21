#include <stdio.h>

int main(int argc, char **argv){
    if(argc != 3){
        fprintf(stderr, "Error, Incorrect amount of input files \n");
        return 1;
    }

    int HEADER_SIZE = 44;
    short header[44];
    short bits[2];
    char *input_file_name, *output_file_name;
    FILE *input_audio_file, *output_audio_file;
    input_file_name = argv[1];
    output_file_name = argv[2];
    input_audio_file = fopen(input_file_name, "rb"); // open file to read
    if(input_audio_file == NULL){
        fprintf(stderr, "Error, could not open file to read \n");
        return 1;
    }

    output_audio_file = fopen(output_file_name, "wb");  // open file to write
    if(output_audio_file == NULL){
        fprintf(stderr, "Error, could not open file to write \n");
        return 1;
    }

    int error;
    fread(header, HEADER_SIZE, 1, input_audio_file); // read header
    error = fwrite(header, HEADER_SIZE, 1, output_audio_file); // write header
    if (error != 1){
        fprintf(stderr, "Error, could not write header \n");
        return 1;
    }
    

    while(fread(&bits[0], sizeof(short), 1, input_audio_file) == 1 && fread(&bits[1], sizeof(short), 1, input_audio_file) == 1){ // read 2 bits one by one
        short voiceless = (bits[0] - bits[1]) / 2; // do calculation
        error = fwrite(&voiceless, sizeof(short), 1, output_audio_file); //input bits twice
        error += fwrite(&voiceless, sizeof(short), 1, output_audio_file);
        if (error != 2){
            fprintf(stderr, "Error, could not write file \n");
            return 1;
        }
    }    


    error = fclose(input_audio_file); // close both files
    if (error != 0){
        fprintf(stderr, "Error, file could not close input file \n");
    }
    error = fclose(output_audio_file);
    if (error != 0){
        fprintf(stderr, "Error, could not close output file \n");
    }

    return 0;

}