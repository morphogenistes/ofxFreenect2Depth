#pragma once

#include "ofMain.h"

#include <libfreenect2/libfreenect2.hpp>
#include <libfreenect2/frame_listener_impl.h>
#include <libfreenect2/packet_pipeline.h>

class ofxFreenect2Depth {
public:
    ~ofxFreenect2Depth();

    bool setup();
    void update();
    void close();

    ofFloatPixels& getDepthPixels();
    ofTexture& getDepthTexture();
    bool isFrameNew() const;

protected:
    libfreenect2::Freenect2 freenect2;
    libfreenect2::Freenect2Device* device = nullptr;

    std::unique_ptr<libfreenect2::PacketPipeline> pipeline;
    std::unique_ptr<libfreenect2::SyncMultiFrameListener> listener;

    libfreenect2::FrameMap frames;

    ofFloatPixels depthPixels;
    ofPixels previewPixels;
    ofTexture depthTexture;

    bool bFrameNew = false;
};
