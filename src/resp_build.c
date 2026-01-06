#include "parser.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <unistd.h>

extern char *file_dir;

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

char *build_user_agent_response(char *headers) {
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

  return NULL;
}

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

off_t get_fd_size(const char *path) {
  struct stat st;
  if (stat(path, &st) == -1) {
    return -1;
  }

  return st.st_size;
}

char *build_file_path(char *files) {

  char *file_name = strchr(files, '/');

  if (!file_name) {
    return build_not_found_response();
  }

  file_name++;

  int len = snprintf(NULL, 0, " %s%s", file_dir, file_name);
  char *full_path = malloc(len + 1);

  if (!full_path) {
    return NULL;
  }

  snprintf(full_path, len + 1, "%s%s", file_dir, file_name);
  return full_path;
}

char *build_file_exist_res(char *files) {

  // get file from the path

  char *full_path = build_file_path(files);

  // printf(" thie file after joining %s", full_path);

  off_t file_size = get_fd_size(full_path);

  printf("file size is %ld", file_size);

  if (file_size == -1) {
    return build_not_found_response();
  }

  char contents[file_size];

  FILE *file = fopen(full_path, "r");

  fread(contents, 1, file_size, file);

  fclose(file);

  int resp_len =
      snprintf(NULL, 0,
               "HTTP/1.1 200 OK\r\nContent-Type: "
               "application/octet-stream\r\nContent-Length: %ld\r\n\r\n%s",
               file_size, contents);
  char *res = malloc(resp_len + 1);

  snprintf(res, resp_len + 1,
           "HTTP/1.1 200 OK\r\nContent-Type: "
           "application/octet-stream\r\nContent-Length: "
           "%ld\r\n\r\n%s",
           file_size, contents);

  free(full_path);
  return res;
}

long read_content_length(char *headers) {
  long len = 0;

  while (1) {

    if (strncasecmp(headers, "Content-Length:", 15) == 0) {
      headers = headers + 15;

      while (*headers == ' ') {
        headers++;
      }

      char *end;
      len = strtol(headers, &end, 10);
      break;
    }
    headers++;
  }

  return len;
}

char *build_post_resp(char *headers, char *body, char *files) {
  long content_len = read_content_length(headers);
  // printf("are we reaching here");

  // printf("body is %s", body);

  char *file_path = build_file_path(files);

  printf("file path  is %s", file_path);

  FILE *file = fopen(file_path, "w");
  long written = fwrite(body, 1, content_len, file);

  fflush(file);
  fclose(file);

  printf("bytes writtern %ld", written);

  if (written != content_len) {
    return NULL;
  }

  int len = snprintf(NULL, 0, "HTTP/1.1 201 Created\r\n\r\n");
  char *res = malloc(len + 1);
  snprintf(res, len + 1, "HTTP/1.1 201 Created\r\n\r\n");

  return res;
}