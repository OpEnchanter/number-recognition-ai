#include <iostream> 
#include <algorithm>
#include <fstream>
#include <vector>
#include "raylib.h"
#include "json.hpp"

using json = nlohmann::json;
using namespace std;

float calculateNeuronResult(vector<float> weights, vector<float> values, float bias) {
    float result = bias;
    for (int i = 0; i<weights.size(); i++) {
        result += weights[i] * values[i];
    }

    return max(0.0f, result);
}

float predict(Image image) {
    ifstream modelDataFile("training_data.json");
    json modelData;
    modelDataFile >> modelData;

    // Load model constraints
    int nodesPerLayer = modelData["numNodes"];
    int numLayers = modelData["numLayers"];

    vector<vector<float>> weights;
    vector<float> biases;


    // Load model data from file
    for (int l = 0; l < numLayers; l++) {
        for (int n = 0; n < nodesPerLayer; n++) {
            weights.push_back(modelData["weights"].get<vector<float>>());
            biases.push_back(modelData["bias"]);
        }
    }

    // Load data from image
    Color* pixels = LoadImageColors(image);
    vector<float> data;
    for (int i = 0; i < image.width * image.height; i++) {
        data.push_back(pixels[i].r / 255);
    }

    vector<float> layerData = data;
    vector<float> newLayerData;

    for (int l = 0; l < numLayers; l++) {
        for (int n = 0; n < nodesPerLayer; n++) {
            newLayerData.push_back(calculateNeuronResult(weights[l*n], layerData, biases[l*n]));
        }
        layerData = newLayerData;
    }
}

void train(int nodesPerLayer, int numLayers) {

}

int main(int argc, char** argv) {
    cout << "Initializing Raylib!" << endl;
    InitWindow(520, 520, "Test");

    Image baseImage = GenImageColor(28, 28, BLACK);

    Texture2D tex = LoadTextureFromImage(baseImage);
    SetTextureFilter(tex, TEXTURE_FILTER_POINT);

    Vector2 mousePos = Vector2{round(GetMousePosition().x / 20), round(GetMousePosition().y / 20)};

    while (!WindowShouldClose()) {
        mousePos = Vector2{round(GetMousePosition().x / 20), round(GetMousePosition().y / 20)};

        if (IsMouseButtonDown(0)) {
            ImageDrawCircle(&baseImage, mousePos.x, mousePos.y, 1, WHITE);
        }
        UpdateTexture(tex, baseImage.data);

        BeginDrawing();
        ClearBackground(BLACK);

        DrawTextureEx(tex, {0,0}, 0, 20, WHITE);

        EndDrawing();
    }

    UnloadTexture(tex);
    UnloadImage(baseImage);

    CloseWindow();
    return 0;
}
