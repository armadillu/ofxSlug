#include "ofApp.h"
#include "ofxTimeMeasurements.h"
#include <algorithm>
#include <cmath>

namespace {
constexpr float pageW = 1296, pageH = 1580;
constexpr float columnTop = 502, columnWidth = 270, rightColumnX = 940;
constexpr float closingIndent = 19, closingGap = 24, signatureGap = 10;
constexpr float publisherGap = 5, noteGap = 45;
}

void ofApp::setup() {
    ofSetVerticalSync(true);
    ofEnableAlphaBlending();
    TIME_SAMPLE_ENABLE();
    TIME_SAMPLE_SET_AVERAGE_RATE(0.1);
    TIME_SAMPLE_SET_DRAW_LOCATION(TIME_SAMPLE_DRAW_LOC_BOTTOM_RIGHT);
    TIME_SAMPLE_SET_PRECISION(3);
    if (auto* window = dynamic_cast<ofAppGLFWWindow*>(ofGetWindowPtr())) {
        TIME_SAMPLE_GET_INSTANCE()->setUiScale(window->getPixelScreenCoordScale());
    }
    fonts.setup();
    fonts.setLineHeightMult(22.2f / (21.f * 1.2f));
    // These fonts ship with macOS. Substitute compatible TTFs on other systems.
    fonts.addFont("regular", "/System/Library/Fonts/Supplemental/Times New Roman.ttf");
    fonts.addFont("bold", "/System/Library/Fonts/Supplemental/Times New Roman Bold.ttf");
    fonts.addFont("italic", "/System/Library/Fonts/Supplemental/Times New Roman Italic.ttf");
    body = ofxSlug::Style("regular", 21, ofColor(48));
    italic = ofxSlug::Style("italic", 21, ofColor(48));
    title = ofxSlug::Style("regular", 80, ofColor(20));
    author = ofxSlug::Style("bold", 27, ofColor(20));
    footer = ofxSlug::Style("regular", 16, ofColor(55));
    portrait.load("portrait.png");
    signature.load("signature.png");
    camera.setup();
    camera.joy.autoSelect = true; // Move a stick or press a button to choose a controller.
    camera.setFov(60);
    camera.setNearClip(0.001f);
    camera.setFarClip(100000.f);
	camera.joy.lookLerp = 0.04;
	camera.joy.lookSpeed = 40;
	camera.joy.moveLerp = 0.04;
	camera.joy.moveSpeed = 250;

    fitCamera();
}

