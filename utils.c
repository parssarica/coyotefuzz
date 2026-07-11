/*
Pars SARICA
2025-10-31
*/

#include "fuzzer.h"
#include "sds.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void logo(void)
{
    printf("                          _____     ________                 \n");
    printf("_________________  _________  /________  __/___  ____________\n");
    printf(
        "_  ___/  __ \\_  / / /  __ \\  __/  _ \\_  /_ _  / / /__  /__  /\n");
    printf("/ /__ / /_/ /  /_/ // /_/ / /_ /  __/  __/ / /_/ /__  /__  /_\n");
    printf("\\___/ \\____/_\\__, / \\____/\\__/ \\___//_/    \\__,_/ "
           "_____/____/\n");
    printf("            /____/                                           \n\n");
}

void help(void)
{
    logo();
    printf("coyotefuzz <OPTIONS>\n\n");
    printf("Options:\n");
    printf(
        "    -h / --help                   Shows this help message and exit\n");
    printf("    -V / --version                Shows version\n");
    printf("    -s / --string                 Sets the string that program "
           "will work on\n");
    printf("    -f / --file                   Reads the string that program "
           "will work on from "
           "a file\n");
    printf("    -n / --number                 Sets how many times does program "
           "mutate the "
           "string\n");
    printf("    -o / --output                 Sets where to write the "
           "mutated outputs "
           "(Default: stdout)\n");
    printf("    -m / --mutations              Sets which mutations will "
           "coyotefuzz use "
           "(Default: All)\n");
    printf("    -d / --delay                  Sets how many milliseconeds to "
           "wait after "
           "every output (Default: No delay)\n");
    printf("    -t / --type                   Sets the type of output "
           "(Default: stdout)\n");
    printf("    -l / --last                   Shows only the last mutated "
           "output\n");
    printf("    --seperator                   Shows only the last mutated "
           "output\n");
    printf("    --help-mutations              Shows available mutations\n");
    printf("    --help-types                  Shows available types\n");
    printf("    --disable-recursive-mutations Disables recursive mutations\n");
    printf("    --allow-big-mutations         Enables mutations thousandize "
           "byte and thousandize substring\n");
    printf("    --seed                        Sets the seed of random\n");
    printf("    --strip                       Strips the string\n");
}

void help_mutations(void)
{
    logo();
    printf("coyotefuzz --help-mutations\n\n");
    printf("\t1- Bitflip\t\t\t\tFlips a random bit on a random character\n");
    printf(
        "\t2- Bitflip multi\t\t\tFlips a random bit on multiple characters\n");
    printf("\t3- Binarize\t\t\t\tReplace a character with a non printable "
           "character\n");
    printf("\t4- Binarize multi\t\t\tReplace several characters with a non "
           "printable character\n");
    printf("\t5- Byte overwrite\t\t\tReplace a character with a random "
           "character\n");
    printf("\t6- Byte overwrite multi\t\t\tReplace several characters with "
           "random characters\n");
    printf("\t7- Remove byte\t\t\t\tRemoves a random byte\n");
    printf("\t8- Remove byte multi\t\t\tRemoves several random bytes\n");
    printf("\t9- Duplicate byte\t\t\tDuplicates a random byte\n");
    printf("\t10- Duplicate byte multi\t\tDuplicates several random bytes\n");
    printf("\t11- Swap byte\t\t\t\tSwaps the place of two random characters\n");
    printf("\t12- Swap byte multi\t\t\tSwaps the place of several random "
           "characters\n");
    printf(
        "\t13- Increment\t\t\t\tIncrements a random character's ASCII value\n");
    printf("\t14- Increment multi\t\t\tIncrements several random character's "
           "ASCII values\n");
    printf(
        "\t15- Decrement\t\t\t\tDecrements a random character's ASCII value\n");
    printf("\t16- Decrement multi\t\t\tDecrements several random character's "
           "ASCII values\n");
    printf("\t17- Boundary\t\t\t\tChanges a number with its maximum value "
           "possible (If it's 8-bits, then it will be changed with 255)\n");
    printf("\t18- Sign\t\t\t\tAdds a sign to numbers\n");
    printf("\t19- Repeat\t\t\t\tRepeats a substring severeal times\n");
    printf("\t20- Repeat multi\t\t\tChooses different substrings and repeat "
           "them several times\n");
    printf("\t21- Case\t\t\t\tChanges the case of a byte\n");
    printf("\t22- Case multi\t\t\t\tChanges the case of multiple bytes\n");
    printf(
        "\t23- Corruption\t\t\t\tRemoves some bytes from end or beginning or "
        "randomizes a random byte or several bytes from end or beginning\n");
    printf(
        "\t24- Reorder section\t\t\tShuffles sections divided by delimiters\n");
    printf("\t25- Remove section\t\t\tRemoves a section from sections divided "
           "by delimiters\n");
    printf("\t26- Duplicate section\t\t\tDuplicates a section from sections "
           "divided by delimiters\n");
    printf("\t27- Thousandize byte\t\t\tRepeats a byte thousands of times\n");
    printf("\t28- Thousandize substring\t\tRepeats a substring thousands of "
           "times\n");
    printf("\t29- Insert byte\t\t\t\tInsert a random byte to a random place\n");
    printf(
        "\t30- Insert byte multi\t\t\tInsert random bytes to random places\n");
    printf("\t31- Change delimiter\t\t\tChanges the delimiter of string with "
           "something different for each instance\n");
    printf("\t32- Change single delimiter\t\tChanges the delimiter of string "
           "with same delimiter for each instance\n");
    printf("\t33- XOR byte\t\t\t\tXORs a random byte\n");
    printf("\t34- XOR byte multi\t\t\tXORs several random bytes\n");
    printf("\t35- AND byte\t\t\t\tANDs a random byte\n");
    printf("\t36- AND byte multi\t\t\tANDs several random bytes\n");
    printf("\t37- NOT byte\t\t\t\tNOTs a random byte\n");
    printf("\t38- NOT byte multi\t\t\tNOTs several random bytes\n");
    printf("\t39- OR byte\t\t\t\tORs a random byte\n");
    printf("\t40- OR byte multi\t\t\tORs several random bytes\n");
}

