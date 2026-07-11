/*
Pars SARICA
2025-10-31
*/

#include "fuzzer.h"
#include "sds.h"
#include <fcntl.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

sds fuzz_string_mutant = NULL;
size_t *char_index = NULL;
size_t max_len = 1;

size_t *argcount(size_t argument_count)
{
    if (argument_count > max_len)
    {
        char_index = realloc(char_index, sizeof(size_t) * argument_count);
        max_len = argument_count;
        memset(char_index, 0, max_len * sizeof(size_t));
    }

    return char_index;
}

int compare_ints(const void *a, const void *b)
{
    int ia = *(const int *)a;
    int ib = *(const int *)b;
    return (ia > ib) - (ia < ib);
}

int main(int argc, char *argv[])
{
    int opt, option_index;

    struct option long_options[] = {
        {"help", no_argument, NULL, 'h'},
        {"version", no_argument, NULL, 'V'},
        {"help-mutations", no_argument, NULL, 0},
        {"disable-recursive-mutations", no_argument, NULL, 0},
        {"allow-big-mutations", no_argument, NULL, 0},
        {"string", required_argument, NULL, 's'},
        {"file", required_argument, NULL, 'f'},
        {"seed", required_argument, NULL, 0},
        {"number", required_argument, NULL, 'n'},
        {"mutations", required_argument, NULL, 'm'},
        {"output", required_argument, NULL, 'o'},
        {"delay", required_argument, NULL, 'd'},
        {"type", required_argument, NULL, 't'},
        {"last", no_argument, NULL, 'l'},
        {"seperator", required_argument, NULL, 0},
        {"help-types", no_argument, NULL, 0},
        {"strip", no_argument, NULL, 0},
        {NULL, 0, NULL, 0}};

    sds fuzz_string = sdsempty();
    fuzz_string_mutant = sdsempty();
    sds mutations_str = sdsempty();
    sds output = sdsempty();
    sds seperator = sdsempty();
    sds *tokens;
    int seed = -1;
    int number = 1;
    int i = 0;
    int j = 0;
    int k = 0;
    int skip_mutation = 0;
    int recursive_mutation_count = 0;
    int recursive_mutation_available = 1;
    int recursive_mutation_counter = 0;
    int allow_big_mutations = 0;
    int delay = 0;
    int mutation_available = 0;
    int strip = 0;
    int *mutations = NULL;
    int type = 0;
    char *buf = NULL;
    sds extract_int_tmp;
    long size = 0;
    int fd = 0;
    int stdout_fd = fileno(stdout);
    FILE *fptr = NULL;
    int is_showing_last = 0;

    while ((opt = getopt_long(argc, argv, "hVls:n:f:m:o:d:t:", long_options,
                              &option_index)) != -1)
    {
        switch (opt)
        {
        case 'h':
            help();
            goto exit;
        case 'V':
            version();
            goto exit;
        case 's':
            fuzz_string = sdscpy(fuzz_string, optarg);
            fuzz_string = sdscatlen(fuzz_string, "\n", 1);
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
                goto exit;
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
        case 'm':
            mutations_str = sdscpy(mutations_str, optarg);
            tokens =
                sdssplitlen(mutations_str, sdslen(mutations_str), ",", 1, &i);
            mutations = malloc(sizeof(int) * i);
            for (j = 0; j < i; j++)
            {
                mutations[j] = atoi(tokens[j]) - 1;
            }
            mutation_available = i;
            sdsfreesplitres(tokens, mutation_available);
            break;
        case 'o':
            output = sdscpy(output, optarg);
            break;
        case 'd':
            delay = atoi(optarg) * 1000;
            break;
        case 't':
            type = atoi(optarg);
            break;
        case 'l':
            is_showing_last = 1;
            break;
        case 0:
            if (strcmp(long_options[option_index].name, "help") == 0)
            {
                help();
                goto exit;
            }
            else if (strcmp(long_options[option_index].name, "version") == 0)
            {
                version();
                goto exit;
            }
            else if (strcmp(long_options[option_index].name,
                            "help-mutations") == 0)
            {
                help_mutations();
                goto exit;
            }
            else if (strcmp(long_options[option_index].name, "help-types") == 0)
            {
                help_types();
                goto exit;
            }
            else if (strcmp(long_options[option_index].name, "string") == 0)
            {
                fuzz_string = sdscpy(fuzz_string, optarg);
                fuzz_string = sdscatlen(fuzz_string, "\n", 1);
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
            else if (strcmp(long_options[option_index].name, "mutations") == 0)
            {
                mutations_str = sdscpy(mutations_str, optarg);
                tokens = sdssplitlen(mutations_str, sdslen(mutations_str), ",",
                                     1, &i);
                mutations = malloc(sizeof(int) * i);
                for (j = 0; j < i; j++)
                {
                    mutations[j] = atoi(tokens[j]) - 1;
                }
                mutation_available = i;
                sdsfreesplitres(tokens, mutation_available);
            }
            else if (strcmp(long_options[option_index].name, "output") == 0)
            {
                output = sdscpy(output, optarg);
            }
            else if (strcmp(long_options[option_index].name, "delay") == 0)
            {
                delay = atoi(optarg) * 1000;
            }
            else if (strcmp(long_options[option_index].name,
                            "disable-recursive-mutations") == 0)
            {
                recursive_mutation_available = 0;
            }
            else if (strcmp(long_options[option_index].name,
                            "allow-big-mutations") == 0)
            {
                allow_big_mutations = 1;
            }
            else if (strcmp(long_options[option_index].name, "last") == 0)
            {
                is_showing_last = 1;
            }
            else if (strcmp(long_options[option_index].name, "seperator") == 0)
            {
                seperator = sdscpy(seperator, optarg);
            }
            break;
            // long_options[option_index].name -> Long argument name
        case '?':
            goto exit;
        default:
            help();
            goto exit;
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
    }

    srandom(seed);

    if (mutations == NULL)
    {
        mutations = malloc(sizeof(int) * MUTATION_COUNT);
        mutation_available = MUTATION_COUNT - (2 * (!allow_big_mutations));
        for (i = 0; i < MUTATION_COUNT; i++)
        {
            if (allow_big_mutations)
                mutations[i] = i;
            else if (!(i == MUTATION_THOUSANDIZE_BYTE ||
                       i == MUTATION_THOUSANDIZE_SUBSTRING))
                mutations[i] = i;
        }
    }

    // char_index = malloc(sizeof(int) * (size_t)sdslen(fuzz_string));
    char_index = malloc(sizeof(size_t));
    if (type == TYPE_AUTO)
    {
        type = auto_detect_type(output);
    }
    if (strcmp(output, "") != 0 && type == TYPE_FILE)
    {
        fd = open(output, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    }
    if (type == TYPE_TCP)
    {
        sock_set(output);
    }

    for (j = 0; j < number; j++)
    {
        fuzz_string_mutant = sdscpylen(fuzz_string_mutant, fuzz_string, size);
        recursive_mutation_count = random() % 10;
        if (recursive_mutation_count == 0 && recursive_mutation_available)
        {
            recursive_mutation_count = random() % 9 + 2;
        }
        else
        {
            recursive_mutation_count = 1;
        }
        for (recursive_mutation_counter = 0;
             recursive_mutation_counter < recursive_mutation_count;
             recursive_mutation_counter++)
        {
            skip_mutation = 0;
            i = mutations[random() % mutation_available];
            if (i == MUTATION_BITFLIP)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                fuzz_string_mutant[char_index[0]] = mut_bitflip(
                    fuzz_string_mutant[char_index[0]], random() % 8);
            }
            else if (i == MUTATION_BITFLIP_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }
                mut_bitflip_multi(&char_index, random() % 8, i);
            }
            else if (i == MUTATION_BINARIZE)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                fuzz_string_mutant[char_index[0]] =
                    mut_binarize(fuzz_string_mutant[char_index[0]]);
            }
            else if (i == MUTATION_BINARIZE_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }
                mut_binarize_multi(&char_index, i);
            }
            else if (i == MUTATION_BYTEOVERWRITE)
            {
                argcount(0);
                fuzz_string_mutant[random() % sdslen(fuzz_string_mutant)] =
                    mut_byteoverwrite();
            }
            else if (i == MUTATION_BYTEOVERWRITE_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }
                mut_byteoverwrite_multi(&char_index, i);
            }
            else if (i == MUTATION_REMOVEBYTE)
            {
                argcount(1);
                mut_removebyte(random() % sdslen(fuzz_string_mutant));
            }
            else if (i == MUTATION_REMOVEBYTE_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }

                qsort(char_index, i, sizeof(int), compare_ints);
                mut_removebyte_multi(char_index, i);
            }
            else if (i == MUTATION_DUPLICATEBYTE)
            {
                argcount(1);
                mut_duplicatebyte(random() % sdslen(fuzz_string_mutant));
            }
            else if (i == MUTATION_DUPLICATEBYTE_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }

                qsort(char_index, i, sizeof(int), compare_ints);
                mut_duplicatebyte_multi(char_index, i);
            }
            else if (i == MUTATION_SWAPBYTE)
            {
                argcount(2);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                char_index[1] = random() % sdslen(fuzz_string_mutant);
                mut_swapbyte(&char_index);
            }
            else if (i == MUTATION_SWAPBYTE_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i * 2);
                for (k = 0; k < i; k += 2)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                    char_index[k + 1] = random() % sdslen(fuzz_string_mutant);
                }
                mut_swapbyte_multi(&char_index, i);
            }
            else if (i == MUTATION_INCREMENT)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                fuzz_string_mutant[char_index[0]] =
                    mut_increment(fuzz_string_mutant[char_index[0]]);
            }
            else if (i == MUTATION_INCREMENT_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }
                mut_increment_multi(&char_index, i);
            }
            else if (i == MUTATION_DECREMENT)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                fuzz_string_mutant[char_index[0]] =
                    mut_decrement(fuzz_string_mutant[char_index[0]]);
            }
            else if (i == MUTATION_DECREMENT_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }
                mut_decrement_multi(&char_index, i);
            }
            else if (i == MUTATION_BOUNDARY)
            {
                argcount(2);
                extract_int_tmp = extract_int(fuzz_string_mutant);
                if (strcmp(extract_int_tmp, ""))
                {
                    char_index[0] =
                        strstr(fuzz_string_mutant, extract_int_tmp) -
                        fuzz_string_mutant;
                    char_index[1] = sdslen(extract_int_tmp);
                    mut_boundary(char_index);
                }
                sdsfree(extract_int_tmp);
            }
            else if (i == MUTATION_SIGN)
            {
                argcount(2);
                extract_int_tmp = extract_int(fuzz_string_mutant);
                if (strcmp(extract_int_tmp, ""))
                {
                    char_index[0] =
                        strstr(fuzz_string_mutant, extract_int_tmp) -
                        fuzz_string_mutant;
                    char_index[1] = char_index[0] + sdslen(extract_int_tmp) - 1;
                    mut_sign(char_index);
                }
                sdsfree(extract_int_tmp);
            }
            else if (i == MUTATION_REPEAT)
            {
                argcount(3);
                mut_repeat_multi(char_index, 1);
            }
            else if (i == MUTATION_REPEAT_MULTI)
            {
                argcount(3);
                mut_repeat_multi(char_index, random() % 5);
            }
            else if (i == MUTATION_CASE)
            {
                argcount(2);
                mut_case_multi(char_index, 1);
            }
            else if (i == MUTATION_CASE_MULTI)
            {
                argcount(2);
                mut_case_multi(char_index, random() % 5);
            }
            else if (i == MUTATION_CORRUPTION)
            {
                argcount(2);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                char_index[1] = random() % 5;
                mut_corruption(char_index);
            }
            else if (i == MUTATION_REORDER_SECTION)
            {
                i = (int)section_seperator(char_index);
                if (i == -1)
                {
                    recursive_mutation_count++;
                    fuzz_string_mutant =
                        sdscpylen(fuzz_string_mutant, fuzz_string, size);
                    skip_mutation = 1;
                }
                else
                {
                    mut_reorder_section(char_index, (char)i);
                }
            }
            else if (i == MUTATION_REMOVE_SECTION)
            {
                i = (int)section_seperator(char_index);
                if (i == -1 || char_index[0] == 0)
                {
                    recursive_mutation_count++;
                    fuzz_string_mutant =
                        sdscpylen(fuzz_string_mutant, fuzz_string, size);
                    skip_mutation = 1;
                }
                else
                {
                    mut_remove_section(char_index, (char)i);
                }
            }
            else if (i == MUTATION_DUPLICATE_SECTION)
            {
                i = (int)section_seperator(char_index);
                if (i == -1)
                {
                    recursive_mutation_count++;
                    fuzz_string_mutant =
                        sdscpylen(fuzz_string_mutant, fuzz_string, size);
                    skip_mutation = 1;
                }
                else
                {
                    mut_duplicate_section(char_index, (char)i);
                }
            }
            else if (i == MUTATION_THOUSANDIZE_BYTE)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                mut_thousandize_byte(char_index);
            }
            else if (i == MUTATION_THOUSANDIZE_SUBSTRING)
            {
                argcount(2);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                char_index[1] =
                    random() % (sdslen(fuzz_string_mutant) - char_index[0]) +
                    char_index[0];
                mut_thousandize_substring(char_index);
            }
            else if (i == MUTATION_INSERT_BYTE)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                mut_insert_byte(char_index);
            }
            else if (i == MUTATION_INSERT_BYTE_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }

                qsort(char_index, i, sizeof(int), compare_ints);
                mut_insert_byte_multi(char_index, i);
            }
            else if (i == MUTATION_CHANGE_DELIMITER)
            {
                i = (int)section_seperator(char_index);
                if (i == -1)
                {
                    recursive_mutation_count++;
                    fuzz_string_mutant =
                        sdscpylen(fuzz_string_mutant, fuzz_string, size);
                    skip_mutation = 1;
                }
                else
                {
                    mut_change_delimiter(char_index, (char)i);
                }
            }
            else if (i == MUTATION_CHANGE_SINGLE_DELIMITER)
            {
                i = (int)section_seperator(char_index);
                if (i == -1)
                {
                    recursive_mutation_count++;
                    fuzz_string_mutant =
                        sdscpylen(fuzz_string_mutant, fuzz_string, size);
                    skip_mutation = 1;
                }
                else
                {
                    mut_change_single_delimiter(char_index, (char)i);
                }
            }
            else if (i == MUTATION_XOR)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                mut_xor(char_index, mut_byteoverwrite());
            }
            else if (i == MUTATION_XOR_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }
                mut_xor_multi(char_index, i);
            }
            else if (i == MUTATION_AND)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                mut_and(char_index, mut_byteoverwrite());
            }
            else if (i == MUTATION_AND_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }
                mut_and_multi(char_index, i);
            }
            else if (i == MUTATION_NOT)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                mut_not(char_index);
            }
            else if (i == MUTATION_NOT_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }
                mut_not_multi(char_index, i);
            }
            else if (i == MUTATION_OR)
            {
                argcount(1);
                char_index[0] = random() % sdslen(fuzz_string_mutant);
                mut_or(char_index, mut_byteoverwrite());
            }
            else if (i == MUTATION_OR_MULTI)
            {
                i = random() % sdslen(fuzz_string_mutant);
                argcount(i);
                for (k = 0; k < i; k++)
                {
                    char_index[k] = random() % sdslen(fuzz_string_mutant);
                }
                mut_or_multi(char_index, i);
            }
            // if ((int)sdslen(fuzz_string_mutant) > size)
            // {
            //     char_index =
            //         realloc(char_index,
            //                 (int)sizeof(int) *
            //                 (int)sdslen(fuzz_string_mutant));
            //     max_len = (int)sizeof(int) * (int)sdslen(fuzz_string_mutant);
            // }
        }
        if (!skip_mutation)
        {
            if (is_showing_last && (j != number - 1))
            {
                continue;
            }

            if (type == TYPE_STDOUT)
            {
                write(stdout_fd, fuzz_string_mutant,
                      sdslen(fuzz_string_mutant));
                write(stdout_fd, seperator, sdslen(seperator));
            }
            else if (type == TYPE_FILE)
            {
                write(fd, fuzz_string_mutant, sdslen(fuzz_string_mutant));
                write(fd, seperator, sdslen(seperator));
            }
            else if (type == TYPE_TCP)
            {
                send_tcp(fuzz_string_mutant);
                send_tcp(seperator);
            }

            if (delay != 0)
            {
                usleep(delay);
            }
        }
    }

exit:
    if (strcmp(output, "") != 0 && type == TYPE_FILE)
    {
        close(fd);
    }

    if (type == TYPE_TCP)
    {
        close_sock();
    }
    sdsfree(fuzz_string);
    sdsfree(fuzz_string_mutant);
    sdsfree(mutations_str);
    sdsfree(output);
    sdsfree(seperator);
    free(char_index);
    free(mutations);
    return 0;
}
