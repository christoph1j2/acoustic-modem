/* modem.c */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../headers/encoder.h"
#include "../headers/decoder.h"

/**
 * @brief Prints usage instructions to stderr.
 */
static void print_usage(void)
{
    fprintf(stderr, "\nUsage (modem.exe): \n");
    fprintf(stderr, "modem.exe [OPTIONS]\n");
    fprintf(stderr, "\nOptions:\n");

    fprintf(stderr, "  -e <input-file>   Sets the modem into transmitter mode. Contents of <input-file> will be encoded into a .wav file. (Mutually exclusive with -d)\n");
    fprintf(stderr, "  -d <input-file>   Sets the modem into receiver mode. Contents of <input-file> will be decoded from a .wav file. (Mutually exclusive with -e)\n");
    fprintf(stderr, "  -o <path>         Specifies the path for the output file.\n");
}

/**
 * @brief Program entry point, parses arguments from command line and subsequently calls either encoding or decoding.
 * 
 * @param[in] argc Argument count.
 * @param[in] argv Argument value ((-e | -d ) & -o)
 * @retval 0  Success
 * @retval 3  Invalid or incomplete arguments.
 * @return int Otherwise return exit code of encode_file() or decode_file()
 */
int main(int argc, char *argv[])
{
    int i;
    char *output_file_path = NULL, *encode_file_path = NULL, *decode_file_path = NULL;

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
            {
                i++;
                output_file_path = argv[i]; /* overwrite if -o already inputted */
            }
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
            {
                i++;
                decode_file_path = argv[i]; /* overwrite if -d already inputted */
            }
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
            {
                i++;
                encode_file_path = argv[i]; /* overwrite if -e already inputted*/
            }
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
    if (output_file_path == NULL) /* -o is required every time */
    {
        fprintf(stderr, "Error: -o is required. Please specify an output file.\n");
        print_usage();
        return 3;
    }
    if (encode_file_path != NULL && decode_file_path != NULL) /* -e and -d are mutually exclusive */
    {
        fprintf(stderr, "Error: -e and -d are mutually exclusive. Please specify only one.\n");
        print_usage();
        return 3;
    }
    if (encode_file_path == NULL && decode_file_path == NULL) /* -e or -d is required */
    {
        fprintf(stderr, "Error: Either -e or -d is required. Please specify one.\n");
        print_usage();
        return 3;
    }

    /* Now decode/encode */
    if (encode_file_path != NULL)
        return encode_file(encode_file_path, output_file_path); /* Encode file */
    else if (decode_file_path != NULL)
        return decode_file(decode_file_path, output_file_path); /* Decode file */

    return EXIT_FAILURE;
}
