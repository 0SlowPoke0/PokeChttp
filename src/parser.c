#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "vector.h"
#include "parser.h"

int parse_method(char **req, Request_Line *rq)
{

    if (strncmp(*req, "GET", 3) == 0)
    {
        rq->method = "GET";
        *req += 3;
        return 0;
    }
    else if (strncmp(*req, "POST", 4) == 0)
    {
        rq->method = "POST";
        *req += 3;
        return 0;
    }

    return -1;
}

int parse_path(char **req, Request_Line *rq)
{
    while (**req == ' ')
    {
        (*req)++;
    }

    // printf("rest is %s\n", *req);

    char *end = *req;

    while (*end != ' ')
    {
        end++;
    }

    size_t len = end - *req + 1;

    char *tmp = malloc(len);

    if (tmp == NULL)
    {
        return -1;
    }

    strncpy(tmp, *req, len - 1);
    tmp[len] = '\0';
    // printf("path is %s\n", tmp);
    rq->path = tmp;

    while (*end == ' ')
    {
        end++;
    }

    *req = end;
}

void parse_http_req(dynarr *resparr, dynarr *req)
{

    char *tmp = req->ptr;
    Request_Line rql;
    parse_method(&tmp, &rql);

    // printf("rest is%s\n", tmp);

    parse_path(&tmp, &rql);

    char *res;

    if (strncmp(rql.path, "/echo", 5) == 0)
    {
        int echo_strlen = strlen(rql.path + 6);
        // printf("rest is %s", rql.path + 6);
        int len = snprintf(NULL, 0, "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: %d\r\n\r\n%s", echo_strlen, rql.path + 6);
        res = malloc(len+1);
        snprintf(res, len+1, "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: %d\r\n\r\n%s", echo_strlen, rql.path + 6);
        printf("rest is %s",res);

    }
    else if (strncmp(rql.path, "/ ", 1) == 0 && strlen(rql.path)==1)
    {
        res = "HTTP/1.1 200 OK\r\n\r\n";
    }
    else
    {

        res = "HTTP/1.1 404 Not Found\r\n\r\n";
    }

    dyn_push(resparr, res, strlen(res));
}