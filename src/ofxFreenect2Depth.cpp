#include "ofxFreenect2Depth.h"

ofxFreenect2Depth::~ofxFreenect2Depth() {
    close();
}

bool ofxFreenect2Depth::setup() {

    if (freenect2.enumerateDevices() == 0) {
        ofLogError() << "No Kinect v2 detected";
        return false;
    }

    pipeline = std::make_unique<libfreenect2::CpuPacketPipeline>();

    std::string serial = freenect2.getDefaultDeviceSerialNumber();

    device = freenect2.openDevice(
        serial,
        pipeline.get()
    );

    if (!device) {
        ofLogError() << "Could not open Kinect";
        return false;
    }

    listener = std::make_unique<libfreenect2::SyncMultiFrameListener>(
      libfreenect2::Frame::Depth
    );

    device->setIrAndDepthFrameListener(
        listener.get()
    );

    device->start();

    depthPixels.allocate(512, 424, 1);
    previewPixels.allocate(512, 424, 1);
    depthTexture.allocate(previewPixels);

    return true;
}

void ofxFreenect2Depth::update() {

    bFrameNew = false;

    if (!listener->waitForNewFrame(
        frames,
        1
    )) {
        return;
    }

    auto *depth =
        frames[libfreenect2::Frame::Depth];

    memcpy(
        depthPixels.getData(),
        depth->data,
        depth->width * depth->height * sizeof(float)
    );

    // convert float pixels to 8 bit for texture display

    float nearMm = 500;
    float farMm = 4500;

    for (int i = 0; i < 512 * 424; i++) {
        float d = depthPixels[i];

        float normalized = ofMap(
            d,
            nearMm,
            farMm,
            0,
            255,
            true
        );

        previewPixels[i] = normalized;
    }  

    depthTexture.loadData(
        previewPixels
    );

    listener->release(frames);

    bFrameNew = true;
}

void ofxFreenect2Depth::close() {

    if(device){
        device->stop();
        device->close();
        device = nullptr;
    }
}

ofFloatPixels&
ofxFreenect2Depth::getDepthPixels() {
    return depthPixels;
}

ofTexture&
ofxFreenect2Depth::getDepthTexture() {
    return depthTexture;
}

bool
ofxFreenect2Depth::isFrameNew() const {
    return bFrameNew;
}
