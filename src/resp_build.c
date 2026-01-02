#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *build_echo_response(Request_Line *rql) {

  int echo_strlen = strlen((*rql).path + 6);
  // printf("rest is %s", rql.path + 6);
  int len = snprintf(NULL, 0,
                     "HTTP/1.1 200 OK\r\nContent-Type: "
                     "text/plain\r\nContent-Length: %d\r\n\r\n%s",
                     echo_strlen, (*rql).path + 6);
  char *res = malloc(len + 1);

  snprintf(res, len + 1,
           "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: "
           "%d\r\n\r\n%s",
           echo_strlen, (*rql).path + 6);

  return res;
}

char *build_user_agent_response(Request_Line *rql) {}

char *build_ok_response() {

  int len = snprintf(NULL, 0, "HTTP/1.1 200 OK\r\n\r\n");
  char *res = malloc(len + 1);
  snprintf(res, len + 1, "HTTP/1.1 200 OK\r\n\r\n");

  return res;
}

char *build_not_found_response() {

  int len = snprintf(NULL, 0, "HTTP/1.1 404 Not Found\r\n\r\n");
  char *res = malloc(len + 1);
  snprintf(res, len + 1, "HTTP/1.1 404 Not Found\r\n\r\n");

  return res;
}
