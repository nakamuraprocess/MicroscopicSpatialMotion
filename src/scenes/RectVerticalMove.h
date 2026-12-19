#pragma once

class RectVerticalMove {
private:
	static const int motionMaxSize = 4;
	ofPixels pixels;
	ofTexture textureColor;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 posInit[motionMaxSize];
	int direction[motionMaxSize] = { 1, 1, 1, 1 };

	ofRectangle rectMoveArea;

	int row = 1;
	int col = 2;
	int rectWidth = 256 * row;
	int rectHeight = 256 * col;

	ofImage imageBackground;

public:
	void setup(float now, float fboWidth, float fboHeight) {
		rectMoveArea.set(0, 0, fboWidth, fboHeight);

		posInit[0] = glm::vec2(216 * 1, 500);
		posInit[1] = glm::vec2(216 * 2, 500);
		posInit[2] = glm::vec2(216 * 3, 500);
		posInit[3] = glm::vec2(216 * 4, 500);

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);

		for (int colIndex = 0; colIndex < col; colIndex++) {
			for (int y = 0; y < 256; y++) {
				for (int rowIndex = 0; rowIndex < row; rowIndex++) {
					for (int x = 0; x < 256; x++) {
						int red = x;
						int green = 0;
						int blue = 255;
						ofColor color = ofColor(red, green, blue);
						pixels.setColor(size_t(x + 256 * rowIndex), size_t(y + 256 * colIndex), color);
					}
				}
			}
		}

		for (int i = 0; i < motionMaxSize; i++) {
			textureColor.allocate(pixels);
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLiner());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE, &textureColor, posInit[i], glm::vec2(1.0, 1.0),
				textureColor.getWidth() * 0.3, textureColor.getHeight() * 0.3, 0.0f,
				ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		imageBackground.load("Image_fx_44.jpg");

	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);
		}

		for (int i = 0; i < motionMaxSize; i++) {
			if (motions[i].getMotionTransform()->getState() == MotionTransform2D::DONE) {
				if (direction[i] == 1) {
					startMove(i, 0, 0, 0, 1);
					direction[i] = -1;
				}
				else {
					startMove(i, 0, 0, 0, -1);
					direction[i] = 1;
				}
			}
		}
	}

	//--------------------------------------------------------------
	void draw() {
		imageBackground.draw(0, 0, 1080, 1920);
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void startMove(int index, int xDirMin, int xDirMax, int yDirMin, int yDirMax) {
		float y = yDirMax * 700;
		motions[index].getMotionTransform()->startMoveLiner(glm::vec2(0, y), 1.0 * (index + 1), 0.0, ofxeasing::linear::easeNone);
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		if (key == ' ') {
			for (int i = 0; i < motionMaxSize; i++) {
				motions[i].getMotionTransform()->setState(MotionTransform2D::DONE);
			}
		}
	}
};