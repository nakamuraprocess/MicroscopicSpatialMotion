#pragma once

class RectLineVerticalMove {
private:
	static const int rowMaxSize = 4;
	static const int colMaxSize = 10;
	static const int motionMaxSize = rowMaxSize * colMaxSize;
	ofPixels pixels;
	ofTexture texture;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 posInit[motionMaxSize];
	float sizeInit[motionMaxSize];
	ofRectangle rectMoveArea;
	float xCanMove;
	float yCanMove;
	int rectWidth = 200;
	int rectHeight = 200;

public:
	void setup(float now, float fboWidth, float fboHeight) {
		ofBackground(0);
		rectMoveArea.set(0, 0, fboWidth, fboHeight);

		xCanMove = 1000;
		yCanMove = 1000;

		for (int c = 0; c < colMaxSize; c++) {
			for (int r = 0; r < rowMaxSize; r++) {
				int row = (rectMoveArea.getWidth() / rowMaxSize) * r + 135;
				int col = (rectMoveArea.getHeight() / colMaxSize) * c + 40;
				int index = r + (c * rowMaxSize);
				posInit[index] = glm::vec2(row, col);
				sizeInit[index] = 0.25;
			}
		}

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				int r = ofClamp(x, 0, 255);
				int b = ofClamp(x, 0, 255);
				int g = ofClamp(x, 0, 255);
				pixels.setColor(x, y, ofColor(r, g, b));
			}
		}

		for (int i = 0; i < motionMaxSize; i++) {
			texture.allocate(pixels);
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLiner());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE, &texture,
				posInit[i], glm::vec2(1.0, 1.0), texture.getWidth() * sizeInit[i], texture.getHeight() * sizeInit[i], 0.0f, ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);

		}
	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);
		}

		for (int i = 0; i < motionMaxSize; i++) {
			for (int k = i + 1; k < motionMaxSize; k++) {
				if (motions[k].collision(motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_RIGHT))) {
					startMove(i, -1, 0, -1, 0);
					startMove(k, 0, 1, 0, 1);
				}
				else if (motions[k].collision(motions[i].getPoint(ofxMotion2D::POINT_TOP_RIGHT))) {
					startMove(i, -1, 0, 0, 1);
					startMove(k, 0, 1, -1, 0);
				}
				else if (motions[k].collision(motions[i].getPoint(ofxMotion2D::POINT_TOP_LEFT))) {
					startMove(i, 0, 1, 0, 1);
					startMove(k, -1, 0, -1, 0);
				}
				else if (motions[k].collision(motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_LEFT))) {
					startMove(i, 0, 1, -1, 0);
					startMove(k, -1, 0, 0, 1);
				}
			}
		}

		for (int i = 0; i < motionMaxSize; i++) {
			if (motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_RIGHT).x > rectMoveArea.getX() + rectMoveArea.getWidth()) {
				startMove(i, -1, 0, -1, 1);
			}
			else if (motions[i].getPoint(ofxMotion2D::POINT_BOTTOM_RIGHT).y > rectMoveArea.getY() + rectMoveArea.getHeight()) {
				startMove(i, -1, 1, -1, 0);
			}
			else if (motions[i].getPoint(ofxMotion2D::POINT_TOP_LEFT).x < rectMoveArea.getX()) {
				startMove(i, 0, 1, -1, 1);
			}
			else if (motions[i].getPoint(ofxMotion2D::POINT_TOP_LEFT).y < rectMoveArea.getY()) {
				startMove(i, -1, 1, 0, 1);
			}
		}
	}

	//--------------------------------------------------------------
	void draw() {
		ofPushStyle();
		ofSetColor(180);
		for (int i = 0; i < colMaxSize; i++) {
			for (int k = 0; k < colMaxSize; k++) {
				ofDrawLine(motions[(i * rowMaxSize) + 0].getPos(), motions[(k * rowMaxSize) + 1].getPos());
				ofDrawLine(motions[(i * rowMaxSize) + 1].getPos(), motions[(k * rowMaxSize) + 2].getPos());
				ofDrawLine(motions[(i * rowMaxSize) + 2].getPos(), motions[(k * rowMaxSize) + 3].getPos());
			}
		}
		ofPopStyle();

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void startMove(int index, int xDirMin, int xDirMax, int yDirMin, int yDirMax) {
		float x = ofRandom(xDirMin, xDirMax) * xCanMove * 0;
		float y = ofRandom(yDirMin, yDirMax) * yCanMove;
		motions[index].getMotionTransform()->startMoveLiner(glm::vec2(x, y), 2.0, 0.0, ofxeasing::linear::easeNone);
	}


	//--------------------------------------------------------------
	void keyPressed(int key) {
		if (key == ' ') {
			for (int i = 0; i < motionMaxSize; i++) {
				startMove(i, -1, 1, -1, 1);
			}
		}
	}

};
