#pragma once
#include "ofMain.h"
#include "ofxSlug.h"
#include "ofxSoftCamera.h"

class ofApp : public ofBaseApp {
public:
    void setup() override;
    void draw() override;
    void update() override;
    void exit() override;
    void keyPressed(int key) override;
private:
    void fitCamera();
    ofxSlug fonts;
    ofxSoftCamera camera;
    ofImage portrait, signature;
    ofxSlug::Style body, italic, title, author, footer;
    bool showHelp = true;

};
