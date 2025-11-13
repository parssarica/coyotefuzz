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
    int word = fuzz_string_mutant[byte];
    word += random() % 255;
    while (word >= 32 && word <= 126)
    {
        word -= 32;
    }

    return (char)word;
}

void mut_binarize_multi(int **char_indexes, int char_count)
{
    for (int i = 0; i < char_count; i++)
    {
        fuzz_string_mutant[*((*char_indexes) + i)] =
            mut_binarize(*((*char_indexes) + i));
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
    char *tmp = malloc(char_indexes[1]);
    int old_size = char_indexes[1];
    int i = 0;
    int j = 0;
    unsigned long long int integer;
    int is_signed = 0;
    memset(tmp, 0, old_size);
    for (i = char_indexes[0]; i < char_indexes[0] + char_indexes[1]; i++)
    {
        tmp[j++] = fuzz_string_mutant[i];
    }

    integer = atoi(tmp);
    if (integer > 0)
    {
        is_signed = 0;
        if ((unsigned long long int)integer < 256)
            integer = 255;
        else if ((unsigned long long int)integer < 65536)
            integer = 65535;
        else if ((unsigned long long int)integer < 4294967296)
            integer = 4294967295;
        else if ((unsigned long long int)integer < 18446744073709551616)
            integer = 18446744073709551615;
    }
    else
    {
        is_signed = 1;
        if (random() % 2 == 0)
        {
            if ((signed long long int)integer < 128)
                integer = 255;
            else if ((signed long long int)integer < 32768)
                integer = 65535;
            else if ((signed long long int)integer < 2147483648)
                integer = 2147483647;
            else if ((signed long long int)integer < 9223372036854775808)
                integer = 9223372036854775807;
        }
        else
        {
            if ((signed long long int)integer > -128)
                integer = -127;
            else if ((signed long long int)integer > -32768)
                integer = -32767;
            else if ((signed long long int)integer > -2147483648)
                integer = -2147483647;
            else if ((signed long long int)integer > -9223372036854775808)
                integer = -9223372036854775807;
        }
    }
    tmp = realloc(tmp, 21);
    if (is_signed)
        snprintf(tmp, 21, "%lld", (long long signed int)integer);
    else
        snprintf(tmp, 21, "%llu", (long long unsigned int)integer);

    if (old_size < (int)strlen(tmp))
    {
        for (i = 0; i < ((int)strlen(tmp) - old_size); i++)
        {
            duplicate_byte(&fuzz_string_mutant, char_indexes[0]);
        }
    }

    for (i = 0; i < (int)strlen(tmp); i++)
    {
        fuzz_string_mutant[char_indexes[0] + i] = tmp[i];
    }

    free(tmp);
}

void mut_sign(int *char_indexes)
{
    char *tmp = malloc(char_indexes[1]);
    char *tmp2;
    char *tmp3;
    int old_size = char_indexes[1];
    int i = 0;
    int j = 0;
    int k = 0;
    memset(tmp, 0, old_size);
    for (i = char_indexes[0]; i < char_indexes[0] + char_indexes[1]; i++)
    {
        tmp[j++] = fuzz_string_mutant[i];
    }

    i = random() % 4;
    tmp3 = malloc(old_size);
    memcpy(tmp3, tmp, old_size);
    if (i < 2)
    {
        j = 2 << ((random() % 4) - 1);
        tmp2 = malloc(sizeof(char) * j + 1);
        tmp = realloc(tmp, old_size + strlen(tmp2) + 2);
        for (k = 0; k < j; k++)
        {
            *(tmp2 + k) = '0';
        }
        *(tmp2 + k) = 0;
        if (i == 0)
            snprintf(tmp, old_size + strlen(tmp2) + 1, "%s%s", tmp2, tmp3);
        else if (i == 1)
            snprintf(tmp, old_size + strlen(tmp2) + 1, "%s%s", tmp3, tmp2);
        free(tmp2);
    }
    else
    {
        tmp = realloc(tmp, old_size + 1);
        if (random() % 2 == 0)
            snprintf(tmp, char_indexes[1] + 1, "+%s", tmp3);
        else
            snprintf(tmp, char_indexes[1] + 1, "-%s", tmp3);
    }

    if (old_size < (int)strlen(tmp))
    {
        for (i = 0; i < ((int)strlen(tmp) - old_size); i++)
        {
            duplicate_byte(&fuzz_string_mutant, char_indexes[0]);
        }
    }

    for (i = 0; i < (int)strlen(tmp); i++)
    {
        fuzz_string_mutant[char_indexes[0] + i] = tmp[i];
    }

    free(tmp);
    free(tmp3);
}

void mut_repeat(int *char_indexes)
{
    sds newstring = sdsempty();
    char byte[1];
    int i = 0;
    for (int j = 0; j < char_indexes[2]; j++)
    {
        for (i = char_indexes[0]; i < char_indexes[1]; i++)
        {
            byte[0] = fuzz_string_mutant[i];
            newstring = sdscatlen(newstring, byte, 1);
        }
    }
    for (i = 0; i < (int)sdslen(newstring); i++)
    {
        duplicate_byte(&fuzz_string_mutant, char_indexes[0]);
    }
    for (i = 0; i < (int)sdslen(newstring); i++)
    {
        fuzz_string_mutant[i + char_indexes[0]] = newstring[i];
    }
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
    char delim[1];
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
    char delim[1];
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
    char delim[1];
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
    char byte_str[1];
    byte_str[0] = fuzz_string_mutant[byte_number];
    sds thousandize_byte = sdsempty();
    sds newstring = sdsempty();
    int i;
    for (i = 0; i < random() % 2000 + 1000; i++)
    {
        thousandize_byte = sdscatlen(thousandize_byte, byte_str, 1);
    }
    newstring = sdscatlen(newstring, fuzz_string_mutant, byte_number);
    newstring = sdscatsds(newstring, thousandize_byte);
    for (i = byte_number + 1; i < (int)sdslen(fuzz_string_mutant); i++)
    {
        byte_str[0] = fuzz_string_mutant[i];
        newstring = sdscatlen(newstring, byte_str, 1);
    }

    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));

    sdsfree(thousandize_byte);
    sdsfree(newstring);
}

void mut_thousandize_substring(int *char_indexes)
{
    int byte_number = char_indexes[0];
    char *byte_str = malloc(char_indexes[1] - char_indexes[2]);
    sds thousandize_byte = sdsempty();
    sds newstring = sdsempty();
    int i;
    for (i = char_indexes[0]; i < char_indexes[1]; i++)
    {
        byte_str[i - char_indexes[0]] = fuzz_string_mutant[i];
    }

    for (i = 0; i < random() % 2000 + 1000; i++)
    {
        thousandize_byte = sdscatlen(thousandize_byte, byte_str,
                                     char_indexes[1] - char_indexes[0]);
    }
    newstring = sdscatlen(newstring, fuzz_string_mutant, byte_number);
    newstring = sdscatsds(newstring, thousandize_byte);
    for (i = byte_number + 1; i < (int)sdslen(fuzz_string_mutant); i++)
    {
        byte_str[0] = fuzz_string_mutant[i];
        newstring = sdscatlen(newstring, byte_str, 1);
    }

    fuzz_string_mutant =
        sdscpylen(fuzz_string_mutant, newstring, sdslen(newstring));

    sdsfree(thousandize_byte);
    sdsfree(newstring);
    free(byte_str);
}

void mut_insert_byte(int *char_indexes)
{
    char byte_str[1];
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
