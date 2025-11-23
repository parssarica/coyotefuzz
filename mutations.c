#include "fuzzer.h"
#include "sds.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int mut_bitflip(char byte, int bit) { return (char)((int)byte ^ (1 << bit)); }
void mut_bitflip_multi(int **char_indexes, int bit, int char_count)
{
    for (int i = 0; i < char_count; i++)
    {
        fuzz_string_mutant[*((*char_indexes) + i)] =
            mut_bitflip(fuzz_string_mutant[*((*char_indexes) + i)], bit);
    }
}

char mut_binarize(int byte)
{
    byte += random() % 255;
    while (byte >= 32 && byte <= 126)
    {
        byte -= 32;
    }

    return (char)byte;
}

void mut_binarize_multi(int **char_indexes, int char_count)
{
    for (int i = 0; i < char_count; i++)
    {
        fuzz_string_mutant[*((*char_indexes) + i)] =
            mut_binarize(fuzz_string_mutant[*((*char_indexes) + i)]);
    }
}

char mut_byteoverwrite() { return (char)(random() % 255); }

void mut_byteoverwrite_multi(int **char_indexes, int char_count)
{
    for (int i = 0; i < char_count; i++)
    {
        fuzz_string_mutant[*((*char_indexes) + i)] = (char)mut_byteoverwrite();
    }
}

void mut_removebyte(int byte) { remove_byte(&fuzz_string_mutant, byte); }

void mut_removebyte_multi(int **char_indexes, int char_count)
{
    for (int i = 0; i < char_count; i++)
    {
        mut_removebyte(*((*char_indexes) + i));
    }
}

void mut_duplicatebyte(int byte) { duplicate_byte(&fuzz_string_mutant, byte); }

void mut_duplicatebyte_multi(int **char_indexes, int char_count)
{
    for (int i = 0; i < char_count; i++)
    {
        mut_duplicatebyte(*((*char_indexes) + i));
    }
}

void mut_swapbyte(int **char_index)
{
    int i = fuzz_string_mutant[*(*char_index)];
    fuzz_string_mutant[*(*char_index)] =
        fuzz_string_mutant[*((*char_index + 1))];
    fuzz_string_mutant[*((*char_index + 1))] = i;
}

void mut_swapbyte_multi(int **char_index, int char_count)
{
    int i = 0;
    for (int j = 0; j < char_count; j += 2)
    {
        i = fuzz_string_mutant[*((*char_index + j))];
        fuzz_string_mutant[*((*char_index + j))] =
            fuzz_string_mutant[*((*char_index + j + 1))];
        fuzz_string_mutant[*((*char_index + j + 1))] = i;
    }
}

char mut_increment(char byte) { return (char)((uint8_t)byte + 1); }

void mut_increment_multi(int **char_indexes, int char_count)
{
    for (int i = 0; i < char_count; i++)
    {
        fuzz_string_mutant[*((*char_indexes) + i)] =
            mut_increment(fuzz_string_mutant[*((*char_indexes) + i)]);
    }
}

char mut_decrement(char byte) { return (char)((uint8_t)byte - 1); }

void mut_decrement_multi(int **char_indexes, int char_count)
{
    for (int i = 0; i < char_count; i++)
    {
        fuzz_string_mutant[*((*char_indexes) + i)] =
            mut_decrement(fuzz_string_mutant[*((*char_indexes) + i)]);
    }
}

