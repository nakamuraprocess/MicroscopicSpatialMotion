#pragma once

class RectRotate {
private:
	static const int motionMaxSize = 5;
	ofPixels pixels;
	ofTexture texture;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 posInit[motionMaxSize];
	glm::vec2 center;
	ofRectangle rectMoveArea;
	int rectWidth = 42;
	int rectHeight = 42;

public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		rectMoveArea.set(0, 0, fboWidth, fboHeight);
		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);

		for (int i = 0; i < motionMaxSize; i++) {
			posInit[i] = glm::vec2(ofRandom(100, fboWidth - 100), ofRandom(100, fboHeight - 100));
		}

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				pixels.setColor(x, y, ofColor(x * 6, y * 6, 255));
			}
		}

		texture.allocate(pixels);

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::Rotate());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE, &texture,
				center, glm::vec2(8.0, 8.0), texture.getWidth(), texture.getHeight(), ofRandom(1, 360), ofxMotion2D::AnchorMode::ANCHOR_BOTTOM_RIGHT, true);
		}
	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);
		}

		for (int i = 0; i < motionMaxSize; i++) {
			if (motions[i].getStateMotionTransform() == MotionTransform2D::MotionState::DONE) {
				startMove(i);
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
			startMove(i);
		}
	}

	//--------------------------------------------------------------
	void startMove(int index) {
		// float degree = ofRandom(45, 135);
		float duration = ofRandom(0.25, 1.25);
		float degree = 30;
		//float duration = 2.0;
		motions[index].getMotionTransform()->startRotate(degree, 1.0, duration, ofxeasing::linear::easeNone);
	}

};