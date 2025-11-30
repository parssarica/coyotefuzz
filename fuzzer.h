/*
Pars SARICA
2025-10-31
*/

#include "sds.h"
#define VERSION "1.0"
#define MUTATION_COUNT 40
#define MUTATION_BITFLIP 0
#define MUTATION_BITFLIP_MULTI 1
#define MUTATION_BINARIZE 2
#define MUTATION_BINARIZE_MULTI 3
#define MUTATION_BYTEOVERWRITE 4
#define MUTATION_BYTEOVERWRITE_MULTI 5
#define MUTATION_REMOVEBYTE 6
#define MUTATION_REMOVEBYTE_MULTI 7
#define MUTATION_DUPLICATEBYTE 8
#define MUTATION_DUPLICATEBYTE_MULTI 9
#define MUTATION_SWAPBYTE 10
#define MUTATION_SWAPBYTE_MULTI 11
#define MUTATION_INCREMENT 12
#define MUTATION_INCREMENT_MULTI 13
#define MUTATION_DECREMENT 14
#define MUTATION_DECREMENT_MULTI 15
#define MUTATION_BOUNDARY 16
#define MUTATION_SIGN 17
#define MUTATION_REPEAT 18
#define MUTATION_REPEAT_MULTI 19
#define MUTATION_CASE 20
#define MUTATION_CASE_MULTI 21
#define MUTATION_CORRUPTION 22
#define MUTATION_REORDER_SECTION 23
#define MUTATION_REMOVE_SECTION 24
#define MUTATION_DUPLICATE_SECTION 25
#define MUTATION_THOUSANDIZE_BYTE 26
#define MUTATION_THOUSANDIZE_SUBSTRING 27
#define MUTATION_INSERT_BYTE 28
#define MUTATION_INSERT_BYTE_MULTI 29
#define MUTATION_CHANGE_DELIMITER 30
#define MUTATION_CHANGE_SINGLE_DELIMITER 31
#define MUTATION_XOR 32
#define MUTATION_XOR_MULTI 33
#define MUTATION_AND 34
#define MUTATION_AND_MULTI 35
#define MUTATION_NOT 36
#define MUTATION_NOT_MULTI 37
#define MUTATION_OR 38
#define MUTATION_OR_MULTI 39

#define TYPE_AUTO 0
#define TYPE_STDOUT 1
#define TYPE_FILE 2
#define TYPE_TCP 3

extern sds fuzz_string_mutant;

int mut_bitflip(char, int);
void mut_bitflip_multi(size_t **, int, int);
char mut_binarize(int);
void mut_binarize_multi(size_t **, int);
char mut_byteoverwrite(void);
void mut_byteoverwrite_multi(size_t **, int);
void mut_removebyte(int);
void mut_removebyte_multi(size_t *, size_t);
void mut_duplicatebyte(int);
void mut_duplicatebyte_multi(size_t *, size_t);
void mut_swapbyte(size_t **);
void mut_swapbyte_multi(size_t **, int);
char mut_increment(char);
void mut_increment_multi(size_t **, int);
char mut_decrement(char);
void mut_decrement_multi(size_t **, int);
void mut_boundary(size_t *);
void mut_sign(size_t *);
void mut_repeat(size_t *);
void mut_repeat_multi(size_t *, int);
void mut_case(size_t *);
void mut_case_multi(size_t *, int);
void mut_corruption(size_t *);
void mut_reorder_section(size_t *, char);
void mut_remove_section(size_t *, char);
void mut_duplicate_section(size_t *, char);
void mut_thousandize_byte(size_t *);
void mut_thousandize_substring(size_t *);
void mut_insert_byte(size_t *);
void mut_insert_byte_multi(size_t *, size_t);
void mut_change_delimiter(size_t *, char);
void mut_change_single_delimiter(size_t *, char);
void mut_xor(size_t *, int);
void mut_xor_multi(size_t *, int);
void mut_and(size_t *, int);
void mut_and_multi(size_t *, int);
void mut_not(size_t *);
void mut_not_multi(size_t *, int);
void mut_or(size_t *, int);
void mut_or_multi(size_t *, int);
void version(void);
int main(int, char **);
void remove_byte(sds *, int);
void duplicate_byte(sds *, int);
void logo(void);
void help(void);
void help_mutations(void);
void help_types(void);
sds extract_int(char *);
int section_seperator(size_t *);
size_t *argcount(size_t);
int send_tcp(sds);
int sock_set(sds);
int compare_ints(const void *, const void *);
void close_sock(void);
int auto_detect_type(char *);
