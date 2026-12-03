#include "ofApp.h"
#include <cmath>

void ofApp::setup() {
	ofBackground(19, 25, 35);
	ofEnableAlphaBlending();
	fonts.setup();
	if (!fonts.addFont("mono", "SourceCodePro-Regular.ttf")) {
		ofExit(1);
		return;
	}

	// Each entry has an x position, a baseline y, and measured glyphs.
	// All styles use "mono", so their glyphs share the same atlas.
	lines = {
		{48, 80, fonts.parseText("ofxSlug batch drawing", {"mono", 32, ofColor::white})},
		{48, 116, fonts.parseText("One font atlas, one text draw call", {"mono", 18, ofColor(183, 197, 216)})},
		{48, 212, fonts.parseText("A fixed baseline", {"mono", 28, ofColor(116, 218, 228)})},
		{374, 256, fonts.parseText("A second origin", {"mono", 22, ofColor(169, 209, 147)})},
		{48, 336, fonts.parseText("An animated x position", {"mono", 24, ofColor(251, 195, 115)})},
	};
}

void ofApp::draw() {
	if (lines.empty()) return;

	// Move one line while reusing the glyph advances measured in setup().
	lines.back().x = 48 + 110 * (1 + std::sin(ofGetElapsedTimef()));
	fonts.drawPositionedLines(lines);
}

void ofApp::exit() {
	fonts.clear();
}