void mut_boundary(int *char_indexes)
{
    sds integer_str = sdsempty();
    uint64_t integer_unsigned;
    int64_t integer_signed;
    char byte_str[2];
    int is_signed = 0;
    byte_str[1] = 0;
    int i;
    for (i = char_indexes[0]; i < char_indexes[0] + char_indexes[1]; i++)
    {
        byte_str[0] = fuzz_string_mutant[i];
        integer_str = sdscatlen(integer_str, byte_str, 1);
    }

    if (integer_str[0] == '-')
    {
        integer_signed = atoi(integer_str);
        is_signed = 1;
    }
    else
    {
        integer_unsigned = atoi(integer_str);
        is_signed = 0;
    }

    if (!is_signed)
    {
        if (integer_unsigned < 256)
            integer_unsigned = 255;
        else if (integer_unsigned < 65536)
            integer_unsigned = 65535;
        else if (integer_unsigned < 4294967296)
            integer_unsigned = 4294967295;
        else if (integer_unsigned <= 18446744073709551615ULL)
            integer_unsigned = 18446744073709551615ULL;
    }
    else
    {
        if (random() % 2 == 0)
        {
            if (integer_signed < 128)
                integer_signed = 127;
            else if (integer_signed < 32768)
                integer_signed = 32767;
            else if (integer_signed < 2147483648)
                integer_signed = 2147483647;
            else if (integer_signed <= 9223372036854775807)
                integer_signed = 9223372036854775807;
        }
        else
        {
            if (integer_signed > -128)
                integer_signed = -127;
            else if (integer_signed > -32768)
                integer_signed = -32767;
            else if (integer_signed > -2147483648)
                integer_signed = -2147483647;
            else if (integer_signed >= -9223372036854775807)
                integer_signed = -9223372036854775807;
        }
    }

    integer_str = sdscpylen(integer_str, "", 0);
    if (is_signed)
    {
        integer_str = sdscatprintf(integer_str, "%ld", integer_signed);
    }
    else
    {
        integer_str = sdscatprintf(integer_str, "%lu", integer_unsigned);
    }
    for (i = 0; i < (int)sdslen(integer_str) - char_indexes[1]; i++)
    {
        duplicate_byte(&fuzz_string_mutant, char_indexes[0]);
    }

    i = 0;
    for (int j = char_indexes[0];
         j < char_indexes[0] + (int)sdslen(integer_str); j++)
    {
        fuzz_string_mutant[j] = integer_str[i++];
    }
    sdsfree(integer_str);
}

void mut_sign(int *char_indexes)
{
    sds integer = sdsempty();
    char byte[2];
    byte[1] = 0;
    char *s;
    int i;
    for (i = char_indexes[0]; i < char_indexes[0] + char_indexes[1]; i++)
    {
        byte[0] = fuzz_string_mutant[i];
        integer = sdscatlen(integer, byte, 1);
    }
    i = random() % 4;
    if (i < 2)
    {
        s = malloc(sdslen(integer) + 1);
    }
    if (i == 0)
    {
        snprintf(s, sdslen(integer) + 1, "+%s", integer);
        integer = sdscpylen(integer, s, sdslen(integer) + 1);
        free(s);
    }
    else if (i == 1)
    {
        snprintf(s, sdslen(integer) + 1, "-%s", integer);
        integer = sdscpylen(integer, s, sdslen(integer) + 1);
        free(s);
    }
    else if (i == 2)
    {
        byte[0] = '+';
        integer = sdscatlen(integer, byte, 1);
    }
    else if (i == 3)
    {
        byte[0] = '-';
        integer = sdscatlen(integer, byte, 1);
    }
    i = sdslen(integer) - char_indexes[1];
    for (int j = 0; j < i; j++)
    {
        duplicate_byte(&fuzz_string_mutant, char_indexes[0]);
    }
    i = 0;
    for (int j = char_indexes[0]; j < char_indexes[0] + (int)sdslen(integer);
         j++)
    {
        fuzz_string_mutant[j] = integer[i++];
    }
    sdsfree(integer);
}

void mut_repeat(int *char_indexes)
{
    sds newstring = sdsempty();
    sds repeatedstring = sdsempty();
    int i = 0;
    for (i = 0; i < char_indexes[2]; i++)
    {
        repeatedstring =
            sdscatlen(repeatedstring, fuzz_string_mutant + char_indexes[0],
                      char_indexes[1] - char_indexes[0]);
    }
    newstring = sdscatlen(newstring, fuzz_string_mutant, char_indexes[0]);
    newstring = sdscatsds(newstring, repeatedstring);
    newstring = sdscatlen(newstring, fuzz_string_mutant + char_indexes[1],
                          sdslen(fuzz_string_mutant) - char_indexes[1]);
    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));

    sdsfree(newstring);
    sdsfree(repeatedstring);
}

