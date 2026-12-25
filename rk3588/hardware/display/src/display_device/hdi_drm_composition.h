/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef HDI_DRM_COMPOSITION_H
#define HDI_DRM_COMPOSITION_H
#include <vector>
#include <memory>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include "drm_device.h"
#include "hdi_composer.h"
#include "hdi_device_common.h"
#include "hdi_drm_layer.h"

namespace OHOS {
namespace HDI {
namespace DISPLAY {
class AtomicReqPtr {
public:
    explicit AtomicReqPtr(drmModeAtomicReqPtr ptr) : mPtr(ptr) {}
    virtual ~AtomicReqPtr()
    {
        if (mPtr != nullptr)
            drmModeAtomicFree(mPtr);
    }
    drmModeAtomicReqPtr Get() const
    {
        return mPtr;
    }

private:
    drmModeAtomicReqPtr mPtr;
};

class HdiDrmComposition : public HdiComposition {
public:
    HdiDrmComposition(const std::shared_ptr<DrmConnector> &connector,
                                      const std::shared_ptr<DrmCrtc> &crtc,
                                      const std::shared_ptr<DrmDevice> &drmDevice);
    ~HdiDrmComposition() override;
    int32_t Init() override;
    int32_t SetLayers(std::vector<HdiLayer *> &layers, HdiLayer &clientLayer) override;
    int32_t Apply(bool modeSet) override;
    int32_t UpdateMode(std::unique_ptr<DrmModeBlock> &modeBlock);

private:
    int32_t ApplyPlane(HdiDrmLayer &layer, HdiLayer &hlayer, DrmPlane &drmPlane, drmModeAtomicReqPtr pset);
    int32_t SetSrcProperty(DrmPlane &drmPlane, drmModeAtomicReqPtr pset, int32_t bufferW, int32_t bufferH);
    int32_t SetCrtcProperty(DrmPlane &drmPlane, drmModeAtomicReqPtr pset, int32_t bufferW, int32_t bufferH);
    int32_t RemoveUnusePlane(drmModeAtomicReqPtr pset);
    int32_t FindPlaneAndApply(drmModeAtomicReqPtr pset);
    std::shared_ptr<DrmDevice> mDrmDevice;
    std::shared_ptr<DrmConnector> mConnector;
    std::shared_ptr<DrmCrtc> mCrtc;
    std::vector<std::shared_ptr<DrmPlane>> mPrimPlanes;
    std::vector<std::shared_ptr<DrmPlane>> mOverlayPlanes;
    std::vector<std::shared_ptr<DrmPlane>> mPlanes;
    struct RotatedSlot {
        BufferHandle *handle = nullptr;
        std::unique_ptr<HdiLayerBuffer> layerBuf;
        std::unique_ptr<DrmGemBuffer> gemBuf;
    };
    int32_t EnsureRotatedBuffers(int32_t panelW, int32_t panelH, int32_t pixelFormat);
    void ReleaseRotatedBuffers();
    std::vector<RotatedSlot> mRotSlots;
    int32_t mRotW = 0;
    int32_t mRotH = 0;
    int32_t mRotFmt = 0;
    uint32_t mRotIdx = 0;
};
} // OHOS
} // HDI
} // DISPLAY

#endif // HDI_DRM_COMPOSITION_H
