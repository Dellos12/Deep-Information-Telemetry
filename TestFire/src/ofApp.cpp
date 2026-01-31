#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup(){
   ofSetBackgroundColor(0);
    ofSetFrameRate(60);
    
    // 1. Configuração da Câmera para visão 360°
    cam.setDistance(400);
    cam.setFarClip(5000);

    // 2. Caminho Absoluto para evitar erro de arquivo não encontrado
    string path = "/home/devildev/TelemetryField360/export/field_data.bin";
    ofBuffer buffer = ofBufferFromFile(path);

    if(buffer.size() > 0){
        // PREVENÇÃO DE SEGFAULT: Aloca a memória de Delay/Reverb primeiro
        lerpReactivity.assign(82 * 82, 0.0f);
        
        float* data = (float*)buffer.getData();
        mesh.setMode(OF_PRIMITIVE_LINES);
        mesh.clear(); // Garante que a malha está vazia ao iniciar

        for(int i = 0; i < 82 * 82; i++){
            // Camada 0: Ativação | Camada 1: Reatividade
            float act = data[i * 2];
            float rea = data[i * 2 + 1];

            // Proteção contra dados corrompidos (NaN/Inf)
            // No seu loop dentro do setup():
            if(std::isnan(rea) || std::isinf(rea)) {
            rea = 0.0f;
            }

            int x = i % 82;
            int y = i / 82;

            // Criar posição inicial (centralizada)
            ofPoint pos((x - 41) * 8, (y - 41) * 8, 0);
            mesh.addVertex(pos);

            // Cor baseada na ativação (Campo de Informação)
            mesh.addColor(ofColor::fromHsb(act * 255, 180, 255));

            // Armazenar Reatividade no slot de Normal para o Update usar
            mesh.addNormal(ofPoint(rea, 0, 0));
        }

        // 3. Gerar Índices (Wireframe para o diálogo visual)
        for(int y = 0; y < 81; y++){
            for(int x = 0; x < 81; x++){
                mesh.addIndex(y * 82 + x); mesh.addIndex(y * 82 + (x + 1));
                mesh.addIndex(y * 82 + x); mesh.addIndex((y + 1) * 82 + x);
            }
        }
        ofLog() << "✅ Setup Concluído: Malha de 82x82 gerada com sucesso.";
    } else {
        ofLogError() << "❌ Falha ao carregar binário em: " << path;
    }
}

//--------------------------------------------------------------
void ofApp::update(){
     float t = ofGetElapsedTimef();
    // Usamos size_t para bater com o tipo de retorno da mesh
    for(size_t i = 0; i < mesh.getNumVertices(); i++){
        ofPoint v = mesh.getVertex(i);
        
        // Verifique se lerpReactivity foi redimensionado corretamente no setup
        float targetReactivity = mesh.getNormal(i).x;
        lerpReactivity[i] = ofLerp(lerpReactivity[i], targetReactivity, 0.05f);
        
        float breathe = sin(t * 2.0 + (v.x * 0.02)) * (lerpReactivity[i] * 80.0);
        v.z = breathe;
        mesh.setVertex(i, v);
    }   
} 


//--------------------------------------------------------------
void ofApp::draw(){
    cam.begin();
    ofDrawGrid(100, 10, false, false, true, false);
    mesh.draw();
    cam.end();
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
