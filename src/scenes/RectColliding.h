#pragma once
#include "ofxMotion2D.h"

class RectColliding : public ofThread {
private:
	int rowMaxSize = 28;
	int colMaxSize = 62;

	float width = 10;
	float height = 10;

	static const int motionMaxSize = 1736;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 posInit[motionMaxSize];
	ofRectangle rectMoveArea;

	ofColor colorNone = ofColor(54, 99, 255);
	ofColor colorBorder = ofColor(166, 186, 255);
	ofColor colorMove = ofColor(255);

	float velocity = 0.3;
	int counter = 0;

public:
	~RectColliding(){
		waitForThread();
		stopThread();
	}

	void setup(float now, float fboWidth, float fboHeight) {
		rectMoveArea.set(-50, -50, fboWidth + 50, fboHeight + 50);

		for (int c = 0; c < colMaxSize; c++) {
			for (int r = 0; r < rowMaxSize; r++) {
				int row = 20 * r + 18;
				int col = 20 * c + 16;
				int index = r + (c * rowMaxSize);
				posInit[index] = glm::vec2(row, col);
			}
		}

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLiner());
			motions[i].setMotionColorPtr(new ColorGradation());
			motions[i].setup(now, ofxMotion2D::RECT, posInit[i], glm::vec2(1.0, 1.0), width, height, 0, colorNone, ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(0.0);
		}

		startThread();
	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);
		}
	}

	//--------------------------------------------------------------
	void draw() {
		ofPushStyle();
		ofSetColor(colorNone);
		ofDrawRectangle(rectMoveArea);
		ofPopStyle();

		ofPushStyle();
		ofSetRectMode(OF_RECTMODE_CENTER);
		for (int i = 0; i < motionMaxSize; i++) {
			ofSetColor(colorBorder);
			ofNoFill();
			ofDrawRectangle(posInit[i], width, height);
		}
		ofPopStyle();
		
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {

	}

	//--------------------------------------------------------------
	void startMove(int i, int xDirMin, int xDirMax, int yDirMin, int yDirMax) {
		float maxRange = 15;
		float x = ofRandom(xDirMin, xDirMax) * maxRange;
		float y = ofRandom(yDirMin, yDirMax) * maxRange;
		motions[i].getMotionTransform()->startMoveLiner(glm::vec2(x, y), velocity, 0.0, ofxeasing::linear::easeNone);
		motions[i].getMotionColor()->startColorGradation(colorMove, velocity, ofxeasing::sine::easeIn);
	}

	//--------------------------------------------------------------
	void threadedFunction() {
		while (isThreadRunning()) {
			for (int i = 0; i < motionMaxSize; i++) {
				if (motions[i].getMotionTransform()->getState() == MotionTransform2D::DONE && motions[i].getPos() != posInit[i]) {
					motions[i].getMotionTransform()->startMoveLiner(motions[i].getMotionTransform()->getPos(), posInit[i], velocity, 0.0, ofxeasing::linear::easeNone);
					motions[i].getMotionColor()->startColorGradation(colorNone, velocity, ofxeasing::sine::easeOut);
				}

				for (int k = 0; k < motionMaxSize; k++) {
					if (i == k) continue;
					if (motions[k].collision(motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_LEFT))) {
						startMove(i, 0, 1, -1, 0);
						break;
					}
					else if (motions[k].collision(motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_RIGHT))) {
						startMove(i, -1, 0, -1, 0);
						break;
					}
					else if (motions[k].collision(motions[i].getPoint(ofxMotion2D::POINT_TOP_RIGHT))) {
						startMove(i, -1, 0, 0, 1);
						break;
					}
					else if (motions[k].collision(motions[i].getPoint(ofxMotion2D::POINT_TOP_LEFT))) {
						startMove(i, 0, 1, 0, 1);
						break;
					}
				}
			}

			counter++;
			counter %= 10;
			if (counter == 0) {
				startMove(ofRandom(motionMaxSize), -1, 1, -1, 1);
			}
		}
	}
};
