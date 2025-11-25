#include "face_nn.h"
#include "lib_face_api.h"
#include "uvc_log.h"

static void *face_nn_ctx = NULL;
static FaceResult g_face_result;

int face_nn_init(const char *model_name, float threshold) {
    if (model_name == NULL) {
        LOG_ERROR("model_name is nullptr, please check the model name.\n");
        return -1;
    }
    if (threshold <= 0.0f || threshold >= 1.0f) {
        LOG_ERROR("threshold is out of range, threshold: %f.\n", threshold);
        return -1;
    }
    face_nn_ctx = face_net_init(model_name, threshold);
    if (face_nn_ctx == NULL) {
        LOG_ERROR("face_net_init failed.\n");
        return -1;
    }
    return 0;
}

int face_nn_deinit() {
    if (face_nn_ctx != NULL) {
        face_net_deinit(face_nn_ctx);
        face_nn_ctx = NULL;
    }
    return 0;
}

int face_nn_run_nv12_by_fd(int fd, int w, int h) {
    int fmt = ISP_FACE_FORMAT_YUV420SP_NV12;
    FaceResult result;
    if (face_nn_ctx == NULL) {
        LOG_ERROR("face_nn_ctx is nullptr, please check the face_nn_init.\n");
        return -1;
    }
    int ret = face_net_run(face_nn_ctx, fd, NULL, w, h, fmt, &result);
    if (ret != 0) {
        LOG_ERROR("face_net_run failed, ret: %d.\n", ret);
        return -1;
    }
    // 保存检测结果到全局变量
    g_face_result = result;
    return ret;
}

FaceResult face_nn_get_result()
{
    return g_face_result;
}