void mut_repeat_multi(int *char_indexes, int count)
{
    int k;
    for (int i = 0; i < count; i++)
    {
        char_indexes[0] = random() % sdslen(fuzz_string_mutant);
        char_indexes[1] = random() % sdslen(fuzz_string_mutant);
        char_indexes[2] = random() % 5 + 2;
        if (char_indexes[1] < char_indexes[0])
        {
            k = char_indexes[1];
            char_indexes[1] = char_indexes[0];
            char_indexes[0] = k;
        }
        if (char_indexes[0] == char_indexes[1])
        {
            if (--char_indexes[0] < 0)
            {
                char_indexes[0]++;
                if (++char_indexes[1] >= (int)sdslen(fuzz_string_mutant))
                {
                    char_indexes[1]--;
                }
            }
        }
        mut_repeat(char_indexes);
    }
}

void mut_case(int *char_indexes)
{
    for (int i = char_indexes[0]; i < char_indexes[1]; i++)
    {
        if (fuzz_string_mutant[i] > 64 &&
            !(fuzz_string_mutant[i] >= 91 && fuzz_string_mutant[i] <= 96))
        {
            if (fuzz_string_mutant[i] > 90)
            {
                fuzz_string_mutant[i] -= 32;
            }
            else
            {
                fuzz_string_mutant[i] += 32;
            }
        }
    }
}

void mut_case_multi(int *char_indexes, int count)
{
    int k;
    for (int i = 0; i < count; i++)
    {
        char_indexes[0] = random() % sdslen(fuzz_string_mutant);
        char_indexes[1] = random() % sdslen(fuzz_string_mutant);
        if (char_indexes[1] < char_indexes[0])
        {
            k = char_indexes[1];
            char_indexes[1] = char_indexes[0];
            char_indexes[0] = k;
        }
        if (char_indexes[0] == char_indexes[1])
        {
            if (--char_indexes[0] < 0)
            {
                char_indexes[0]++;
                if (++char_indexes[1] >= (int)sdslen(fuzz_string_mutant))
                {
                    char_indexes[1]--;
                }
            }
        }
        mut_case(char_indexes);
    }
}

void mut_corruption(int *char_indexes)
{
    int j;
    if (char_indexes[1] == 0)
    {
        for (int i = 0; i < char_indexes[0]; i++)
        {
            mut_removebyte(sdslen(fuzz_string_mutant) - 1);
        }
    }
    else if (char_indexes[1] == 1)
    {
        for (int i = 0; i < char_indexes[0]; i++)
        {
            mut_removebyte(0);
        }
    }
    else if (char_indexes[1] == 2)
    {
        for (int i = 0; i < char_indexes[0]; i++)
        {
            j = random() % sdslen(fuzz_string_mutant);
            fuzz_string_mutant[j] = mut_byteoverwrite();
        }
    }
    else if (char_indexes[1] == 3)
    {
        for (int i = sdslen(fuzz_string_mutant) - 1; i > char_indexes[0]; i--)
        {
            fuzz_string_mutant[i] = mut_byteoverwrite();
        }
    }
    else if (char_indexes[1] == 4)
    {
        for (int i = 0; i < char_indexes[0]; i++)
        {
            fuzz_string_mutant[i] = mut_byteoverwrite();
        }
    }
}

void mut_reorder_section(int *char_indexes, char delimiter)
{
    char **contents;
    char delim[2];
    delim[1] = 0;
    int *length = malloc(sizeof(int) * char_indexes[0]);
    int *nums = malloc(sizeof(int) * char_indexes[0]);
    int i;
    int j = 0;
    int k = 0;
    int l = 0;
    sds newstring = sdsempty();
    for (i = 2; i <= (2 * char_indexes[0]); i += 2)
    {
        length[j++] = char_indexes[i];
    }

    delim[0] = delimiter;

    contents = malloc(sizeof(char **) * char_indexes[0]);
    k = 1;
    for (i = 0; i < char_indexes[0]; i++)
    {
        contents[i] = malloc(length[i]);
        l = 0;
        for (j = char_indexes[k]; j < char_indexes[k] + length[i]; j++)
        {
            contents[i][l++] = fuzz_string_mutant[j];
        }
        k += 2;
    }

    for (i = 0; i < char_indexes[0]; i++)
        nums[i] = i;

    for (i = char_indexes[0] - 1; i > 0; i--)
    {
        j = rand() % (i + 1);
        k = nums[i];
        nums[i] = nums[j];
        nums[j] = k;
    }
    for (i = 0; i < char_indexes[0]; i++)
    {
        newstring = sdscatlen(newstring, contents[nums[i]], length[nums[i]]);
        if (i + 1 != char_indexes[0])
            newstring = sdscatlen(newstring, delim, 1);
    }

    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));
    for (i = 0; i < char_indexes[0]; i++)
    {
        free(contents[i]);
    }
    free(contents);
    free(length);
    free(nums);
    sdsfree(newstring);
}

