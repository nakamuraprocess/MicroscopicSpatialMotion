#pragma once

class RectFreeMove {
private:
	static const int motionMaxSize = 10;
	ofPixels pixels;
	ofTexture texture;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 posInit[motionMaxSize];
	glm::vec2 center;
	ofRectangle rectMoveArea;

	int row = 2;
	int col = 3;
	int rectWidth = 256 * row;
	int rectHeight = 256 * col;

public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		rectMoveArea.set(0, 0, fboWidth, fboHeight);

		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);

		for (int i = 0; i < motionMaxSize; i++) {
			posInit[i] = glm::vec2(ofRandom(170, fboWidth - 170), ofRandom(170, fboHeight - 170));
		}

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);

		for (int colIndex = 0; colIndex < col; colIndex++) {
			for (int y = 0; y < 256; y++) {
				for (int rowIndex = 0; rowIndex < row; rowIndex++) {
					for (int x = 0; x < 256; x++) {
						int red = x;
						int green = y;
						int blue = 255;
						ofColor color = ofColor(red, green, blue);
						pixels.setColor(size_t(x + 256 * rowIndex), size_t(y + 256 * colIndex), color);
					}
				}
			}
		}

		texture.allocate(pixels);
		 
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLiner());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE, &texture,
				posInit[i], glm::vec2(0.1, 0.1), texture.getWidth(), texture.getHeight(), 0.0f, ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(0.0);
		}
	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);

			for (int k = 0; k < motionMaxSize; k++) {
				if (i == k) continue;
				for (int j = 0; j < motions[k].getPointsInterpolated().size(); j++) {
					if (motions[i].collision(motions[k].getPointsInterpolated()[j])) {
						glm::vec2 posDirection = motions[i].getPointsInterpolated()[j] - motions[k].getPos();
						if (posDirection.x > 0 && posDirection.y > 0) {
							startMove(i, 0, 1, 0, 1);
							startMove(k, -1, 0, -1, 0);
							break;
						}
						else if (posDirection.x > 0 && posDirection.y < 0) {
							startMove(i, 0, 1, -1, 0);
							startMove(k, -1, 0, 0, 1);
							break;
						}
						else if (posDirection.x < 0 && posDirection.y < 0) {
							startMove(i, -1, 0, -1, 0);
							startMove(k, 0, 1, 0, 1);
							break;
						}
						else if (posDirection.x < 0 && posDirection.y > 0) {
							startMove(i, -1, 0, 0, 1);
							startMove(k, 0, 1, -1, 0);
							break;
						}
					}
				}
			}

			for (int j = 0; j < 4; j++) {
				if (rectMoveArea.getWidth() < motions[i].getPointsInterpolated()[j].x) {
					startMove(i, -1, 0, -1, 1);
					break;
				}
				else if (rectMoveArea.getHeight() < motions[i].getPointsInterpolated()[j].y) {
					startMove(i, -1, 1, -1, 0);
					break;
				}
				else if (rectMoveArea.getX() > motions[i].getPointsInterpolated()[j].x) {
					startMove(i, 0, 1, -1, 1);
					break;
				}
				else if (rectMoveArea.getY() > motions[i].getPointsInterpolated()[j].y) {
					startMove(i, -1, 1, 0, 1);
					break;
				}
			}
		}
	}

	//--------------------------------------------------------------
	void draw() {
		ofBackgroundGradient(ofColor(54, 54, 54), ofColor(198, 198, 198), OF_GRADIENT_LINEAR);
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		for (int i = 0; i < motionMaxSize; i++) {
			startMove(i, -1, 1, -1, 1);
		}
	}

	//--------------------------------------------------------------
	void startMove(int index, int xDirMin, int xDirMax, int yDirMin, int yDirMax) {
		float randomX = ofRandom(xDirMin, xDirMax);
		float randomY = ofRandom(yDirMin, yDirMax);
		float x = randomX * 2000;
		float y = randomY * 2000;
		motions[index].getMotionTransform()->startMoveLiner(glm::vec2(x, y), 10.0, 0.0, ofxeasing::linear::easeNone);
	}
};
