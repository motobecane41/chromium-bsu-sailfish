PKGS = gio-2.0 sdl2 libpng freetype2 fontconfig
CPPFLAGS = -Igl4es/include -Isrc $(shell pkg-config --cflags $(PKGS)) -DUSE_SDL -DIMAGE_SDL=1 -DPACKAGE=\"chromium-bsu\" -DVERSION=\"0.9.16.1\" -DPACKAGE_STRING=VERSION -DGL_GLEXT_PROTOTYPES
CXXFLAGS = -O2 -std=gnu++11
SOURCES = $(filter-out src/MainGLUT.cpp src/AudioOpenAL.cpp src/AudioSDLMixer.cpp src/TextFTGL.cpp src/TextGLC.cpp,$(wildcard src/*.cpp))
chromium-bsu: $(SOURCES:.cpp=.o) gl4es/lib/libGL.a
	$(CXX) -o $@ $^ $(shell pkg-config --libs $(PKGS)) -ldl -lm -pthread

tests/phone.o: src/MainSDL.cpp tests/phone.inc tests/frame.inc
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -DSAILFISH_SMOKE -c $< -o $@
tests/phone: tests/phone.o $(filter-out src/MainSDL.o,$(SOURCES:.cpp=.o)) gl4es/lib/libGL.a
	$(CXX) -o $@ $^ $(shell pkg-config --libs $(PKGS)) -ldl -lm -pthread

src/MainSDL_Event.o: src/Controls.h src/arcade.h
