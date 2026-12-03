#include "ofApp.h"

int main() {
	ofGLFWWindowSettings settings;
	settings.setGLVersion(3, 3);
	settings.setSize(760, 400);
	ofCreateWindow(settings);
	ofSetWindowTitle("ofxSlug Batch Example");
	ofRunApp(std::make_shared<ofApp>());
	ofRunMainLoop();
}