void mut_remove_section(int *char_indexes, char delimiter)
{
    char **contents;
    char delim[2];
    delim[1] = 0;
    int *length = malloc(sizeof(int) * char_indexes[0]);
    int *nums = malloc(sizeof(int) * char_indexes[0]);
    int *nums_removed;
    int i;
    int j = 0;
    int k = 0;
    int l = 0;
    sds newstring = sdsempty();
    for (i = 2; i <= (2 * char_indexes[0]); i += 2)
    {
        length[j++] = char_indexes[i];
    }

    delim[0] = delimiter;

    contents = malloc(sizeof(char **) * char_indexes[0]);
    k = 1;
    for (i = 0; i < char_indexes[0]; i++)
    {
        contents[i] = malloc(length[i]);
        l = 0;
        for (j = char_indexes[k]; j < char_indexes[k] + length[i]; j++)
        {
            contents[i][l++] = fuzz_string_mutant[j];
        }
        k += 2;
    }

    for (i = 0; i < char_indexes[0]; i++)
        nums[i] = i;

    i = random() % char_indexes[0];
    nums_removed = malloc(sizeof(int) * i);
    k = 0;
    for (j = 0; j < i; j++)
    {
        do
        {
            nums_removed[j] = random() % char_indexes[0];
            l = 0;
            for (k = 0; k < j; k++)
            {
                if (nums_removed[k] == nums_removed[j])
                {
                    l++;
                }
            }
        } while (l != 0);
    }

    for (k = 0; k < char_indexes[0]; k++)
    {
        l = 0;
        for (j = 0; j < i; j++)
        {
            if (k == nums_removed[j])
            {
                l++;
                break;
            }
        }
        if (!l)
        {
            newstring = sdscatlen(newstring, contents[k], length[k]);
            if (k + 1 != (char_indexes[0] - 1))
            {
                newstring = sdscatlen(newstring, delim, 1);
            }
        }
    }

    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));
    for (i = 0; i < char_indexes[0]; i++)
    {
        free(contents[i]);
    }
    free(nums_removed);
    free(contents);
    free(length);
    free(nums);
    sdsfree(newstring);
}

void mut_duplicate_section(int *char_indexes, char delimiter)
{
    char **contents;
    char delim[2];
    delim[1] = 0;
    int *length = malloc(sizeof(int) * char_indexes[0]);
    int *nums = malloc(sizeof(int) * char_indexes[0]);
    int *nums_duplicated;
    int i;
    int j = 0;
    int k = 0;
    int l = 0;
    sds newstring = sdsempty();
    for (i = 2; i <= (2 * char_indexes[0]); i += 2)
    {
        length[j++] = char_indexes[i];
    }

    delim[0] = delimiter;

    contents = malloc(sizeof(char **) * char_indexes[0]);
    k = 1;
    for (i = 0; i < char_indexes[0]; i++)
    {
        contents[i] = malloc(length[i]);
        l = 0;
        for (j = char_indexes[k]; j < char_indexes[k] + length[i]; j++)
        {
            contents[i][l++] = fuzz_string_mutant[j];
        }
        k += 2;
    }

    for (i = 0; i < char_indexes[0]; i++)
        nums[i] = i;

    i = random() % char_indexes[0];
    nums_duplicated = malloc(sizeof(int) * i);
    for (j = 0; j < i; j++)
    {
        nums_duplicated[j] = random() % char_indexes[0];
    }
    for (j = 0; j < char_indexes[0]; j++)
    {
        newstring = sdscatlen(newstring, contents[j], length[j]);
        if (j + 1 != char_indexes[0])
        {
            newstring = sdscatlen(newstring, delim, 1);
        }
        for (k = 0; k < i; k++)
        {
            if (nums_duplicated[k] == nums[j])
            {
                newstring = sdscatlen(newstring, contents[j], length[j]);
                if (j + 1 != char_indexes[0])
                {
                    newstring = sdscatlen(newstring, delim, 1);
                }
            }
        }
    }
    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));
    for (i = 0; i < char_indexes[0]; i++)
    {
        free(contents[i]);
    }
    free(contents);
    free(length);
    free(nums);
    free(nums_duplicated);
    sdsfree(newstring);
}

