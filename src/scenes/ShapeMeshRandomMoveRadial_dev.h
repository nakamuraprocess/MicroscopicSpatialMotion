#pragma once

class ShapeMeshRandomMoveRadial_dev {
private:

	static const int motionMaxSize = 5;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 center;
	ofPixels pixels;
	ofTexture texture;

	int rectWidth = 42;
	int rectHeight = 42;

	ofFbo fbo;

	ofMesh mesh;
	ofPolyline polyline;
	ofTessellator tessellator;
	int smooth = 30;
	int spacing = 5;


public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		ofBackground(255);

		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveRadial());
			motions[i].setMotionColorPtr(new DefaultColor());
			float radian = (TWO_PI / motionMaxSize) * i;
			float x = cos(radian) * 10 + center.x;
			float y = sin(radian) * 10 + center.y;			
			motions[i].setup(now, ofxMotion2D::DrawMode::CIRCLE, glm::vec2(x, y), glm::vec2(1.0, 1.0), 0.1, 0.1, 0.0f, ofColor(0), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
		}

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);

		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				pixels.setColor(x, y, ofColor(0, x * 6, y * 6));
			}
		}

		texture.allocate(pixels);
		fbo.allocate(fboWidth, fboHeight);
	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);
		}

		polyline.clear();
		for (int i = 0; i < motionMaxSize; i++) {
			polyline.addVertex(motions[i].getPos().x, motions[i].getPos().y);
		}
		polyline.close();

		mesh.clear();
		tessellator.tessellateToMesh(polyline.getResampledBySpacing(spacing).getSmoothed(smooth), OF_POLY_WINDING_ODD, mesh);

		for (glm::vec3& vertex : mesh.getVertices()) {
			mesh.addTexCoord(glm::vec3(vertex.x, vertex.y, vertex.z));
		}
	}

	//--------------------------------------------------------------
	void draw() {
		ofxMotion2DBackground::greyGradient();

		for (int i = 0; i < motionMaxSize; i++) {
			if (motions[i].getStateMotionTransform() == MotionTransform2D::MotionState::DONE) {
				int min = ofRandom(0, 300);
				int max = ofRandom(300, 600);
				for (int i = 0; i < motionMaxSize; i++) {
					startMove(i, min, max, ofRandom(0.25, 1.5));
				}
			}
		}

		fbo.begin();
		ofClear(255);
		for (int y = 0; y < rectHeight + 10; y++) {
			for (int x = 0; x < rectWidth; x++) {
				texture.draw(x * rectWidth, y * rectHeight, rectWidth, rectHeight);
			}
		}
		fbo.end();

		fbo.getTexture().bind();
		mesh.drawFaces();
		fbo.getTexture().unbind();
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		if (key == ' ') {
			for (int i = 0; i < motionMaxSize; i++) {
				startMove(i, 0, 0, ofRandom(0.25, 1.0));
			}
		}
		else if (key == '1') {
			int min = 0;
			int max = 0;
			for (int i = 0; i < motionMaxSize; i++) {
				startMove(i, min, max, ofRandom(0.5, 1.0));
			}
		}
		else if (key == OF_KEY_RIGHT) {
			smooth++;
			cout << "smooth: " << smooth << endl;
		}
		else if (key == OF_KEY_LEFT) {
			if (smooth > 1) smooth--;
			cout << "smooth: " << smooth << endl;
		}
		else if (key == OF_KEY_UP) {
			spacing++;
			cout << "spacing: " << spacing << endl;
		}
		else if (key == OF_KEY_DOWN) {
			if(spacing > 1) spacing--;
			cout << "spacing: " << spacing << endl;
		}
	}

	//--------------------------------------------------------------
	void startMove(int index, int min, int max, float duration) {
		float radius = ofRandom(min, max);
		float radian = (TWO_PI / motionMaxSize) * index;
		motions[index].getMotionTransform()->startMoveRadial(radian, glm::vec2(radius, radius), duration, 0.0, ofxeasing::bounce::easeOut);
	}
};
