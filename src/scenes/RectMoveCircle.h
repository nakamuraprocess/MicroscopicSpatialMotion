#pragma once

class RectMoveCircle : public ofThread {
private:
	static const int motionMaxSize1 = 20;
	static const int motionMaxSize2 = 16;
	static const int motionMaxSize3 = 40;

	ofPixels pixels;
	ofTexture texture;
	ofxMotion2D motions1[motionMaxSize1];
	ofxMotion2D motions2[motionMaxSize2];
	ofxMotion2D motions3[motionMaxSize3];

	ofRectangle rectMoveArea;
	int rectWidth = 42 * 1;
	int rectHeight = 42 * 4;
	glm::vec2 center;

	ofImage imageBackground;

public:
	void setup(float now, float fboWidth, float fboHeight) {
		rectMoveArea.set(0, 0, fboWidth, fboHeight);
		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGBA);

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				pixels.setColor(x, y, ofColor(x * 6, y * 6, 255, 255));
			}
		}

		for (int i = 0; i < motionMaxSize1; i++) {
			motions1[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveCircle());
			motions1[i].setMotionColorPtr(new DefaultColor());
		}

		for (int i = 0; i < motionMaxSize2; i++) {
			motions2[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveCircle());
			motions2[i].setMotionColorPtr(new DefaultColor());
		}

		for (int i = 0; i < motionMaxSize3; i++) {
			motions3[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveCircle());
			motions3[i].setMotionColorPtr(new DefaultColor());
		}

		texture.allocate(pixels);

		for (int i = 0; i < motionMaxSize1; i++) {
			motions1[i].setup(now, ofxMotion2D::DrawMode::TEXTURE, &texture, glm::vec2(280, 360), glm::vec2(1.0, 1.0),
				texture.getWidth() * 0.75, texture.getHeight() * 0.75, 0.0f,
				ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		for (int i = 0; i < motionMaxSize2; i++) {
			motions2[i].setup(now, ofxMotion2D::DrawMode::TEXTURE, &texture, glm::vec2(800, 700), glm::vec2(1.0, 1.0),
				texture.getWidth() * 0.75, texture.getHeight() * 0.75, 0.0f,
				ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		for (int i = 0; i < motionMaxSize3; i++) {
			motions3[i].setup(now, ofxMotion2D::DrawMode::TEXTURE, &texture, glm::vec2(500, 1580), glm::vec2(1.0, 1.0),
				texture.getWidth() * 0.75, texture.getHeight() * 0.75, 0.0f,
				ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		imageBackground.load("Image_fx_8.jpg");
		
		startThread();
	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize1; i++) {
			motions1[i].update(now);
		}

		for (int i = 0; i < motionMaxSize2; i++) {
			motions2[i].update(now);
		}

		for (int i = 0; i < motionMaxSize3; i++) {
			motions3[i].update(now);
		}
	}

	//--------------------------------------------------------------
	void draw() {
		imageBackground.draw(0, 0, 1080, 1920);

		for (int i = 0; i < motionMaxSize1; i++) {
			motions1[i].draw();
		}

		for (int i = 0; i < motionMaxSize2; i++) {
			motions2[i].draw();
		}

		for (int i = 0; i < motionMaxSize3; i++) {
			motions3[i].draw();
		}
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		if (key == ' ') {
			for (int i = 0; i < motionMaxSize1; i++) {
				motions1[i].getMotionTransform()->setState(MotionTransform2D::DONE);
			}

			for (int i = 0; i < motionMaxSize2; i++) {
				motions2[i].getMotionTransform()->setState(MotionTransform2D::DONE);
			}

			for (int i = 0; i < motionMaxSize3; i++) {
				motions3[i].getMotionTransform()->setState(MotionTransform2D::DONE);
			}
		}
	}

	//--------------------------------------------------------------
	void threadedFunction() {
		while (isThreadRunning()) {
			for (int i = 0; i < motionMaxSize1; i++) {
				if (motions1[i].getMotionTransform()->getState() == MotionTransform2D::DONE) {
					float radian = (TWO_PI / (float)motionMaxSize1) * i;
					motions1[i].getMotionTransform()->startMoveCircle(radian, glm::vec2(200, -100), 8.0, 0.0, ofxeasing::linear::easeNone);
				}
			}

			for (int i = 0; i < motionMaxSize2; i++) {
				if (motions2[i].getMotionTransform()->getState() == MotionTransform2D::DONE) {
					float radian = (TWO_PI / (float)motionMaxSize2) * i;
					motions2[i].getMotionTransform()->startMoveCircle(radian, glm::vec2(200, 100), 10.0, 0.0, ofxeasing::linear::easeNone);
				}
			}

			for (int i = 0; i < motionMaxSize3; i++) {
				if (motions3[i].getMotionTransform()->getState() == MotionTransform2D::DONE) {
					float radian = (TWO_PI / (float)motionMaxSize3) * i;
					motions3[i].getMotionTransform()->startMoveCircle(radian, glm::vec2(380, -200), 12.0, 0.0, ofxeasing::linear::easeNone);
				}
			}

		}
	}
};