#include "ofApp.h"
#include "ofMain.h"
int main() {
    ofGLFWWindowSettings settings;
    settings.setGLVersion(4, 1);
    settings.setSize(1000, 1000);
    settings.resizable = true;
    ofCreateWindow(settings);
    ofSetWindowTitle("ofxSlug — Letter from the Publisher");
    ofRunApp(std::make_shared<ofApp>());
    ofRunMainLoop();
}