void mut_thousandize_byte(int *char_indexes)
{
    int byte_number = char_indexes[0];
    char byte_str[2];
    byte_str[0] = fuzz_string_mutant[byte_number];
    byte_str[1] = 0;
    sds thousandize_byte = sdsempty();
    sds newstring = sdsempty();
    int i;
    for (i = 0; i < random() % 2000 + 1000; i++)
    {
        thousandize_byte = sdscatlen(thousandize_byte, byte_str, 1);
    }
    newstring = sdscatlen(newstring, fuzz_string_mutant, byte_number);
    newstring = sdscatsds(newstring, thousandize_byte);
    newstring = sdscatlen(newstring, fuzz_string_mutant + byte_number + 1,
                          sdslen(fuzz_string_mutant) - byte_number - 1);

    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));

    sdsfree(thousandize_byte);
    sdsfree(newstring);
}

void mut_thousandize_substring(int *char_indexes)
{
    int byte_number = char_indexes[0];
    char *byte_str = malloc(char_indexes[1] - char_indexes[0] + 1);
    byte_str[char_indexes[1] - char_indexes[0]] = 0;
    sds thousandize_byte = sdsempty();
    sds newstring = sdsempty();
    int i;
    for (i = char_indexes[0]; i <= char_indexes[1]; i++)
    {
        byte_str[i - char_indexes[0]] = fuzz_string_mutant[i];
    }

    for (i = 0; i < random() % 2000 + 1000; i++)
    {
        thousandize_byte = sdscatlen(thousandize_byte, byte_str,
                                     char_indexes[1] - char_indexes[0] + 1);
    }
    newstring = sdscatlen(newstring, fuzz_string_mutant, byte_number);
    newstring = sdscatsds(newstring, thousandize_byte);
    newstring = sdscatlen(newstring, fuzz_string_mutant + byte_number + 1,
                          sdslen(fuzz_string_mutant) - byte_number - 1);

    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));

    sdsfree(thousandize_byte);
    sdsfree(newstring);
    free(byte_str);
}

void mut_insert_byte(int *char_indexes)
{
    char byte_str[2];
    byte_str[1] = 0;
    sds newstring = sdsempty();
    int i = random() % 4;
    if (i == 3)
    {
        byte_str[0] = mut_binarize(random() % 255);
    }
    else
    {
        if (i == 0)
        {
            byte_str[0] = (char)0;
        }
        else if (i == 1)
        {
            byte_str[0] = (char)127;
        }
        else if (i == 2)
        {
            byte_str[0] = (char)255;
        }
    }
    newstring = sdscatlen(newstring, fuzz_string_mutant, char_indexes[0] + 1);
    newstring = sdscatlen(newstring, byte_str, 1);
    for (i = char_indexes[0] + 2; i < (int)sdslen(fuzz_string_mutant); i++)
    {
        byte_str[0] = fuzz_string_mutant[i];
        newstring = sdscatlen(newstring, byte_str, 1);
    }
    // newstring = sdscatlen(newstring, newstring + char_indexes[0] + 1,
    //                       sdslen(newstring) - char_indexes[0] - 1);
    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));
    sdsfree(newstring);
}

void mut_insert_byte_multi(int *char_indexes, int count)
{
    for (int i = 0; i < count; i++)
    {
        char_indexes[0] = random() % sdslen(fuzz_string_mutant);
        mut_insert_byte(char_indexes);
    }
}

