#include "fuzzer.h"
#include "sds.h"
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

sds fuzz_string_mutant = NULL;

int main(int argc, char *argv[])
{
    int opt, option_index;

    struct option long_options[] = {{"help", no_argument, NULL, 'h'},
                                    {"version", no_argument, NULL, 'V'},
                                    {"string", required_argument, NULL, 's'},
                                    {"file", required_argument, NULL, 'f'},
                                    {"seed", required_argument, NULL, 0},
                                    {"number", required_argument, NULL, 'n'},
                                    {"strip", no_argument, NULL, 0},
                                    {NULL, 0, NULL, 0}};

    sds fuzz_string = sdsempty();
    fuzz_string_mutant = sdsempty();
    int seed = -1;
    int number = 1;
    int i = 0;
    int j = 0;
    int k = 0;
    int strip = 0;
    int *char_index = NULL;
    int max_len = -1;
    char *buf = NULL;
    char *extract_int_tmp = NULL;
    long size;
    FILE *fptr = NULL;

    while ((opt = getopt_long(argc, argv, "hVs:n:f:", long_options,
                              &option_index)) != -1)
    {
        switch (opt)
        {
        case 'h':
            help();
            return 0;
        case 'V':
            version();
            return 0;
        case 's':
            fuzz_string = sdscpy(fuzz_string, optarg);
            fuzz_string = sdscat(fuzz_string, "\n");
            size = sdslen(fuzz_string);
            break;
        case 'n':
            number = atoi(optarg);
            break;
        case 'f':
            fptr = fopen(optarg, "rb");
            if (fptr == NULL)
            {
                perror("fopen");
                return -1;
            }
            fseek(fptr, 0, SEEK_END);
            size = ftell(fptr);
            fseek(fptr, 0, SEEK_SET);
            if (size < 0)
            {
                perror("ftell");
                fclose(fptr);
                return 1;
            }
            buf = malloc(size);
            fread(buf, 1, size, fptr);
            fuzz_string = sdscpylen(fuzz_string, buf, size);
            free(buf);
            fclose(fptr);
            break;
        case 0:
            if (strcmp(long_options[option_index].name, "help") == 0)
            {
                help();
                return 0;
            }
            else if (strcmp(long_options[option_index].name, "version") == 0)
            {
                version();
                return 0;
            }
            else if (strcmp(long_options[option_index].name, "string") == 0)
            {
                fuzz_string = sdscpy(fuzz_string, optarg);
                fuzz_string = sdscat(fuzz_string, "\n");
                size = sdslen(fuzz_string);
            }
            else if (strcmp(long_options[option_index].name, "seed") == 0)
            {
                seed = atoi(optarg);
            }
            else if (strcmp(long_options[option_index].name, "number") == 0)
            {
                number = atoi(optarg);
            }
            else if (strcmp(long_options[option_index].name, "strip") == 0)
            {
                strip = 1;
            }
            // long_options[option_index].name -> Long argument name
        }
    }

    if (!sdslen(fuzz_string))
    {
        fuzz_string = sdsMakeRoomFor(fuzz_string, 4096);
        sdsIncrLen(fuzz_string, read(0, fuzz_string, 4096));
        size = sdslen(fuzz_string);
    }

    if (strip)
    {
        sdstrim(fuzz_string, " \n\t");
        size--;
    }
    if (seed == -1)
    {
        seed = time(NULL);
        srandom(seed);
    }
    else
        srandom(seed);

    char_index = malloc((int)sizeof(int) * sdslen(fuzz_string));
    max_len = sdslen(fuzz_string);
    for (j = 0; j < number; j++)
    {
        fuzz_string_mutant = sdscpylen(fuzz_string_mutant, fuzz_string, size);
        i = random() % MUTATION_COUNT;
        memset(char_index, 0, max_len);
        if (i == MUTATION_BITFLIP)
        {
            char_index[0] = random() % sdslen(fuzz_string_mutant);
            fuzz_string_mutant[char_index[0]] =
                mut_bitflip(fuzz_string_mutant[char_index[0]], random() % 8);
        }
        else if (i == MUTATION_BITFLIP_MULTI)
        {
            i = random() % sdslen(fuzz_string_mutant);
            for (k = 0; k < i; k++)
            {
                char_index[k] = random() % sdslen(fuzz_string_mutant);
            }
            mut_bitflip_multi(&char_index, random() % 8, i);
        }
        else if (i == MUTATION_BINARIZE)
        {
            char_index[0] = random() % sdslen(fuzz_string_mutant);
            fuzz_string_mutant[char_index[0]] = mut_binarize(char_index[0]);
        }
        else if (i == MUTATION_BINARIZE_MULTI)
        {
            i = random() % sdslen(fuzz_string_mutant);
            for (k = 0; k < i; k++)
            {
                char_index[k] = random() % sdslen(fuzz_string_mutant);
            }
            mut_binarize_multi(&char_index, i);
        }
        else if (i == MUTATION_BYTEOVERWRITE)
        {
            fuzz_string_mutant[random() % sdslen(fuzz_string_mutant)] =
                mut_byteoverwrite();
        }
        else if (i == MUTATION_BYTEOVERWRITE_MULTI)
        {
            i = random() % sdslen(fuzz_string_mutant);
            for (k = 0; k < i; k++)
            {
                char_index[k] = random() % sdslen(fuzz_string_mutant);
            }
            mut_byteoverwrite_multi(&char_index, i);
        }
        else if (i == MUTATION_REMOVEBYTE)
        {
            mut_removebyte(random() % sdslen(fuzz_string_mutant));
        }
        else if (i == MUTATION_REMOVEBYTE_MULTI)
        {
            i = random() % sdslen(fuzz_string_mutant);
            for (k = 0; k < i; k++)
            {
                char_index[k] = random() % (sdslen(fuzz_string_mutant) - k);
            }
            mut_removebyte_multi(&char_index, i);
        }
        else if (i == MUTATION_DUPLICATEBYTE)
        {
            mut_duplicatebyte(random() % sdslen(fuzz_string_mutant));
        }
        else if (i == MUTATION_DUPLICATEBYTE_MULTI)
        {
            i = random() % sdslen(fuzz_string_mutant);
            for (k = 0; k < i; k++)
            {
                char_index[k] = random() % sdslen(fuzz_string_mutant);
            }
            mut_duplicatebyte_multi(&char_index, i);
        }
        else if (i == MUTATION_SWAPBYTE)
        {
            char_index[0] = random() % sdslen(fuzz_string_mutant);
            char_index[1] = random() % sdslen(fuzz_string_mutant);
            mut_swapbyte(&char_index);
        }
        else if (i == MUTATION_SWAPBYTE_MULTI)
        {
            i = random() % sdslen(fuzz_string_mutant);
            for (k = 0; k < i; k += 2)
            {
                char_index[k] = random() % sdslen(fuzz_string_mutant);
                char_index[k + 1] = random() % sdslen(fuzz_string_mutant);
            }
            mut_swapbyte_multi(&char_index, i);
        }
        else if (i == MUTATION_INCREMENT)
        {
            char_index[0] = random() % sdslen(fuzz_string_mutant);
            fuzz_string_mutant[char_index[0]] =
                mut_increment(fuzz_string_mutant[char_index[0]]);
        }
        else if (i == MUTATION_INCREMENT_MULTI)
        {
            i = random() % sdslen(fuzz_string_mutant);
            for (k = 0; k < i; k++)
            {
                char_index[k] = random() % sdslen(fuzz_string_mutant);
            }
            mut_increment_multi(&char_index, i);
        }
        else if (i == MUTATION_DECREMENT)
        {
            char_index[0] = random() % sdslen(fuzz_string_mutant);
            fuzz_string_mutant[char_index[0]] =
                mut_decrement(fuzz_string_mutant[char_index[0]]);
        }
        else if (i == MUTATION_DECREMENT_MULTI)
        {
            i = random() % sdslen(fuzz_string_mutant);
            for (k = 0; k < i; k++)
            {
                char_index[k] = random() % sdslen(fuzz_string_mutant);
            }
            mut_decrement_multi(&char_index, i);
        }
        else if (i == MUTATION_BOUNDARY)
        {
            extract_int_tmp = extract_int(fuzz_string_mutant);
            char_index[0] = strstr(fuzz_string_mutant, extract_int_tmp) -
                            fuzz_string_mutant;
            char_index[1] = strlen(extract_int_tmp);
            mut_boundary(char_index);
            free(extract_int_tmp);
        }
        else if (i == MUTATION_SIGN)
        {
            extract_int_tmp = extract_int(fuzz_string_mutant);
            char_index[0] = strstr(fuzz_string_mutant, extract_int_tmp) -
                            fuzz_string_mutant;
            char_index[1] = strlen(extract_int_tmp);
            mut_sign(char_index);
            free(extract_int_tmp);
        }
        else if (i == MUTATION_REPEAT)
        {
            mut_repeat_multi(char_index, 1);
        }
        else if (i == MUTATION_REPEAT_MULTI)
        {
            mut_repeat_multi(char_index, random() % 5);
        }
        else if (i == MUTATION_CASE)
        {
            mut_case_multi(char_index, 1);
        }
        else if (i == MUTATION_CASE_MULTI)
        {
            mut_case_multi(char_index, random() % 5);
        }
        else if (i == MUTATION_CORRUPTION)
        {
            char_index[0] = random() % sdslen(fuzz_string_mutant);
            char_index[1] = random() % 5;
            mut_corruption(char_index);
        }
        else if (i == MUTATION_REORDER_SECTION)
        {
            mut_reorder_section(char_index, section_seperator(char_index));
        }
        else if (i == MUTATION_REMOVE_SECTION)
        {
            mut_remove_section(char_index, section_seperator(char_index));
        }
        else if (i == MUTATION_DUPLICATE_SECTION)
        {
            mut_duplicate_section(char_index, section_seperator(char_index));
        }
        else if (i == MUTATION_THOUSANDIZE_BYTE)
        {
            char_index[0] = random() % sdslen(fuzz_string_mutant);
            mut_thousandize_byte(char_index);
        }
        else if (i == MUTATION_THOUSANDIZE_SUBSTRING)
        {
            char_index[0] = random() % sdslen(fuzz_string_mutant);
            char_index[1] =
                random() % (sdslen(fuzz_string_mutant) - char_index[0]) +
                char_index[0];
            mut_thousandize_substring(char_index);
        }
        else if (i == MUTATION_INSERT_BYTE)
        {
            char_index[0] = random() % sdslen(fuzz_string_mutant);
            mut_insert_byte(char_index);
        }
        else if (i == MUTATION_INSERT_BYTE_MULTI)
        {
            mut_insert_byte_multi(char_index,
                                  random() % (int)sdslen(fuzz_string_mutant));
        }
        else if (i == MUTATION_CHANGE_DELIMITER)
        {
            mut_change_delimiter(char_index, section_seperator(char_index));
        }
        else if (i == MUTATION_CHANGE_SINGLE_DELIMITER)
        {
            mut_change_single_delimiter(char_index,
                                        section_seperator(char_index));
        }
        write(1, fuzz_string_mutant, sdslen(fuzz_string_mutant));
        if ((int)sdslen(fuzz_string_mutant) > size)
        {
            char_index = realloc(
                char_index, (int)sizeof(int) * (int)sdslen(fuzz_string_mutant));
            max_len = (int)sizeof(int) * (int)sdslen(fuzz_string_mutant);
        }
    }

    sdsfree(fuzz_string);
    sdsfree(fuzz_string_mutant);
    free(char_index);
    return 0;
}
