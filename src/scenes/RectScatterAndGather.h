#pragma once

class RectScatterAndGather {
private:
	static const int motionMaxSize = 100;
	ofPixels pixels;
	ofTexture texture;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 posInital[motionMaxSize];
	glm::vec2 posDistination1[motionMaxSize];
	glm::vec2 posDistination2[motionMaxSize];
	ofRectangle rectMoveArea;


	int rectWidth = 42;
	int rectHeight = 42;
	ofxEventsManager eventsManager;

public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		ofBackground(255);
		rectMoveArea.set(0, 0, fboWidth, fboHeight);

		for (int c = 0; c < 10; c++) {
			for (int r = 0; r < 10; r++) {
				int row = 50 * r + 25 + (fboWidth - 500) * 0.5;
				int col = 50 * c + 25 + (fboHeight - 500) * 0.5;
				int index = r + (c * 10);
				posInital[index] = glm::vec2(row, col);
			}
		}

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				pixels.setColor(x, y, ofColor(x * 6, y * 6, 255));
			}
		}

		texture.allocate(pixels);

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLiner());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE,
				&texture, posInital[i], glm::vec2(1.0, 1.0), texture.getWidth(), texture.getHeight(), 0.0f, ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		for (int i = 0; i < motionMaxSize; i++) {
			posDistination1[i] = glm::vec2(ofRandom(50, 1080 - 50), ofRandom(50, 1920 - 50));
			int np = ofSign(ofRandomf());
			float x = (540 * np + 540) + (50 * np);
			float y = (960 * np + 960) + (50 * np);
			posDistination2[i] = glm::vec2(x, y);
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
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].getMotionTransform()->startMoveLiner(motions[i].getPos(), posDistination1[i], 1.0, 0.0, ofxeasing::quart::easeInOut);
		}
	}
};