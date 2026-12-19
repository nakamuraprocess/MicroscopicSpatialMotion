#include "ofMain.h"
#include "ofApp.h"

//========================================================================
int main( ){
	ofSetupOpenGL(675, 1200, OF_WINDOW);

	//ofGLWindowSettings settings;
	//settings.setGLVersion(4, 1);
	//settings.setSize(576, 1248);
	//ofCreateWindow(settings);
	ofRunApp(new ofApp());
}
