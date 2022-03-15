#include "camera_control.h"
#include "isp.h"
#include "param.h"
#include "uevent.h"
#include "uevent.h"
#include "uvc_control.h"
#include "uvc_log.h"
#include "uvc_video.h"
#include <getopt.h>
#include <signal.h>
#include <stdio.h>
#include <unistd.h>
#define LOG_TAG "rk_mpi_uvc"
#define UVC_VERSION "SDK V2.01"
enum { LOG_ERROR, LOG_WARN, LOG_INFO, LOG_DEBUG };
int rkuvc_log_level = LOG_DEBUG;
char *rkuvc_ini_path_ = NULL;
char *rkuvc_iq_file_path_ = NULL;
static const char short_options[] = "c:a:l:";
static const struct option long_options[] = {
    {"config", required_argument, NULL, 'c'},
    {"aiq_file", no_argument, NULL, 'a'},
    {"log_level", no_argument, NULL, 'l'},
    {"help", no_argument, NULL, 'h'},
    {0, 0, 0, 0}};

static void usage_tip(FILE *fp, int argc, char **argv) {
  fprintf(fp, "Usage: %s [options]\n"
              "Version %s\n"
              "Options:\n"
              "-c | --config      rkuvc ini file, default is "
              "/userdata/rkuvc.ini, need to be writable\n"
              "-a | --aiq_file    aiq file dir path, default is /etc/iqfiles\n"
              "-l | --log_level   log_level [0/1/2/3], default is 2\n"
              "-h | --help        for help \n\n"
              "\n",
          argv[0], "V1.0");
}

void rkuvc_get_opt(int argc, char *argv[]) {
  for (;;) {
    int idx;
    int c;
    c = getopt_long(argc, argv, short_options, long_options, &idx);
    if (-1 == c)
      break;
    switch (c) {
    case 0: /* getopt_long() flag */
      break;
    case 'c':
      rkuvc_ini_path_ = optarg;
      break;
    case 'a':
      rkuvc_iq_file_path_ = optarg;
      break;
    case 'l':
      rkuvc_log_level = atoi(optarg);
      break;
    case 'h':
      usage_tip(stdout, argc, argv);
      exit(EXIT_SUCCESS);
    default:
      usage_tip(stderr, argc, argv);
      exit(EXIT_FAILURE);
    }
  }
}
void sigterm_handler(int sig) {
  LOG_INFO("signal %d\n", sig);
  app_quit = sig;
}

int main(int argc, char *argv[]) {
  int fd;
  int ret;
  unsigned int handle;
  char *buffer;
  int handle_fd;
  size_t size;
  int i = 0;
  int width, height;
  int y, uv;
  int extra_cnt = 0;
  uint32_t flags = 0;
  int media_set = 0;
  rk_mpi_uvc_log_level = LOG_LEVEL_INFO;
  app_quit = 0;
  signal(SIGQUIT, sigterm_handler);
  signal(SIGTERM, sigterm_handler);
  char *log_level = getenv("rk_mpi_uvc_log_level");
  if (log_level) {
    LOG_INFO("rk_mpi_uvc_log_level=%d", atoi(log_level));
    rk_mpi_uvc_log_level = atoi(log_level);
  }
  LOG_INFO("VERSION:%s %s %s \n", UVC_VERSION, __DATE__, __TIME__);
  rkuvc_get_opt(argc, argv);
  LOG_INFO("rkuvc_ini_path_ is %s, rkuvc_iq_file_path_ is %s, rkuvc_log_level "
           "is %d\n",
           rkuvc_ini_path_, rkuvc_iq_file_path_, rkuvc_log_level);
  rk_param_init(rkuvc_ini_path_);
  camera_control_init();

  if (rk_param_get_int("video.source:enable_npu", 0))
    rkuvc_rockiva_init();

  uvc_control_start_setcallback(camera_control_start);
  uvc_control_stop_setcallback(camera_control_stop);
  // uevent_monitor_run(UVC_CONTROL_CAMERA);
  uvc_control_run(UVC_CONTROL_CAMERA);
  while (1) {
    if (0 == uvc_control_loop())
      break;
    usleep(100000);
  }
  uvc_video_id_exit_all();
  camera_control_deinit();
  if (rk_param_get_int("video.source:enable_npu", 0))
    rkuvc_rockiva_deinit();
  rk_param_deinit();
  LOG_INFO("uvc_app exit.\n");
  return 0;
}
