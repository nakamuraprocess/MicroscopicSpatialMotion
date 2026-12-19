#pragma once

class RectSinedNoise {
private:
	static const int rowSize = 20;
	static const int colSize = 20;
	static const int motionMaxSize = 160;
	ofPixels pixels;
	ofTexture texture;
	ofxMotion2D motions[motionMaxSize];
	float velocityInital[motionMaxSize];

	glm::vec2 center;
	ofRectangle rectMoveArea;
	int rectWidth = 22;
	int rectHeight = 22;
	ofxEventsManager eventsManager;

	float screenWidth = 0.0;
	float screenHeiht = 0.0;

public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		ofBackground(255);
		screenWidth = fboWidth;
		screenHeiht = fboHeight;

		rectMoveArea.set(0, 0, screenWidth, screenHeiht);
		center = glm::vec2(screenWidth * 0.5, screenHeiht * 0.5);

		for (int i = 0; i < motionMaxSize; i++) {
			//float vel = i * 0.0002 + 1.0;
			float vel = i * 0.0002 + 1.0;
			velocityInital[i] = vel;
		}

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				pixels.setColor(x, y, ofColor(x * 12, y * 12, 255));
			}
		}

		texture.allocate(pixels);

		for (int i = 0; i < motionMaxSize; i++) {
			float size = 1.75;
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::SignWaveNoise());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE,
				&texture, center, glm::vec2(size, size), texture.getWidth(), texture.getHeight(), 0.0f, ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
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
		if (key == ' ') {
			for (int i = 0; i < motionMaxSize; i++) {
				int index = (motionMaxSize - 1) - i;
				motions[index].getMotionTransform()->startSignWaveNoise(glm::vec2(800, 1500), velocityInital[index], center, 999);
			}
		}
	}
};