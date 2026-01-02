#include "parser.h"
#include "resp_build.h"
#include "vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

int parse_method(char **req, Request_Line *rq) {

  if (strncmp(*req, "GET", 3) == 0) {
    rq->method = "GET";
    *req += 3;
    return 0;
  } else if (strncmp(*req, "POST", 4) == 0) {
    rq->method = "POST";
    *req += 3;
    return 0;
  }

  return -1;
}

int parse_path(char **req, Request_Line *rq) {
  while (**req == ' ') {
    (*req)++;
  }

  char *end = *req;

  while (*end != ' ') {
    end++;
  }

  size_t len = end - *req; // Removed the +1

  char *tmp = malloc(len + 1); // +1 for null terminator

  if (tmp == NULL) {
    return -1;
  }

  strncpy(tmp, *req, len);
  tmp[len] = '\0'; // Now this is correct

  rq->path = tmp;

  // Skip whitespace
  while (*end == ' ') {
    end++;
  }

  // Skip http version
  while (*end != '\r') {
    end++;
  }

  // Skip end of request-line(/r/n)
  while (*end == ' ' || *end == '\r' || *end == '\n') {
    end++;
  }

  *req = end;
  return 0; // Added return value
}

char *parse_user_agent(char *headers) {
  while (1) {

    if (headers[0] == '\r' && headers[1] == '\n' && headers[2] == '\r' &&
        headers[3] == '\n') {
      break;
    }

    if (strncasecmp(headers, "User-Agent:", 11) == 0) {
      headers += 11;

      // printf("headers are %s", headers);

      while (*headers == ' ') {
        headers++;
      }

      char *end = headers;

      while (*end != '\r') {
        end++;
      }

      size_t len = end - headers;
      char *usr_agt = malloc(len + 1);
      memcpy(usr_agt, headers, len);
      usr_agt[len + 1] = '\0';

      // printf("user agent is %s", usr_agt);

      int usr_strlen = strlen(usr_agt);
      // printf("rest is %s", rql.path + 6);
      int resp_len = snprintf(NULL, 0,
                              "HTTP/1.1 200 OK\r\nContent-Type: "
                              "text/plain\r\nContent-Length: %d\r\n\r\n%s",
                              usr_strlen, usr_agt);
      char *res = malloc(resp_len + 1);

      snprintf(res, resp_len + 1,
               "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: "
               "%d\r\n\r\n%s",
               usr_strlen, usr_agt);

      free(usr_agt);

      return res;

      break;
    }

    headers++;
  }
}

void parse_http_req(dynarr *resparr, dynarr *req) {

  char *tmp = req->ptr;
  Request_Line rql;
  parse_method(&tmp, &rql);

  // printf("rest is%s\n", tmp);

  parse_path(&tmp, &rql);
  // printf("headers are %s\n", tmp);

  char *res;
  printf("path is %s and its length is %lu", rql.path, strlen(rql.path));

  if (strncmp(rql.path, "/echo", 5) == 0) {
    res = build_echo_response(&rql);

  } else if (strncmp(rql.path, "/user-agent", 11) == 0) {
    res = parse_user_agent(tmp);

  } else if (strncmp(rql.path, "/", 1) == 0 && strlen(rql.path) == 1) {

    res = build_ok_response();

  } else {

    res = build_not_found_response();
  }

  dyn_push(resparr, res, strlen(res));
  free(res);
}