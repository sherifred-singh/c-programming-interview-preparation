/*
 * ============================================================================
 * Problem: Zero-Heap Packet Tokenization (Strict ISO C99)
 * ============================================================================
 */

#include <stdio.h>
#include <string.h>

static char *embedded_strtok_r(char *str, char delim, char **saveptr)
{
    char *start;
    char *sep;

    if (str != NULL) {
        *saveptr = str;
    }
    start = *saveptr;
    if (start == NULL || *start == '\0') {
        return NULL;
    }

    sep = strchr(start, delim);
    if (sep != NULL) {
        *sep = '\0';
        *saveptr = sep + 1;
    } else {
        *saveptr = NULL;
    }
    return start;
}

static void parse_relay_command(char *packet)
{
    char *saveptr = NULL;
    char *token = embedded_strtok_r(packet, ',', &saveptr);
    if (!token) return;

    printf(" - Relay ID : %s\n", token);

    token = embedded_strtok_r(NULL, ',', &saveptr);
    if (token) printf(" - Mode     : %s\n", token);

    token = embedded_strtok_r(NULL, ',', &saveptr);
    if (token) printf(" - State    : %s\n", token);

    token = embedded_strtok_r(NULL, ',', &saveptr);
    if (token) printf(" - Delay (s): %s\n", token);
}

int main(void)
{
    char cmd[] = "R2,AUTO,1,120";
    printf("=== Day 17: Reentrant Zero-Copy Packet Tokenizer ===\n\n");
    printf("Parsing command string: \"%s\"\n", cmd);
    parse_relay_command(cmd);
    return 0;
}
