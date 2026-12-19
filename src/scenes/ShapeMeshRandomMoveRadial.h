#pragma once

class ShapeMeshRandomMoveRadial {
private:
	ofxEventsManager eventsManager;
	static const int motionMaxSize = 100;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 center;
	ofPixels pixels;
	ofTexture texture;
	int rectWidth = 255;
	int rectHeight = 255;
	ofMesh mesh;
	ofPolyline polyline;
	ofTessellator tessellator;
	float smooth = 0.0f;

public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		ofBackground(255);
		center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveRadial());
			motions[i].setMotionColorPtr(new DefaultColor());

			float radian = (TWO_PI / motionMaxSize) * i;
			float x = cos(radian) * 200 + center.x;
			float y = sin(radian) * 200 + center.y;
			motions[i].setup(now, ofxMotion2D::DrawMode::CIRCLE,
				glm::vec2(x, y), glm::vec2(1.0, 1.0), 20, 20, 0.0f, ofColor(0, 100), ofxMotion2D::AnchorMode::ANCHOR_CENTER, true);
		}

		pixels.allocate(rectWidth, rectHeight, OF_PIXELS_RGB);
		for (int y = 0; y < rectHeight; y++) {
			for (int x = 0; x < rectWidth; x++) {
				float r = ofClamp(x, 25, 255) - 25;
				float g = ofClamp(y, 55, 200) - 55;
				pixels.setColor(x, y, ofColor(r, g, 255));
			}
		}
		pixels.resize(1080, 1080);
		texture.allocate(pixels);
	}

	//--------------------------------------------------------------
	void update(float now) {
		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].update(now);
		}

		for (int i = 0; i < motionMaxSize; i++) {
			if (motions[i].getStateMotionTransform() == MotionTransform2D::MotionState::DONE) {
				startMove(i, 0, 500, 2.0);
			}
		}

		polyline.clear();
		for (int i = 0; i < motionMaxSize; i++) {
			polyline.addVertex(motions[i].getPos().x, motions[i].getPos().y);
		}
		polyline.close();

		mesh.clearIndices();
		mesh.clearTexCoords();
		mesh.clearVertices();
		tessellator.tessellateToMesh(polyline.getSmoothed(15), OF_POLY_WINDING_ODD, mesh);

		for (glm::vec3& vertex : mesh.getVertices()) {
			mesh.addTexCoord(glm::vec3(vertex.x, vertex.y - 540, vertex.z));
		}
	}

	//--------------------------------------------------------------
	void draw() {
		ofBackgroundGradient(ofColor(54, 54, 54), ofColor(198, 198, 198), OF_GRADIENT_LINEAR);
		//texture.draw(0, 0, 200, 200);
		texture.bind();
		mesh.drawFaces();
		texture.unbind();
	}

	//--------------------------------------------------------------
	void keyPressed(int key) {
		if (key == ' ') {
			for (int i = 0; i < motionMaxSize; i++) {
				startMove(i, 0, 500, 1.0);
			}
		}
	}

	//--------------------------------------------------------------
	void startMove(int index, int min, int max, float duration) {
		float dir = ofRandom(min, max);
		float radian = (TWO_PI / motionMaxSize) * index;
		motions[index].getMotionTransform()->startMoveRadial(radian, glm::vec2(dir, dir), duration, 0.025 * index, ofxeasing::bounce::easeOut);
	}
};
