#include "ofApp.h"
#include "ofMain.h"

int main() {
    ofGLFWWindowSettings settings;
    settings.setGLVersion(3, 3);
    settings.setSize(1900, 1400);
    ofCreateWindow(settings);
	ofSetWindowTitle("ofxSlug Example");
    ofRunApp(std::make_shared<ofApp>());
    ofRunMainLoop();
}