void help_types(void)
{
    logo();
    printf("coyotefuzz --help-types\n\n");
    printf("\t0- Auto\t\t\t\tIf no type is specified and something is written "
           "on output, then its type will be guessed.\n");
    printf("\t1- STDOUT\t\t\tWrite the mutated strings to stdout. (Default "
           "one)\n");
    printf("\t2- File\t\t\t\tWrite the mutated strings to a file.\n");
    printf("\t3- TCP\t\t\t\tSend the mutated strings to a TCP server.\n");
    printf("\t4- TCP Server\t\t\tSend the mutated strings to client over "
           "TCP.\n");
}

void version(void)
{
    logo();
    printf("v%s\n", VERSION);
}

void remove_byte(sds *string, int byte)
{
    sds res = sdsempty();
    res = sdscatlen(res, *string, byte);
    res = sdscatlen(res, *string + byte + 1, sdslen(*string) - byte - 1);
    *string = sdscpylen(*string, res, sdslen(res));
    sdsfree(res);
}

void duplicate_byte(sds *string, int byte)
{
    sds res = sdsempty();
    char tmp[2];
    tmp[1] = 0;
    res = sdscatlen(res, *string, byte);
    tmp[0] = (*string)[byte];
    res = sdscatlen(res, tmp, 1);
    res = sdscatlen(res, *string + byte, sdslen(*string) - byte);
    *string = sdscpylen(*string, res, sdslen(res));
    sdsfree(res);
}

sds extract_int(char *string)
{
    sds num1 = sdsempty();
    char tmp[2];
    tmp[1] = 0;
    int follow_sign = 0;
    int follow_num = 0;
    for (int i = 0; i < (int)strlen(string); i++)
    {
        if (string[i] == '-')
        {
            follow_sign = !follow_sign;
            continue;
        }

        if ((int)string[i] >= 0x30 && (int)string[i] <= 0x39)
        {
            if (follow_sign)
            {
                num1 = sdscatprintf(num1, "-%c", string[i]);
                follow_sign = 0;
            }
            else
            {
                tmp[0] = string[i];
                num1 = sdscatlen(num1, tmp, 1);
            }
            follow_num = 1;
        }
        else
        {
            if (follow_num)
                break;
        }

        if (!follow_num && follow_sign)
            follow_sign = 0;
    }

    return num1;
}

int section_seperator(size_t *char_indexes)
{
    char *delims = " ,;\n\t\x00\x7f\xff|(){}[]\\/*-+";
    sds delims2 = sdsempty();
    char delim[2];
    delim[1] = 0;
    sds *tokens;
    int i, j, k, l, skip_count = 0;
    for (i = 0; i < 20; i++)
    {
        for (j = 1; j < (int)sdslen(fuzz_string_mutant) - 1; j++)
        {
            if (fuzz_string_mutant[j] == delims[i])
            {
                delim[0] = delims[i];
                if (strstr(delims2, delim) == NULL)
                {
                    delims2 = sdscatlen(delims2, delim, 1);
                    break;
                }
            }
        }
    }
    if (sdslen(delims2) == 0)
    {
        sdsfree(delims2);
        return -1;
    }
    delim[0] = delims2[random() % sdslen(delims2)];
    tokens = sdssplitlen(fuzz_string_mutant, sdslen(fuzz_string_mutant), delim,
                         1, &i);
    char_indexes = argcount(i * 2 + 1);
    char_indexes[0] = i;
    k = 0;
    l = 0;
    for (j = 0; j < i; j++)
    {
        if (sdslen(tokens[j]) != 0)
        {
            char_indexes[++k] = l;
            // strstr(fuzz_string_mutant, tokens[j]) - fuzz_string_mutant;
            char_indexes[++k] = sdslen(tokens[j]);
            l += sdslen(tokens[j]);
        }
        else
        {
            skip_count++;
        }
    }

    char_indexes[0] -= skip_count;

    sdsfreesplitres(tokens, i);
    sdsfree(delims2);
    return (int)delim[0];
}

int auto_detect_type(char *output)
{
    size_t i;
    if (!strcmp(output, ""))
        return TYPE_STDOUT;

    for (i = 0; i < strlen(output); i++)
    {
        if (!((output[i] >= 0x30 && output[i] <= 0x39) || output[i] == '.' ||
              output[i] == ':'))
        {
            break;
        }
    }

    if (strstr(output, ".") == NULL)
        return TYPE_FILE;

    if (i == strlen(output))
        return TYPE_TCP;

    return TYPE_FILE;
}
