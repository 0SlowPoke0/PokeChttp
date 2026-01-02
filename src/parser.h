#ifndef REQ_LINE
#define REQ_LINE

#include "vector.h"

typedef struct {
  char *method;
  char *path;
} Request_Line;

int parse_method(char **req, Request_Line *rq);

int parse_path(char **req, Request_Line *rq);

void parse_http_req(dynarr *resparr, dynarr *req);

#endif