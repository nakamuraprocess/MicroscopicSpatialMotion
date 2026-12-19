#pragma once

class RectMoveRadial {
private:
	static const int motionMaxSize = 100;
	ofPixels pixels;
	ofTexture texture;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 posInital[motionMaxSize];
	glm::vec2 center;
	int rectWidth = 42 * 1;
	int rectHeight = 42 * 1;
	ofxEventsManager eventsManager;

public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGBA);

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				pixels.setColor(x, y, ofColor(x * 6, y * 6, 255, 255));
			}
		}

		texture.allocate(pixels);

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveRadial());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::TEXTURE,
				&texture, center, glm::vec2(1.0, 1.0), texture.getWidth(), texture.getHeight(), 0.0f, ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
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
		ofBackgroundGradient(ofColor(94, 94, 94), ofColor(198, 198, 198), OF_GRADIENT_LINEAR);
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		float time = 0.0;
		Events* tmp = new Events();

		tmp->addEvent(time, [=]() {
			for (int c = 0; c < 10; c++) {
				for (int r = 0; r < 10; r++) {
					int index = r + (c * 10);
					float radian = (TWO_PI / motionMaxSize) * index;
					glm::vec2 pos = glm::vec2(ofRandom(0, 480), ofRandom(0, 800));
					motions[index].getMotionTransform()->startMoveRadial(radian, glm::vec2(0, 0), pos, 2.0, 0.0 + (index * 0.0025), ofxeasing::quart::easeIn);
				}
			}
			});

		time += 3.0;

		tmp->addEvent(time, [=]() {
			for (int i = 0; i < motionMaxSize; i++) {
				int index = (motionMaxSize - 1) - i;
				motions[index].getMotionTransform()->startMoveLiner(motions[index].getMotionTransform()->getPos(), center, 10.0, 0.0, ofxeasing::quart::easeIn);
			}
			});

		eventsManager.add(time, tmp);
		eventsManager.start();
	}

};