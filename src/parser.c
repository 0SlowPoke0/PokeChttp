#include "parser.h"
#include "resp_build.h"
#include "vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

extern char *file_dir;

int parse_method(char **req, Request_Line *rq) {

  if (strncmp(*req, "GET", 3) == 0) {
    rq->method = "GET";
    *req += 3;
    return 0;
  } else if (strncmp(*req, "POST", 4) == 0) {
    rq->method = "POST";
    *req += 4;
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

void parse_http_req(dynarr *resparr, dynarr *req) {

  char *tmp = req->ptr;
  Request_Line rql;
  parse_method(&tmp, &rql);

  // printf("rest is%s\n", tmp);

  parse_path(&tmp, &rql);
  // printf("headers are %s\n", tmp);

  char *headers = tmp;

  char *res;
  // printf("path is %s and its length is %lu", rql.path, strlen(rql.path));

  if (strncmp(rql.method, "POST", 4) == 0) {
    // printf("are we reaching here");

    while (1) {
      if (strncmp(tmp, "\r\n\r\n", 4) == 0) {
        tmp = tmp + 4;
        break;
      }
      tmp++;
    }

    res = build_post_resp(headers, tmp, rql.path + 1);

  } else if (strncmp(rql.path, "/echo", 5) == 0) {
    res = build_echo_response(&rql);

  } else if (strncmp(rql.path, "/files ", 6) == 0) {

    res = build_file_exist_res(rql.path + 1);

  } else if (strncmp(rql.path, "/user-agent", 11) == 0) {
    res = build_user_agent_response(headers);

  } else if (strncmp(rql.path, "/", 1) == 0 && strlen(rql.path) == 1) {

    res = build_ok_response();

  } else {

    res = build_not_found_response();
  }

  dyn_push(resparr, res, strlen(res));
  free(res);
}