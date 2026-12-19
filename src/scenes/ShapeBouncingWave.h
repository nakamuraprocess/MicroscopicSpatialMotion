#pragma once

class ShapeBouncingWave {
private:
    static const int motionMaxSize = 20;
    ofxMotion2D motions[motionMaxSize];
    glm::vec2 posInit[motionMaxSize];
    glm::vec2 center;
    vector <glm::vec3> point;
    ofPolyline polyline;
    bool bShowRect = false;
    bool bUp[motionMaxSize];

    int smooth = 60;
    int spacing = 5;

    ofMesh mesh;
    ofTessellator tessellator;

public:
    //--------------------------------------------------------------
    void setup(float now, float fboWidth, float fboHeight) {
        ofBackground(255, 70, 70);
        center = glm::vec2(fboWidth * 0.5, fboHeight * 0.5);

        for (int i = 0; i < motionMaxSize; i++) {
            posInit[i] = glm::vec2(((fboWidth + 200) / (float)motionMaxSize) * i - 60.0, center.y - 300);
        }

        for (int i = 0; i < motionMaxSize; i++) {
            motions[i].setMotionTransformPtr(new OFX_MOTION_2D::MoveLiner());
            motions[i].setMotionColorPtr(new DefaultColor());
            motions[i].setup(now, ofxMotion2D::DrawMode::RECT, posInit[i],
                glm::vec2(1.0, 1.0), 4, 4, 0.0f, ofColor(0, 255), ofxMotion2D::AnchorMode::ANCHOR_CENTER, 0, true);
        }

        for (int i = 0; i < motionMaxSize; i++) {
            point.push_back(glm::vec3(motions[i].getPos().x, motions[i].getPos().y, 0));
        }

        point.push_back(glm::vec3(1180, -100, 0));
        point.push_back(glm::vec3(-180, -100, 0));
        point.push_back(glm::vec3(motions[0].getPos().x, motions[0].getPos().y, 0));
    }

    //--------------------------------------------------------------
    void update(float now) {
        for (int i = 0; i < motionMaxSize; i++) {
            motions[i].update(now);
        }

        for (int i = 0; i < motionMaxSize; i++) {
            if (motions[i].getStateMotionTransform() == MotionTransform2D::MotionState::DONE) {
                if (bUp[i]) {
                    startDown(i);
                    bUp[i] = false;
                }
                else {
                    startUp(i);
                    bUp[i] = true;
                }
            }
        }

        for (int i = 0; i < motionMaxSize; i++) {
            point[i] = glm::vec3(motions[i].getPos().x, motions[i].getPos().y, 0);
        }

        polyline.clear();
        polyline.addVertices(point);
        polyline.close();

        mesh.clear();
        tessellator.tessellateToMesh(polyline.getResampledBySpacing(spacing).getSmoothed(smooth), OF_POLY_WINDING_ODD, mesh);

        for (glm::vec3& vertex : mesh.getVertices()) {
            mesh.addTexCoord(glm::vec3(vertex.x, vertex.y, vertex.z));
        }
    }

    //--------------------------------------------------------------
    void draw() {
        ofSetColor(100, 100, 255);
        mesh.draw();

        if (bShowRect) {
            for (int i = 0; i < motionMaxSize; i++) {
                motions[i].draw();
            }
        }
    }

    //--------------------------------------------------------------
    void keyPressed(int key) {
        if (key == ' ') {
            for (int i = 0; i < motionMaxSize; i++) {
                startDown(i);
                bUp[i] = false;
            }
        }
        else if (key == '1') {
            bShowRect = !bShowRect;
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
            if (spacing > 1) spacing--;
            cout << "spacing: " << spacing << endl;
        }
    }

    //--------------------------------------------------------------
    void startUp(int i) {
        float x = motions[i].getPos().x;
        float y = motions[i].getPos().y;

        int min = ofRandom(0, 100);
        int max = ofRandom(600, 700);

        motions[i].getMotionTransform()->startMoveLiner(glm::vec2(x, y), glm::vec2(x, center.y - ofRandom(min, max)), 5.0, ofRandom(0.0, 5.0), ofxeasing::quart::easeOut);
    }
    //--------------------------------------------------------------
    void startDown(int i) {
        float x = motions[i].getPos().x;
        float y = motions[i].getPos().y;

        int min = ofRandom(0, 100);
        int max = ofRandom(600, 700);

        motions[i].getMotionTransform()->startMoveLiner(glm::vec2(x, y), glm::vec2(x, center.y + ofRandom(min, max)), 5.0, ofRandom(0.0, 5.0), ofxeasing::quart::easeOut);
    }

};
