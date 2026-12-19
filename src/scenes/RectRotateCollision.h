#pragma once

class RectRotateCollision : public ofThread {
private:
	static const int motionMaxSize = 30;
	ofPixels pixels;
	ofTexture texture;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 posInit[motionMaxSize];
	glm::vec2 center;
	ofRectangle rectMoveArea;
	int row = 4;
	int col = 4;
	int rectWidth = 256 * row;
	int rectHeight = 256 * col;
	
public:
	//--------------------------------------------------------------
	~RectRotateCollision() {
		waitForThread();
		stopThread();
	}

	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		rectMoveArea.set(-150, -150, fboWidth + 150, fboHeight + 150);

		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);

		for (int i = 0; i < motionMaxSize; i++) {
			posInit[i] = glm::vec2(ofRandom(0, fboWidth), ofRandom(0, fboHeight));
		}

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGBA);

		for (int colIndex = 0; colIndex < col; colIndex++) {
			for (int y = 0; y < 256; y++) {
				for (int rowIndex = 0; rowIndex < row; rowIndex++) {
					for (int x = 0; x < 256; x++) {
						int red = y;
						int green = x;
						int blue = 255;
						int alpha = 200;
						ofColor color = ofColor(red, green, blue, alpha);
						pixels.setColor(size_t(x + 256 * rowIndex), size_t(y + 256 * colIndex), color);
					} 
				}
			}
		}

		texture.allocate(pixels);
		
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLinerRotate());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE, &texture, posInit[i], glm::vec2(0.5, 0.5), texture.getWidth(), texture.getHeight(), ofRandom(1, 360),
				ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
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
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void threadedFunction() {
		while (isThreadRunning()) {
			for (int i = 0; i < motionMaxSize; i++) {
				if (motions[i].getStateMotionTransform() == MotionTransform2D::MotionState::DONE) {
					startMove(i, -1, 1, -1, 1);
					startRotate(i, ofSign(ofRandom(-1, 1)));
				}

				for (int j = 0; j < motions[i].getPointsInterpolated().size(); j++) {
					glm::vec2 rectMoveAreaOver = motions[i].getPointsInterpolated()[j] - glm::vec2(rectMoveArea.getWidth(), rectMoveArea.getHeight());
					glm::vec2 rectMoveAreaUnder = motions[i].getPointsInterpolated()[j] - glm::vec2(rectMoveArea.getX(), rectMoveArea.getY());
					glm::vec2 posDirection = motions[i].getPointsInterpolated()[j] - motions[i].getPos();
					if (rectMoveAreaOver.x > 0) {
						startMove(i, -3, 0, -1, 1);
						if (posDirection.y > 0) {
							startRotate(i, 1);
						}
						else {
							startRotate(i, -1);
						}
					}
					else if (rectMoveAreaOver.y > 0) {
						startMove(i, -1, 1, -1, 0);
						if (posDirection.x > 0) {
							startRotate(i, -1);
						}
						else {
							startRotate(i, 1);
						}
					}
					else if (rectMoveAreaUnder.x < 0) {
						startMove(i, 0, 3, -1, 1);
						if (posDirection.y > 0) {
							startRotate(i, -1);
						}
						else {
							startRotate(i, 1);
						}
					}
					else if (rectMoveAreaUnder.y < 0) {
						startMove(i, -1, 1, 0, 1);
						if (posDirection.x > 0) {
							startRotate(i, 1);
						}
						else {
							startRotate(i, -1);
						}
					}
				}

				/*
				for (int k = 0; k < motionMaxSize; k++) {
					if (i == k) continue;
					for (int j = 0; j < motions[k].getPointsInterpolated().size(); j++) {
						if (motions[i].collision(motions[k].getPointsInterpolated()[j])) {
							vec2 posDirection = motions[k].getPointsInterpolated()[j] - motions[k].getPos();
							if (posDirection.x < 0.0 && posDirection.y < 0.0) {
								startMove(i, -1, 0, -1, 0);
								startRotate(i, -1);
								startMove(k, 0, 1, 0, 1);
								startRotate(k, 1);
								break;
							}
							else if (posDirection.x < 0.0 && posDirection.y > 0.0) {
								startMove(i, -1, 0, 0, 1);
								startRotate(i, 1);
								startMove(k, 0, 1, -1, 0);
								startRotate(k, -1);
								break;
							}
							else if (posDirection.x > 0.0 && posDirection.y > 0.0) {
								startMove(i, 0, 1, 0, 1);
								startRotate(i, -1);
								startMove(k, -1, 0, -1, 0);
								startRotate(k, 1);
								break;
							}
							else if (posDirection.x > 0.0 && posDirection.y < 0.0) {
								startMove(i, 0, 1, -1, 0);
								startRotate(i, 1);
								startMove(k, -1, 0, 0, 1);
								startRotate(k, -1);
								break;
							}
						}
					}
				}
				*/
			}
		}
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		if (key == ' ') {
			for (int i = 0; i < motionMaxSize; i++) {
				startMove(i, -1, 1, -1, 1);
				startRotate(i, ofSign(ofRandom(-1, 1)));
			}
		}
	}

	//--------------------------------------------------------------
	void startMove(int index, int xDirMin, int xDirMax, int yDirMin, int yDirMax) {
		float duration = 10.0;
		float randomX = ofRandom(xDirMin, xDirMax);
		float randomY = ofRandom(yDirMin, yDirMax);
		float x = randomX * 3000;
		float y = randomY * 3000;
		motions[index].getMotionTransform()->startMoveLiner(glm::vec2(x, y), duration, 0.0, ofxeasing::linear::easeNone);
	}

	//--------------------------------------------------------------
	void startRotate(int index, int dirRotate) {
		float degree = 270.0 * dirRotate;
		float duration = 1.0;
		motions[index].getMotionTransform()->startRotate(degree, 0.0, duration, ofxeasing::quart::easeOut);
	}
};
