/*
 * Copyright (C) 2019 Rockchip Electronics Co., Ltd.
 *
 * This software is available to you under a choice of one of two
 * licenses.  You may choose to be licensed under the terms of the GNU
 * General Public License (GPL), available from the file
 * COPYING in the main directory of this source tree, or the
 * OpenIB.org BSD license below:
 *
 *     Redistribution and use in source and binary forms, with or
 *     without modification, are permitted provided that the following
 *     conditions are met:
 *
 *      - Redistributions of source code must retain the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer.
 *
 *      - Redistributions in binary form must reproduce the above
 *        copyright notice, this list of conditions and the following
 *        disclaimer in the documentation and/or other materials
 *        provided with the distribution.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
 * NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS
 * BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
 * ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 */
#include "nn_process.h"
#include "uvc_mpi_config.h"
#include "uvc_mpi_vi.h"
#include "uvc_mpi_vpss.h"

#include "uvc_log.h"
#include <cstring>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "rk_common.h"
#include "rk_mpi_mb.h"
#include "rk_mpi_sys.h"
#include <sys/prctl.h>
#include <thread>

typedef struct _NN_DEBUG_FILE_INFO {
  int debugCnt;
  FILE *pDebugFile;
} NNDegbuFileInfo;

typedef struct _NN_PROCESS_CTX {
  UVC_MPI_CFG *mUvcCfg;
  UVC_VI_CHN_CTX_S viChnCtx;
  UVC_VPSS_CHN_CTX_S vpssChnCtx;
  NNDegbuFileInfo mDebug;
} NNProcessCtx;

extern "C" int nn_process_release_frame(void *frame) {
  MB_BLK blk = (MB_BLK)frame;

  if (blk)
    RK_MPI_MB_ReleaseMB(blk);
  return 0;
}

NNProcessCtx *getNNProcessCtx(void *ctx) {
  return reinterpret_cast<NNProcessCtx *>(ctx);
}

int NNProcess::initialize() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);

  return 0;
}

int NNProcess::deinitialize() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);

  if (ctx)
    free(ctx);

  return 0;
}

NNProcess::NNProcess() : mCtx(NULL) {
  NNProcessCtx *ctx = (NNProcessCtx *)calloc(sizeof(NNProcessCtx), 1);
  mCtx = reinterpret_cast<void *>(ctx);

  initialize();
}

NNProcess::~NNProcess() { deinitialize(); }

int NNProcess::configVi() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);
  uvc_vi_config(ctx->mUvcCfg, MPI_VI_CHANNEL_TYPE_NN);
  ctx->viChnCtx = uvc_get_vi_chn_ctx(*ctx->mUvcCfg, MPI_VI_CHANNEL_TYPE_NN);

  return 0;
}

int NNProcess::configVpss() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);
  uvc_vpss_config(ctx->mUvcCfg, MPI_VPSS_CHANNEL_TYPE_NN);
  ctx->vpssChnCtx =
      uvc_get_vpss_chn_ctx(*ctx->mUvcCfg, MPI_VPSS_CHANNEL_TYPE_NN);

  return 0;
}

int NNProcess::startVi() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);
  uvc_vi_start(*ctx->mUvcCfg, MPI_VI_CHANNEL_TYPE_NN);

  return 0;
}

int NNProcess::stopVi() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);
  uvc_vi_stop(*ctx->mUvcCfg, MPI_VI_CHANNEL_TYPE_NN);

  return 0;
}

int NNProcess::startVpss() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);
  uvc_vpss_start(*ctx->mUvcCfg, MPI_VPSS_CHANNEL_TYPE_NN);

  return 0;
}

int NNProcess::stopVpss() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);
  uvc_vpss_stop(*ctx->mUvcCfg, MPI_VPSS_CHANNEL_TYPE_NN);

  return 0;
}

int NNProcess::bindViVpss() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);
  int ret;
  MPP_CHN_S mSrcChn;
  MPP_CHN_S mDestChn;

  mSrcChn.enModId = RK_ID_VI;
  mSrcChn.s32DevId = ctx->viChnCtx.devId;
  mSrcChn.s32ChnId = ctx->viChnCtx.channelId;
  mDestChn.enModId = RK_ID_VPSS;
  mDestChn.s32DevId = ctx->vpssChnCtx.group;
  mDestChn.s32ChnId = ctx->vpssChnCtx.channelId;
  ret = RK_MPI_SYS_Bind(&mSrcChn, &mDestChn);

  return ret;
}

int NNProcess::unBindViVpss() {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);
  int ret;
  MPP_CHN_S mSrcChn;
  MPP_CHN_S mDestChn;

  mSrcChn.enModId = RK_ID_VI;
  mSrcChn.s32DevId = ctx->viChnCtx.devId;
  mSrcChn.s32ChnId = ctx->viChnCtx.channelId;
  mDestChn.enModId = RK_ID_VPSS;
  mDestChn.s32DevId = ctx->vpssChnCtx.group;
  mDestChn.s32ChnId = ctx->vpssChnCtx.channelId;
  ret = RK_MPI_SYS_UnBind(&mSrcChn, &mDestChn);

  return ret;
}

int NNProcess::configProcess(UVC_MPI_CFG *uvcCfg) {
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);

  ctx->mUvcCfg = uvcCfg;
  configVi();
  configVpss();

  return 0;
}

int NNProcess::startProcess() {
  startVi();
  startVpss();
  bindViVpss();

  return 0;
}

int NNProcess::stopProcess() {
  unBindViVpss();
  startVi();
  startVpss();

  return 0;
}

int NNProcess::doProcess() {
  RK_S32 s32Ret;
  VIDEO_FRAME_INFO_S videoFrame;
  RK_VOID *data;
  // for debug
  RK_U64 size;
  NNProcessCtx *ctx = getNNProcessCtx(mCtx);

  s32Ret = RK_MPI_VPSS_GetChnFrame(ctx->vpssChnCtx.group,
                                   ctx->vpssChnCtx.channelId, &videoFrame, 0);
  if (s32Ret == RK_SUCCESS) {
    data =
        RK_MPI_MB_Handle2VirAddr(videoFrame.stVFrame.pMbBlk); // for debug file
    size = RK_MPI_MB_GetSize(videoFrame.stVFrame.pMbBlk);
    RK_MPI_SYS_MmzFlushCache(videoFrame.stVFrame.pMbBlk, RK_TRUE);

    // for debug file
    if (ctx->mDebug.debugCnt < 10) {
      if (!ctx->mDebug.pDebugFile) {
        ctx->mDebug.pDebugFile = fopen("/tmp/nn.rgb888", "w+b");
        LOG_INFO("open nn debug file\n");
      }
      if (ctx->mDebug.pDebugFile) {
        fwrite(data, 1, size, ctx->mDebug.pDebugFile);
        ctx->mDebug.debugCnt++;
        if (ctx->mDebug.debugCnt >= 10) {
          LOG_INFO("close nn debug file\n");
          fflush(ctx->mDebug.pDebugFile);
          fclose(ctx->mDebug.pDebugFile);
          ctx->mDebug.pDebugFile = NULL;
        }
      }
    }
    RK_MPI_VPSS_ReleaseChnFrame(ctx->vpssChnCtx.group,
                                ctx->vpssChnCtx.channelId, &videoFrame);
  }

  return 0;
}
