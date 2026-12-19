#pragma once

#include "ofMain.h"
#include "ofxAppHelper.h"
#include "ofxEventsManager.h"
#include "ofxFFmpegRecorder.h"

#include "scenes/RectColliding.h"
#include "scenes/RectConnectedlines.h"
#include "scenes/RectFreeMove.h"
#include "scenes/RectLineVerticalMove.h"
#include "scenes/RectMaxwellsDemon.h"
#include "scenes/RectMeshVertexMoveRadial.h"
#include "scenes/RectMoveCircle.h"
#include "scenes/RectMoveRadial.h"
#include "scenes/RectRotate.h"
#include "scenes/RectRotateCollision.h"
#include "scenes/RectScatterAndGather.h"
#include "scenes/RectSinedNoise.h"
#include "scenes/RectVerticalMove.h"
#include "scenes/ShapeBouncingWave.h"
#include "scenes/ShapeMeshRandomMoveRadial.h"
#include "scenes/ShapeMeshRandomMoveRadial_dev.h"
#include "scenes/TextRotateCollision.h"


class ofApp : public ofBaseApp{

	public:
		void setup();
		void update();
		void draw();
		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);

		float screenWidth, screenHeiht;
		float now = 0.0f, delta= 0.0f, fps = 60.0f;
		ofxFFmpegRecorder recorder;
		ofFbo fbo;
		bool bClearFbo = true;
		ofPixels pixels;
		bool bRecording = false;
		
		RectRotateCollision scene;
};
