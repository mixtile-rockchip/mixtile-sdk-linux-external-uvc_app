#include "camera_control.h"
#include "uvc_control.h"
#include "uvc_log.h"
#include "uvc_video.h"
#include <signal.h>
#include <stdio.h>
#include <unistd.h>

#include "uevent.h"
#define LOG_TAG "rk_mpi_uvc"
#define UVC_VERSION "SDK V2.00"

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

  char *log_level = getenv("rk_mpi_uvc_log_level");
  if (log_level) {
    LOG_INFO("rk_mpi_uvc_log_level=%d", atoi(log_level));
    rk_mpi_uvc_log_level = atoi(log_level);
  }
  LOG_INFO("VERSION:%s %s %s \n", UVC_VERSION, __DATE__, __TIME__);

  signal(SIGQUIT, sigterm_handler);
  signal(SIGTERM, sigterm_handler);
  camera_control_init();
  uvc_control_start_setcallback(camera_control_start);
  uvc_control_stop_setcallback(camera_control_deinit);
  // uevent_monitor_run(UVC_CONTROL_CAMERA);
  uvc_control_run(UVC_CONTROL_CAMERA);
  while (1) {
    if (0 == uvc_control_loop())
      break;
    usleep(100000);
  }
  uvc_video_id_exit_all();
  camera_control_deinit();
  LOG_INFO("uvc_app exit.\n");
  return 0;
}
