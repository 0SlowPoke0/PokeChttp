#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *build_echo_response(Request_Line *rql);

char *build_user_agent_response(char *headers);

char *build_file_exist_res();

char *build_ok_response();

char *build_not_found_response();

char *build_file_exist_res(char *files);

char *build_post_resp(char *headers, char *body, char *files);