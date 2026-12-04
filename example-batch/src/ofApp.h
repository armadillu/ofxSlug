#pragma once

#include "ofMain.h"
#include "ofxSlug.h"

class ofApp : public ofBaseApp {
public:
	void setup();
	void draw();
	void exit();

private:
	ofxSlug fonts;
	std::vector<ofxSlug::PositionedLine> lines;
};
