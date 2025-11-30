/*
Pars SARICA
2025-10-31
*/

#include "fuzzer.h"
#include "sds.h"
#include <arpa/inet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

int sock;

int sock_set(sds output)
{
    sds *tokens;
    sds ip = sdsempty();
    int port;
    int count;
    struct sockaddr_in addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0)
    {
        perror("socket");
        return -1;
    }

    tokens = sdssplitlen(output, sdslen(output), ":", 1, &count);
    if (count != 2)
    {
        port = 80;
    }

    ip = sdscpylen(ip, tokens[0], sdslen(tokens[0]));
    if (count == 2)
        port = atoi(tokens[1]);
    sdsfreesplitres(tokens, count);
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (inet_pton(AF_INET, ip, &addr.sin_addr) <= 0)
    {
        perror("inet_pton");
        return -1;
    }

    sdsfree(ip);

    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0)
    {
        perror("connect");
        close(sock);
        return -1;
    }

    return 0;
}

int send_tcp(sds data)
{
    ssize_t sent;

    sent = send(sock, data, sdslen(data), 0);
    if (sent < 0)
    {
        perror("send");
        close(sock);
        return -1;
    }

    return sent;
}

void close_sock(void) { close(sock); }
