#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *build_echo_response(Request_Line *rql);

char *build_user_agent_response(Request_Line *rql);

char *build_ok_response();

char *build_not_found_response();
