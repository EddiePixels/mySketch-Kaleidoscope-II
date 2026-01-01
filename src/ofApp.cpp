#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {
	ofSetBackgroundAuto(false);
	c.setHsb(255, 255, 255, 255);
	symmetry = 6;
	angle = 360 / symmetry;
	gui.setup();
	gui.add(sw.set("Stroke Weight", 5, 1, 40));
	gui.add(alpha.set("Alpha", 150, 0, 255));
	gui.add(hu.set("Hue", 0, 0, 255));
}

//--------------------------------------------------------------
void ofApp::update() {
}

//--------------------------------------------------------------
void ofApp::draw() {
	
	if (clearScreen) {
		ofSetColor(0, 0, 0);
		ofDrawRectangle(0, 0, ofGetWidth(), ofGetHeight());
		clearScreen = false;
	}
	gui.draw();
	
	if (huNoise){
		hu = ofNoise(mx, my) * 255;
		xoff += 0.1;
	}
	c.setHsb(hu, 255, 255, alpha);
	ofSetColor(c);
	
	ofTranslate(ofGetWidth() / 2, ofGetHeight() / 2);
	pmx = ofGetPreviousMouseX() - ofGetWidth() / 2;
	pmy = ofGetPreviousMouseY() - ofGetHeight() / 2;
	if (ofGetMousePressed()) {
		mx = ofGetMouseX() - ofGetWidth() / 2;
		my = ofGetMouseY() - ofGetHeight() / 2;
		if (mx >= -ofGetWidth() / 2 && mx <= ofGetWidth() / 2 && my >= -ofGetHeight() / 2 && my <= ofGetHeight() / 2) {
			d = glm::distance(glm::vec2(mx, my), glm::vec2(pmx, pmy));
			lw = ofMap(d, 0, 20, 20, 1);

			for (int i = 0; i < symmetry; i++) {
				ofRotateDeg(angle);
				ofSetLineWidth(sw);

				if (circleMode)
					ofDrawCircle(mx, my, sw);
				else
					ofDrawLine(mx, my, pmx, pmy);

				ofPushMatrix();
				ofScale(-1, 1);
				if (circleMode)
					ofDrawCircle(mx, my, sw);
				else
					ofDrawLine(mx, my, pmx, pmy);
					
				ofPopMatrix();
			}
		}
	}
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key) {
	if (key == 'c' || key == 'C') {
		clearScreen = true;
	}
	if (key == 'm' || key == 'M') {
		circleMode = !circleMode;
	}
	if (key == 'h' || key == 'H') {
		huNoise = !huNoise;
	}
}

//--------------------------------------------------------------
// void ofApp::exit(){

// }

//--------------------------------------------------------------
// void ofApp::keyReleased(int key){

// }

// //--------------------------------------------------------------
// void ofApp::mouseMoved(int x, int y ){

// }

// //--------------------------------------------------------------
// void ofApp::mouseDragged(int x, int y, int button){

// }

// //--------------------------------------------------------------
// void ofApp::mousePressed(int x, int y, int button){

// }

// //--------------------------------------------------------------
// void ofApp::mouseReleased(int x, int y, int button){

// }

// //--------------------------------------------------------------
// void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY){

// }

// //--------------------------------------------------------------
// void ofApp::mouseEntered(int x, int y){

// }

// //--------------------------------------------------------------
// void ofApp::mouseExited(int x, int y){

// }

// //--------------------------------------------------------------
// void ofApp::windowResized(int w, int h){

// }

// //--------------------------------------------------------------
// void ofApp::gotMessage(ofMessage msg){

// }

// //--------------------------------------------------------------
// void ofApp::dragEvent(ofDragInfo dragInfo){

// }
