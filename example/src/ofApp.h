#pragma once

#include "ofMain.h"
#include "ofxSlug.h"

class ofApp : public ofBaseApp {
public:
	void setup() override;
	void draw() override;
	void keyPressed(int key) override;
	void exit() override;

private:
	ofxSlug fonts;
	bool debug = false;
	float columnVariationSpeed = 1.f;
	float uiscale = 1;

	ofAlignHorz alignment() const;
	float width(float speed, float phase = 0) const;
	void insertion(float x, float y, float w = 100);
	void id(int n, float x, float y);
	void guides(float x, float y, float w, const ofRectangle &bounds, int alpha = 16);
};
