#pragma once

class RectMeshVertexMoveRadial {
private:
	ofxEventsManager eventsManager;
	static const int motionMaxSize = 100;
	ofxMotion2D motions[motionMaxSize];
	glm::vec2 center;


	int rectWidth = 255;
	int rectHeight = 255;
	ofMesh mesh;
	ofPolyline polyline;
	ofTessellator tessellator;


public:
	//--------------------------------------------------------------
	void setup(float now, float fboWidth, float fboHeight) {
		ofBackground(255);
		center = glm::vec2(ofGetWidth() * 0.5, ofGetHeight() * 0.5);

		for (int i = 0; i < motionMaxSize; i++) {
			motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveCircle());
			motions[i].setMotionColorPtr(new DefaultColor());
			motions[i].setup(now, ofxMotion2D::DrawMode::RECT,
				center, glm::vec2(1.0, 1.0), 20, 20, 0.0f, ofColor(255), ofxMotion2D::AnchorMode::ANCHOR_CENTER, true);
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

		polyline.clear();
		for (int i = 0; i < motionMaxSize; i++) {
			polyline.addVertex(motions[i].getPos().x, motions[i].getPos().y);
		}
		polyline.close();

		mesh.clear();
		tessellator.tessellateToMesh(polyline, OF_POLY_WINDING_ODD, mesh);
	}

	//--------------------------------------------------------------
	void draw() {

		ofSetColor(20, 20, 255);
		mesh.drawFaces();

		ofSetColor(255);
		ofSetLineWidth(2);

		mesh.drawWireframe();
		//polyline.draw();

		for (int i = 0; i < motionMaxSize; i++) {
			int end = motionMaxSize - 1 - i;
			ofDrawLine(motions[i].getPos(), motions[end].getPos());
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
		float duration = 10.0;
		float radian = (TWO_PI / motionMaxSize) * index;
		motions[index].getMotionTransform()->startMoveCircle(radian, glm::vec2(500, 500), duration, 0.0, ofxeasing::linear::easeNone);
	}
};
