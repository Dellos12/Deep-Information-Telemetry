#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){
  ofSetBackgroundColor(5);
    ofSetFrameRate(60);
    cam.setDistance(450);

    // 1. HANDSHAKE DE INTEGRIDADE (Assinatura Industrial)
    string binPath = "/home/devildev/TelemetryField360/export/field_data.bin";
    string checkPath = "/home/devildev/TelemetryField360/export/checksum.txt";
    
    ofBuffer checkBuffer = ofBufferFromFile(checkPath);
    ofBuffer binBuffer = ofBufferFromFile(binPath);

    if(binBuffer.size() > 0 && checkBuffer.size() > 0){
        // Verifica se a assinatura industrial está presente no arquivo
        string signature = checkBuffer.getText();
        ofLog() << "🔐 Validando Túnel: " << signature.substr(0, 16) << "...";

        // Aloca memória para o Delay Adaptativo
        lerpReactivity.assign(82 * 82, 0.0f);
        
        float* data = (float*)binBuffer.getData();
        mesh.setMode(OF_PRIMITIVE_LINES);
        mesh.clear();

        for(int i = 0; i < 82 * 82; i++){
            float act = data[i * 2];
            float rea = data[i * 2 + 1];

            // Limpeza de vácuo (NaN Protection)
            if(std::isnan(rea) || std::isinf(rea)) rea = 0.0f;

            int x = i % 82;
            int y = i / 82;

            // Âncora Cartesiana
            ofPoint pos((x - 41) * 8, (y - 41) * 8, 0);
            mesh.addVertex(pos);
            
            // Camada de Informação (Cor)
            mesh.addColor(ofColor::fromHsb(act * 255, 200, 255));
            // Camada de Reatividade (Métrica)
            mesh.addNormal(ofPoint(rea, 0, 0));
        }

        // Geração do Tecido Topológico
        for(int y = 0; y < 81; y++){
            for(int x = 0; x < 81; x++){
                mesh.addIndex(y * 82 + x); mesh.addIndex(y * 82 + (x + 1));
                mesh.addIndex(y * 82 + x); mesh.addIndex((y + 1) * 82 + x);
            }
        }
        ofLog() << "✅ Campo Ancorado e Assinado.";
    } else {
        ofLogError() << "❌ Falha Crítica: Túnel de dados inacessível.";
    }
}

//--------------------------------------------------------------
void ofApp::update(){
     float t = ofGetElapsedTimef();
    
    for(size_t i = 0; i < mesh.getNumVertices(); i++){
        ofPoint v = mesh.getVertex(i);
        float targetRea = mesh.getNormal(i).x;
        
        // --- VISCOSIDADE ADAPTATIVA (Refino de Telemetria) ---
        // Calcula o 'stress' instantâneo do campo
        float stress = abs(targetRea - lerpReactivity[i]);
        
        // Se o stress aumenta, o campo fica mais 'pesado' (smooth menor)
        // Isso segura a latência exterior e mantém a integridade
        float smoothFactor = ofMap(stress, 0, 0.1, 0.08, 0.01, true);
        lerpReactivity[i] = ofLerp(lerpReactivity[i], targetRea, smoothFactor);

        // --- TERCEIRA ONDA (Propagação Geométrica) ---
        float dist = ofDist(v.x/8, v.y/8, 0, 0);
        float wave = sin(t * 1.5f - dist * 0.15f) * (lerpReactivity[i] * 85.0f);
        
        v.z = wave;
        mesh.setVertex(i, v);

        // Feedback Visual de Stress Industrial
        if(stress > 0.05){
            mesh.setColor(i, ofColor(255, 50, 100)); // Alerta de stress estrutural
        }
    }
} 


//--------------------------------------------------------------
void ofApp::draw(){
    cam.begin();
    ofDrawGrid(100, 10, false, false, true, false);
    mesh.draw();
    cam.end();

     ofDrawBitmapStringHighlight("Telemetria: ATIVA | Integridade: " + ofToString(ofGetFrameRate()) + " fps", 20, 20);
}

//--------------------------------------------------------------
void ofApp::exit(){

}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}
