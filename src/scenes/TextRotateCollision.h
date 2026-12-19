#pragma once

class TextRotateCollision {
private:
	static const int motionMaxSize = 60;

	ofxMotion2D motions[motionMaxSize];
	glm::vec2 posInit[motionMaxSize];
	glm::vec2 center;
	ofRectangle rectMoveArea;
	int row = 2;
	int col = 2;
	int rectWidth = 256 * row;
	int rectHeight = 256 * col;
	ofTrueTypeFont font;
	vector <string> characters;
	int characterByte = 3;
	int marginForGrid = 20;
	int gridLineMaxSize = 0;

public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		ofBackground(255);

		gridLineMaxSize = 2400 / marginForGrid;

		rectMoveArea.set(0, 0, fboWidth, fboHeight);
		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);
		for (int i = 0; i < motionMaxSize; i++) {
			posInit[i] = glm::vec2(ofRandom(100, fboWidth - 100), ofRandom(100, fboHeight - 100));
		}

		ofBuffer buffer = ofBufferFromFile("text.txt");
		if (buffer.size()) {
			for (ofBuffer::Line it = buffer.getLines().begin(), end = buffer.getLines().end(); it != end; ++it) {
				string line = *it;
				if (line.empty() == false) {
					characters.push_back(line);
				}
			}
		}

		ofTrueTypeFontSettings fontSettings("E:\\Fonts\\OCRB.TTF", 20);
		fontSettings.antialiased = true;
		//fontSettings.addRanges(ofAlphabet::Emoji);
		fontSettings.addRanges(ofAlphabet::Japanese);
		//fontSettings.addRanges(ofAlphabet::Korean);
		fontSettings.addRanges(ofAlphabet::Latin);
		//fontSettings.addRange(ofUnicode::Hiragana);
		//fontSettings.addRange(ofUnicode::Katakana);
		font.load(fontSettings);

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLinerRotate());
			motions[i].setMotionColorPtr(new DefaultColor());

			int size = characters.size();
			int randomIndex = ofRandom(0, float(size));

			string text = characters[randomIndex];
			motions[i].setup(
				now, ofxMotion2D::DrawMode::TEXT, &font, text, posInit[i], glm::vec2(1.0, 1.0),
				ofRandom(1, 360), ofColor(40), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}
	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);
		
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
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].draw();
		}
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		for (int i = 0; i < motionMaxSize; i++) {
			for (int i = 0; i < motionMaxSize; i++) {
				startMove(i, -1, 1, -1, 1);
			}
		}
	}

	//--------------------------------------------------------------
	void startMove(int index, int xDirMin, int xDirMax, int yDirMin, int yDirMax) {
		float randomX = ofRandom(xDirMin, xDirMax);
		float randomY = ofRandom(yDirMin, yDirMax);
		float x = randomX * 2000;
		float y = randomY * 2000;
		motions[index].getMotionTransform()->startMoveLiner(glm::vec2(x, y), 10.0, 0.0, ofxeasing::linear::easeNone);

		float degree = 360;
		float duration = ofRandom(0.5, 5.0);
		int dirRotate = ofSign(ofRandomf());
		motions[index].getMotionTransform()->startRotate(degree * dirRotate, 0.0, duration, ofxeasing::quart::easeOut);
	}
};
