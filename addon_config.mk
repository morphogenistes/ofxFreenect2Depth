meta:
  ADDON_NAME = ofxFreenect2Depth

osx:
  ADDON_INCLUDES += libs/libfreenect2/include
  ADDON_INCLUDES += libs/libusb/include

  ADDON_LIBS += libs/libfreenect2/lib/osx/libfreenect2.a
  ADDON_LIBS += libs/libusb/lib/osx/libusb-1.0-universal.a

#   ADDON_LIBS += /opt/homebrew/opt/libusb/lib/libusb-1.0.a
#   ADDON_LIBS += /opt/homebrew/opt/jpeg-turbo/lib/libturbojpeg.a

  ADDON_FRAMEWORKS += OpenGL
  ADDON_FRAMEWORKS += OpenCL
  ADDON_FRAMEWORKS += CoreVideo
  ADDON_FRAMEWORKS += CoreMedia
  ADDON_FRAMEWORKS += VideoToolbox
  ADDON_FRAMEWORKS += IOKit
