#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){
	ofSetWindowPosition(10, 40);
	screenWidth = ofGetWidth();
	screenHeiht = ofGetHeight();
	ofSetFrameRate((int)fps);
	ofSetVerticalSync(true);
	delta = 1.0f / fps;

	float fboWidth = 1080;
	float fboHeight = 1920;
	fbo.allocate(fboWidth, fboHeight, GL_RGB, 4);
	
	fbo.begin();
	ofClear(255);
	fbo.end();

	recorder.setup(true, false, glm::vec2(fboWidth, fboHeight));
	recorder.setOverWrite(true);
	recorder.setVideoCodec("h264_nvenc");
	recorder.setBitRate(50000);
	recorder.setFps(fps);
	vector<string> additionalArgs = {
		"-rc", "cbr",
		"-minrate", "50M",
		"-maxrate", "50M",
		"-profile:v", "high",
		"-pix_fmt", "yuv420p"
	};
	recorder.setAdditionalOutputArguments(additionalArgs);

	scene.setup(now, fboWidth, fboHeight);
}

//--------------------------------------------------------------
void ofApp::update(){
	now += delta;
	scene.update(now);
}

//--------------------------------------------------------------
void ofApp::draw(){
	fbo.begin();
	if(bClearFbo)ofClear(255);
	scene.draw();
	fbo.end();

	if (recorder.isRecording()) {
		if (bRecording) {
			fbo.readToPixels(pixels);
			recorder.addFrame(pixels);
		}
	}
	if (!bRecording)fbo.draw(0, 0, screenWidth, screenHeiht);

	ofPushStyle();
	if (recorder.isPaused() && recorder.isRecording()) {
		ofSetColor(ofColor::yellow);
	}
	else if (recorder.isRecording()) {
		ofSetColor(ofColor::red);
	}
	else {
		ofSetColor(ofColor::green);
	}
	ofDrawCircle(glm::vec2(20, 15), 5);
	ofSetColor(ofColor::green);
	ofDrawBitmapStringHighlight("Press (s) to toggle video record.", 40, 20);
	ofPopStyle();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){
	if (key == 's') {
		if (!bRecording) {
			bRecording = true;
			string today = ofxAppHelper::getToday();
			string timestamp = ofxAppHelper::getTime();
			recorder.setOutputPath(ofToDataPath("record/MotionGraphics_" + today + "_" + timestamp + ".mov", true));
			recorder.startCustomRecord();
		}
		else {
			recorder.stop();
			bRecording = false;
		}
	}
	scene.keyPressed(key);
}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
