#pragma once

#include "ofMain.h"
#include "ofxSlug.h"

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;
	void exit() override;

private:
	ofxSlug fonts;
	std::vector<ofxSlug::PositionedLine> lines;
};