void mut_change_delimiter(int *char_indexes, char delimiter)
{
    char **contents;
    char *delims_available = " ,;\n\t\x00\x7f\xff|(){}[]\\/*-+";
    char delim[2];
    delim[1] = 0;
    int *length = malloc(sizeof(int) * char_indexes[0]);
    int i;
    int j = 0;
    int k = 0;
    int l = 0;
    sds newstring = sdsempty();
    for (i = 2; i <= (2 * char_indexes[0]); i += 2)
    {
        length[j++] = char_indexes[i];
    }

    delim[0] = delimiter;

    contents = malloc(sizeof(char **) * char_indexes[0]);
    k = 1;
    for (i = 0; i < char_indexes[0]; i++)
    {
        contents[i] = malloc(length[i]);
        l = 0;
        for (j = char_indexes[k]; j < char_indexes[k] + length[i]; j++)
        {
            contents[i][l++] = fuzz_string_mutant[j];
        }
        k += 2;
    }

    for (i = 0; i < char_indexes[0]; i++)
    {
        newstring = sdscatlen(newstring, contents[i], length[i]);
        if (i + 1 != char_indexes[0])
        {
            delim[0] = delims_available[random() % 20];
            newstring = sdscatlen(newstring, delim, 1);
        }
    }

    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));
    for (i = 0; i < char_indexes[0]; i++)
    {
        free(contents[i]);
    }
    free(contents);
    free(length);
    sdsfree(newstring);
}

void mut_change_single_delimiter(int *char_indexes, char delimiter)
{
    char **contents;
    char *delims_available = " ,;\n\t\x00\x7f\xff|(){}[]\\/*-+";
    char delim[2];
    delim[1] = 0;
    int *length = malloc(sizeof(int) * char_indexes[0]);
    int i;
    int j = 0;
    int k = 0;
    int l = 0;
    sds newstring = sdsempty();
    for (i = 2; i <= (2 * char_indexes[0]); i += 2)
    {
        length[j++] = char_indexes[i];
    }

    delim[0] = delimiter;

    contents = malloc(sizeof(char **) * char_indexes[0]);
    k = 1;
    for (i = 0; i < char_indexes[0]; i++)
    {
        contents[i] = malloc(length[i]);
        l = 0;
        for (j = char_indexes[k]; j < char_indexes[k] + length[i]; j++)
        {
            contents[i][l++] = fuzz_string_mutant[j];
        }
        k += 2;
    }

    delim[0] = delims_available[random() % 20];
    for (i = 0; i < char_indexes[0]; i++)
    {
        newstring = sdscatlen(newstring, contents[i], length[i]);
        if (i + 1 != char_indexes[0])
        {
            newstring = sdscatlen(newstring, delim, 1);
        }
    }

    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));
    for (i = 0; i < char_indexes[0]; i++)
    {
        free(contents[i]);
    }
    free(contents);
    free(length);
    sdsfree(newstring);
}

void mut_xor(int *char_indexes, int value)
{
    fuzz_string_mutant[char_indexes[0]] =
        fuzz_string_mutant[char_indexes[0]] ^ value;
}

void mut_xor_multi(int *char_indexes, int amount)
{
    for (int i = 0; i < amount; i++)
    {
        fuzz_string_mutant[char_indexes[i]] =
            fuzz_string_mutant[char_indexes[i]] ^ mut_byteoverwrite();
    }
}

void mut_and(int *char_indexes, int value)
{
    fuzz_string_mutant[char_indexes[0]] =
        fuzz_string_mutant[char_indexes[0]] & value;
}

void mut_and_multi(int *char_indexes, int amount)
{
    for (int i = 0; i < amount; i++)
    {
        fuzz_string_mutant[char_indexes[i]] =
            fuzz_string_mutant[char_indexes[i]] & mut_byteoverwrite();
    }
}

void mut_not(int *char_indexes)
{
    fuzz_string_mutant[char_indexes[0]] = ~fuzz_string_mutant[char_indexes[0]];
}

void mut_not_multi(int *char_indexes, int amount)
{
    for (int i = 0; i < amount; i++)
    {
        fuzz_string_mutant[char_indexes[i]] =
            ~fuzz_string_mutant[char_indexes[i]];
    }
}

void mut_or(int *char_indexes, int value)
{
    fuzz_string_mutant[char_indexes[0]] =
        fuzz_string_mutant[char_indexes[0]] | value;
}

void mut_or_multi(int *char_indexes, int amount)
{
    for (int i = 0; i < amount; i++)
    {
        fuzz_string_mutant[char_indexes[i]] =
            fuzz_string_mutant[char_indexes[i]] | mut_byteoverwrite();
    }
}
