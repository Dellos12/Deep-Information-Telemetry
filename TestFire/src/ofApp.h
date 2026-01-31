#pragma once

#include "ofMain.h"

class ofApp : public ofBaseApp{

	public:
		void setup() override;
		void update() override;
		void draw() override;
		void exit() override;

		void keyPressed(int key) override;
		void keyReleased(int key) override;
		void mouseMoved(int x, int y ) override;
		void mouseDragged(int x, int y, int button) override;
		void mousePressed(int x, int y, int button) override;
		void mouseReleased(int x, int y, int button) override;
		void mouseScrolled(int x, int y, float scrollX, float scrollY) override;
		void mouseEntered(int x, int y) override;
		void mouseExited(int x, int y) override;
		void windowResized(int w, int h) override;
		void dragEvent(ofDragInfo dragInfo) override;
		void gotMessage(ofMessage msg) override;


		vector<float> lerpReactivity;
		// A malha que conterá os 82x82 pontos do MXNet
		ofMesh mesh;

		// Câmera interativa para investigar o campo em 360°
		ofEasyCam cam;

		// Variáveis para controle da "Respiração"
		float pulseSpeed;
		float pulseAmplitude;

		// Estrutura de dados para o binário (opcional, para organização)
		struct FieldPoint {
			float activation;
			float reactivity;
		};
		

};