void ofApp::fitCamera() {
    camera.stop();
    camera.clearOrbitInteraction();
    const float aspect = std::max(0.01f, float(ofGetWidth()) / std::max(1, ofGetHeight()));
    const float halfHeight = std::max(pageH * 0.5f, pageW * 0.5f / aspect);
    const float distance = halfHeight * 1.08f / std::tan(glm::radians(camera.getFov() * 0.5f));
    camera.setTarget(glm::vec3(0));
    camera.setPosition(0, 0, distance);
    camera.lookAt(glm::vec3(0));
}
void ofApp::update() {
    camera.update(ofGetLastFrameTime());
}
void ofApp::draw() {

	
    ofBackground(63);
    TSGL_START("Page GPU");
    TS_START("Page CPU");
    camera.begin();
    ofPushMatrix();
    // Page coordinates have their origin at the top left; world Y points up.
    ofScale(1, -1, 1);
    ofTranslate(-pageW * 0.5f, -pageH * 0.5f);
    ofSetColor(255); ofDrawRectangle(0, 0, pageW, pageH);
    fonts.draw("David Bunnell", author, 266, 44);
    fonts.draw("Letter from the Publisher", title, 164, 137);
    // Camera projection flips OF's image texture convention; reverse the
    // image quad while leaving the page's text coordinates unchanged.
    ofSetColor(255); portrait.draw(71, 511 + 386, 264, -386);
    // Each column is a continuous text block: ofxSlug computes the line breaks.
    fonts.drawColumn("Dear Reader,\n\tWelcome to Macworld and to a new dimension in personal computing.\n"
        "\tIdeally, computer technology should serve the practical and intellectual needs of people. "
        "The Macintosh takes a major step toward that goal. It is an intriguingly elegant machine to which users become attached almost from the moment they switch it on. "
        "The Mac reflects the people-oriented perspective of the individuals who created it, and it will have a revolutionary impact on the industry in terms of both hardware and software design.\n"
        "\tNot since the introduction of the IBM Personal Computer (and the Apple II before it) has the personal computing scene been so strongly stimulated by a new computer. "
        "Before long, there will be thousands of Mac programs and hundreds of peripherals as well as books, training programs, user groups, and even Mac trade shows.",
        body, 361, 502, 270);
    fonts.drawColumn("\tWe believe that the only way to provide you with the high-quality publication you deserve as a participant in the Mac revolution is to participate fully ourselves. "
        "For the staff of Macworld, this is an opportunity to explore the uncharted potential of the Mac, to share our expertise with Mac users, and to join what surely will be a huge Mac support industry.\n"
        "\tMacworld, the magazine for Macintosh users, will be your guide through the world of Macintosh computing. "
        "We are an autonomous part of the world's largest group of computer publications, including 32 personal computer magazines around the world. "
        "As such, we are independent of Apple Computer and have absolute freedom to report both the good and the bad experiences of Mac users. "
        "We'll tell you when products don't work as advertised as well as when they do, and we'll keep you up to date on the latest developments in Macintosh technology and applications.",
        body, 653, 502, 270);
    const auto letterBounds = fonts.drawColumn("\tIn fulfilling this assignment, we need your help. As much as possible we want Macworld to be a reader-interactive magazine. "
        "Not only will we be providing you with hands-on tips, product reviews, profiles, and other informative features, we'll also invite you to participate in Mac polls, telecommunication conferences, and other special events. "
        "We welcome your letters even when you blast us for something we said or how we said it.\n"
        "\tThe bottom line is that we are producing this magazine because we believe in it. Thus, if we get lots of letters from you, we'll know we're doing our job, and that can only spur us on to serve Mac users better.",
        body, rightColumnX, columnTop, columnWidth);

    // drawColumn returns a line box in page coordinates. Each following item
    // starts after the preceding box, so edits and reflow move the closing too.
    const float closingX = rightColumnX + closingIndent;
    const auto closingBounds = fonts.drawColumn("Sincerely,", body, closingX,
        letterBounds.getBottom() + closingGap + body.fontSize, columnWidth - closingIndent);
    const float signatureX = rightColumnX - 3;
    const float signatureY = closingBounds.getBottom() + signatureGap;
    const float signatureWidth = 268;
    const float signatureHeight = signature.isAllocated()
        ? signatureWidth * signature.getHeight() / signature.getWidth() : 54;
    ofSetColor(255);
    signature.draw(signatureX, signatureY + signatureHeight, signatureWidth, -signatureHeight);
    const float signatureBottom = signatureY + signatureHeight;
    const auto publisherBounds = fonts.drawColumn("Publisher", body, closingX,
        signatureBottom + publisherGap + body.fontSize, columnWidth - closingIndent);
    fonts.drawColumn("Letters should be mailed to Letters, Macworld, 555 De Haro St., San Francisco, CA 94107, or electronically to CompuServe 74055, 415 or The Source STE908.",
        italic, signatureX, publisherBounds.getBottom() + noteGap + italic.fontSize, signatureWidth);
    fonts.draw("Macworld     13", footer, 899, 1536);
    ofPopMatrix();
    camera.end();
    TS_STOP("Page CPU");
    TSGL_STOP("Page GPU");
    camera.drawDebug(15,50);
    if (showHelp) {
        ofDrawBitmapStringHighlight("Mouse: orbit / pan / zoom | Joystick: fly | 0: fit | J: joystick | H: help | M/T: timings", 15, 23);
    }
}
void ofApp::keyPressed(int key) {
    if (key == 'm' || key == 'M') TIME_SAMPLE_SET_ENABLED(!TIME_SAMPLE_GET_ENABLED());
    if (key == '0') fitCamera();
    if (key == 'j' || key == 'J') camera.joy.debug = !camera.joy.debug;
    if (key == 'h' || key == 'H') showHelp = !showHelp;
}
void ofApp::exit() { camera.stop(); fonts.clear(); }
