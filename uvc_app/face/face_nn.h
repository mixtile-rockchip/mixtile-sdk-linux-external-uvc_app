#ifndef __FACE_NN_H__
#define __FACE_NN_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "lib_face_api.h"

int face_nn_init(const char *model_name, float threshold);
int face_nn_deinit();
int face_nn_run_nv12_by_fd(int fd, int w, int h);
FaceResult face_nn_get_result();
int face_nn_get_result_count();
#ifdef __cplusplus
}
#endif
#endif
