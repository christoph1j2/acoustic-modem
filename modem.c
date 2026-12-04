/* modem.c */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Function to print the usage message */
void print_usage()
{
    fprintf(stderr, "\nUsage (modem.exe): \n");
    fprintf(stderr, "modem.exe [OPTIONS]\n");
    fprintf(stderr, "\nOptions:\n");
    
    fprintf(stderr, "  -e <input-file>   Sets the modem into transmitter mode. Contents of <input-file> will be encoded into a .wav file. (Mutually exclusive with -d)\n");
    fprintf(stderr, "  -d <input-file>   Sets the modem into receiver mode. Contents of <input-file> will be decoded from a .wav file. (Mutually exclusive with -e)\n");
    fprintf(stderr, "  -o <path>         Specifies the path for the output file.\n");
}

int main(int argc, char *argv[])
{
    int i;
    char *output_file = NULL, *encode_file = NULL, *decode_file = NULL;

    /* Sanity check */
    if (argc < 5)
    {
        fprintf(stderr, "Error: Incorrect number of parameters entered!\n");
        print_usage();
        return 3;
    }

    /* Check the parameters */
    for (i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-o") == 0)
        {
            if (i + 1 < argc)
                output_file = argv[i++]; /* overwrite if -o already inputted */
            else
            {
                fprintf(stderr, "Error: -o requires a file parameter.\n");
                print_usage();
                return 3;
            }
        }
        else if (strcmp(argv[i], "-d") == 0)
        {
            if (i + 1 < argc)
                decode_file = argv[i++]; /* overwrite if -d already inputted */
            else
            {
                fprintf(stderr, "Error: -d requires a file parameter.\n");
                print_usage();
                return 3;
            }
        }
        else if (strcmp(argv[i], "-e") == 0)
        {
            if (i + 1 < argc)
                encode_file = argv[i++]; /* overwrite if -e already inputted*/
            else
            {
                fprintf(stderr, "Error: -e requires a file parameter.\n");
                print_usage();
                return 3;
            }
        }
        else
        {
            fprintf(stderr, "Error: Unknown parameter '%s'\n", argv[i]);
            print_usage();
            return 3;
        }
    }

    /* Validate required combinations */
    if (output_file == NULL)
    {
        
    }

    return EXIT_SUCCESS;
}