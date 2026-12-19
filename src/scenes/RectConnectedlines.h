#pragma once
#include "ofxMotion2D.h"

class RectConnectedlines
{
private:
	ofxEventsManager eventsManager;
	static const int motionMaxSize = 48;
	ofxMotion2D motions[motionMaxSize];
	float motionsRadian[motionMaxSize];

	static const int radianMaxSize = 48;
	float radians[radianMaxSize];
	vector <int> radiansIndeceis;

	int indexConter = 1;
	int indexRadianConter = 0;
	
	glm::vec2 center;
	int rectWidth = 255;
	int rectHeight = 255;
	ofPixels pixels;
	ofTexture texture;

public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		ofBackground(40, 40, 255);
		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				pixels.setColor(x, y, ofColor(x, y, 120));
			}
		}

		texture.allocate(pixels);

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveRadial());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE,
				&texture, center, glm::vec2(1.0, 1.0), texture.getWidth() * 0.15, texture.getHeight() * 0.15, 0.0f, ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		for (int i = 0; i < radianMaxSize; i++) {
			radians[i] = (TWO_PI / (radianMaxSize)) * i;
			radiansIndeceis.push_back(i);
		}

		ofxAppHelper::shuffle(radiansIndeceis);

		for (int i = 1; i < motionMaxSize; i++) {
			int indexRadian = ofRandom(0, radianMaxSize);
			motionsRadian[i] = radians[indexRadian];
			motions[i].getMotionTransform()->startMoveRadial(motionsRadian[i], glm::vec2(0, 0), glm::vec2(360, 360), 0.01, 0.0, ofxeasing::quart::easeIn);
		}
	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);
		}
	}

	//--------------------------------------------------------------
	void draw() {
		
		for (int i = 0; i < motionMaxSize; i++) {
			//ofDrawLine(motions[i].getPos(), center);
		}

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		float time = 0.0;
		Events* tmp = new Events();

		for (int i = 0; i < radiansIndeceis.size(); i++) {
			tmp->addEvent(time, [=]() {
				indexConter++;
				if (indexConter >= motionMaxSize) {
					indexConter = 1;
				}
				motions[indexConter].getMotionTransform()->startMoveRadial(motionsRadian[indexConter], glm::vec2(0, 0), 0.2, 0.0, ofxeasing::quart::easeOut);
				});

			time += 0.2;

			tmp->addEvent(time, [=]() {
				indexRadianConter++;
				if (indexRadianConter >= radianMaxSize) {
					indexRadianConter = 0;
				}
				int newRadianIndex = radiansIndeceis[indexRadianConter];
				motionsRadian[indexConter] = radians[newRadianIndex];
				motions[indexConter].getMotionTransform()->startMoveRadial(motionsRadian[indexConter], glm::vec2(360, 360), 0.2, 0.0, ofxeasing::quart::easeIn);
				});

			time += 0.1;

		}
		
		eventsManager.add(time, tmp);
		eventsManager.start();
	}

};
