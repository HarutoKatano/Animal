#include "DxLib.h"
#include "PlayerGraphics.h"

int PlayerGraphics::sGraphHandle[static_cast<int>(PlayerType::Count)] = {};
int PlayerGraphics::sWidth[static_cast<int>(PlayerType::Count)] = {};
int PlayerGraphics::sHeight[static_cast<int>(PlayerType::Count)] = {};
bool PlayerGraphics::sInitialized = false;

//ÉvÉåÉCÉÑÅ[âÊëú
static const char* PLAYER_IMAGE_PATHS[] = {
    {  "Resource/Player/sloth.png"},
    {  "Resource/Player/hamster.png"},
    {  "Resource/Player/seaHorse.png"},
    {  "Resource/Player/ashika.png"},
    {  "Resource/Player/pigeon.png" },
    {  "Resource/Player/chun.png" },
};

int PlayerGraphics::CreatePlaceholder(PlayerType type)
{
    const int w = 64;
    const int h = 64;

    int graph = MakeScreen(w, h, FALSE);
    if (graph == -1) return -1;

    int oldScreen = GetDrawScreen();
    SetDrawScreen(graph);

    int bodyColor = GetColor(160, 150, 140);
    switch (type) {
    case PlayerType::Sloth : bodyColor = GetColor(160, 150, 140); break;
    case PlayerType::Hamster : bodyColor = GetColor(160, 150, 140); break;
    case PlayerType::Seahorse :     bodyColor = GetColor(40, 50, 60);  break;
    case PlayerType::Ashika :     bodyColor = GetColor(40, 50, 60);  break;
    case PlayerType::Pigeon:   bodyColor = GetColor(220, 170, 60);  break;
    case PlayerType::Chun:     bodyColor = GetColor(40, 50, 60);  break;
    default: break;
    }

    DrawBox(0, 0, w, h, bodyColor, TRUE);
    DrawCircle(w / 2, h / 2, 22, GetColor(255, 255, 255), TRUE);
    DrawCircle(w / 2 + 8, h / 2 - 6, 4, GetColor(30, 30, 30), TRUE);
    DrawCircle(w / 2 - 8, h / 2 - 6, 4, GetColor(30, 30, 30), TRUE);

    SetDrawScreen(oldScreen);
    return graph;
}

int PlayerGraphics::LoadOne(PlayerType type)
{
    int index = PlayerTypeToIndex(type);

    int graph = LoadGraph(PLAYER_IMAGE_PATHS[index]);
        
    if (graph != -1) {
        GetGraphSize(graph, &sWidth[index], &sHeight[index]);
        return graph;
    }

    graph = CreatePlaceholder(type);
    if (graph != -1) {
        sWidth[index] = 64;
        sHeight[index] = 64;
    }
    return graph;
}

void PlayerGraphics::LoadAll()
{
    if (sInitialized) return;

    for (int i = 0; i < static_cast<int>(PlayerType::Count); ++i) {
        PlayerType type = static_cast<PlayerType>(i);
        sGraphHandle[i] = LoadOne(type);
    }

    sInitialized = true;
}

void PlayerGraphics::ReleaseAll()
{
    if (!sInitialized) return;

    for (int i = 0; i < static_cast<int>(PlayerType::Count); ++i) {
        if (sGraphHandle[i] != -1) {
            DeleteGraph(sGraphHandle[i]);
            sGraphHandle[i] = -1;
        }
        sWidth[i] = 0;
        sHeight[i] = 0;
    }

    sInitialized = false;
}

bool PlayerGraphics::IsLoaded(PlayerType type)
{
    int index = PlayerTypeToIndex(type);
    return sGraphHandle[index] != -1;
}

int PlayerGraphics::GetHitRadius(PlayerType type)
{
    int index = PlayerTypeToIndex(type);
    int w = sWidth[index];
    int h = sHeight[index];
    if (w <= 0 || h <= 0) return 28;

    int half = (w > h) ? w / 2 : h / 2;
    if (half < 16) half = 16;
    return half;
}

void PlayerGraphics::Draw(PlayerType type, float cx, float cy)
{
    int index = PlayerTypeToIndex(type);
    int graph = sGraphHandle[index];
    if (graph == -1) return;

    // ägëÂó¶1.0ÅAâÒì]0ÅAcx,cy ÇíÜêSÇ…ï`âÊ
    DrawRotaGraphF(cx, cy, 1.0f, 0.0f, graph, TRUE, TRUE);
}
