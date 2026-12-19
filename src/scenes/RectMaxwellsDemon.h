#pragma once

class RectMaxwellsDemon {
private:
	static const int motionMaxSize = 760;
	ofPixels pixelsBlue;
	ofPixels pixelsRed;
	ofTexture texture[2];
	ofxMotion2D motions[motionMaxSize];
	ofxMotion2D partitionCenter;
	glm::vec2 posInit[motionMaxSize];
	float sizeInit[motionMaxSize];
	ofRectangle rectMoveArea;
	float xCanMove;
	float yCanMove;
	int rectWidth = 30;
	int rectHeight = 30;
	glm::vec2 center;

public:
	void setup(float now, float fboWidth, float fboHeight) {
		ofBackground(255);
		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);
		rectMoveArea.set(0, 0, fboWidth, fboHeight);

		xCanMove = 2000;
		yCanMove = 2000;

		for (int c = 0; c < 38; c++) {
			for (int r = 0; r < 10; r++) {
				int row = 48 * r + 56;
				int col = 48 * c + 70;
				int index = r + (c * 10);
				posInit[index] = glm::vec2(row, col);
			}
		}

		for (int c = 0; c < 38; c++) {
			for (int r = 0; r < 10; r++) {
				int row = 48 * r + 56 + center.x;
				int col = 48 * c + 70;
				int index = r + (c * 10) + 380;
				posInit[index] = glm::vec2(row, col);
			}
		}

		pixelsBlue.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);
		pixelsRed.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				pixelsBlue.setColor(x, y, ofColor(x * 7, y * 7, 255));
			}
		}

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				pixelsRed.setColor(x, y, ofColor(255, x * 7, y * 7));
			}
		}
		texture[0].allocate(pixelsBlue);
		texture[1].allocate(pixelsRed);

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLiner());
			motions[i].setMotionColorPtr(new DefaultColor());
			int rndm = 0;
			motions[i].setText("blue");
			if (0 < ofSign(ofRandomf())) {
				rndm = 1;
				motions[i].setText("red");
			}
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE,
				&texture[rndm], posInit[i], glm::vec2(1.0, 1.0), texture[rndm].getWidth(), texture[rndm].getHeight(), 0.0f, ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		partitionCenter.setMotionTransformPtr(new OFX_MOTION_2D::DefaultTransform());
		partitionCenter.setMotionColorPtr(new DefaultColor());
		partitionCenter.setup(now, ofxMotion2D::DrawMode::RECT,
			glm::vec2(ofGetWidth() * 0.5, 0), glm::vec2(1.0, 1.0), 30, ofGetHeight(), 0.0f, ofColor(255), ofxMotion2D::AnchorMode::ANCHOR_TOP_LEFT, true);
	}

	//--------------------------------------------------------------
	void update(float now) {
		partitionCenter.update(now);

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);
		}

		for (int i = 0; i < motionMaxSize; i++) {
			if (partitionCenter.collision(motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_RIGHT))) {
				if (motions[i].getText() == "red") {
					startMove(i, -1, 0, -1, 0);
				}
				else if (motions[i].getText() == "blue") {
					motions[i].setText("blue_");
				}
			}
			else if (partitionCenter.collision(motions[i].getPoint(ofxMotion2D::POINT_TOP_RIGHT))) {
				if (motions[i].getText() == "red") {
					startMove(i, -1, 0, 0, 1);
				}
				else if (motions[i].getText() == "blue") {
					motions[i].setText("blue_");
				}
			}
			else if (partitionCenter.collision(motions[i].getPoint(ofxMotion2D::POINT_TOP_LEFT))) {
				if (motions[i].getText() == "blue") {
					startMove(i, 0, 1, 0, 1);
				}
				else if (motions[i].getText() == "red") {
					motions[i].setText("red_");
				}
				else if (partitionCenter.collision(motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_LEFT))) {
					if (motions[i].getText() == "blue") {
						startMove(i, 0, 1, -1, 0);
					}
					else if (motions[i].getText() == "red") {
						motions[i].setText("red_");
					}
				}
			}

			for (int i = 0; i < motionMaxSize; i++) {
				if (motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_RIGHT).x > rectMoveArea.getX() + rectMoveArea.getWidth()) {
					startMove(i, -1, 0, -1, 1);
					if (motions[i].getText() == "blue_") {
						motions[i].setText("blue");
					}
					else if (motions[i].getText() == "red_") {
						motions[i].setText("red");
					}
				}
				else if (motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_RIGHT).y > rectMoveArea.getY() + rectMoveArea.getHeight()) {
					startMove(i, -1, 1, -1, 0);
					if (motions[i].getText() == "blue_") {
						motions[i].setText("blue");
					}
					else if (motions[i].getText() == "red_") {
						motions[i].setText("red");
					}
				}
				else if (motions[i].getPoint(ofxMotion2D::POINT_TOP_LEFT).x < rectMoveArea.getX()) {
					startMove(i, 0, 1, -1, 1);
					if (motions[i].getText() == "blue_") {
						motions[i].setText("blue");
					}
					else if (motions[i].getText() == "red_") {
						motions[i].setText("red");
					}
				}
				else if (motions[i].getPoint(ofxMotion2D::POINT_TOP_LEFT).y < rectMoveArea.getY()) {
					startMove(i, -1, 1, 0, 1);
					if (motions[i].getText() == "blue_") {
						motions[i].setText("blue");
					}
					else if (motions[i].getText() == "red_") {
						motions[i].setText("red");
					}
				}
			}
		}
	}

	//--------------------------------------------------------------
	void draw() {
		partitionCenter.draw();
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void startMove(int index, int xDirMin, int xDirMax, int yDirMin, int yDirMax) {
		float x = ofSign(ofRandom(xDirMin, xDirMax)) * xCanMove;
		float y = ofSign(ofRandom(yDirMin, yDirMax)) * yCanMove;
		motions[index].getMotionTransform()->startMoveLiner(glm::vec2(x, y), 10.0, 0.0, ofxeasing::linear::easeNone);
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		for (int i = 0; i < motionMaxSize; i++) {
			startMove(i, -1, 1, -1, 1);
		}
	}
};
