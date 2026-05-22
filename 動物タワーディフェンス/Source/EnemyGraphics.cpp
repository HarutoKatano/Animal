#include "DxLib.h"
#include "EnemyGraphics.h"

int EnemyGraphics::sGraphHandle[static_cast<int>(EnemyType::Count)] = {};
int EnemyGraphics::sWidth[static_cast<int>(EnemyType::Count)] = {};
int EnemyGraphics::sHeight[static_cast<int>(EnemyType::Count)] = {};
bool EnemyGraphics::sInitialized = false;

// 敵画像
static const char* ENEMY_IMAGE_PATHS[][2] = {
    { "Resource/Enemy/elephant.png" },
    { "Resource/Enemy/Orca.png" },
    { "Resource/Enemy/Falcon.png" },
};

int EnemyGraphics::CreatePlaceholder(EnemyType type)
{
    const int w = 64;
    const int h = 64;

    int graph = MakeScreen(w, h, FALSE);
    if (graph == -1) return -1;

    int oldScreen = GetDrawScreen();
    SetDrawScreen(graph);

    int bodyColor = GetColor(160, 150, 140);
    switch (type) {
    case EnemyType::Elephant: bodyColor = GetColor(160, 150, 140); break;
    case EnemyType::Orca:     bodyColor = GetColor(40,  50,  60);  break;
    case EnemyType::Falcon:   bodyColor = GetColor(220, 170,  60);  break;
    default: break;
    }

    DrawBox(0, 0, w, h, bodyColor, TRUE);
    DrawCircle(w / 2, h / 2, 22, GetColor(255, 255, 255), TRUE);
    DrawCircle(w / 2 + 8, h / 2 - 6, 4, GetColor(30, 30, 30), TRUE);
    DrawCircle(w / 2 - 8, h / 2 - 6, 4, GetColor(30, 30, 30), TRUE);

    SetDrawScreen(oldScreen);
    return graph;
}

int EnemyGraphics::LoadOne(EnemyType type)
{
    int index = EnemyTypeToIndex(type);

    int graph = -1;
    for (int p = 0; p < 2; ++p) {
        graph = LoadGraph(ENEMY_IMAGE_PATHS[index][p]);
        if (graph != -1) break;
    }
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

void EnemyGraphics::LoadAll()
{
    if (sInitialized) return;

    for (int i = 0; i < static_cast<int>(EnemyType::Count); ++i) {
        EnemyType type = static_cast<EnemyType>(i);
        sGraphHandle[i] = LoadOne(type);
    }

    sInitialized = true;
}

void EnemyGraphics::ReleaseAll()
{
    if (!sInitialized) return;

    for (int i = 0; i < static_cast<int>(EnemyType::Count); ++i) {
        if (sGraphHandle[i] != -1) {
            DeleteGraph(sGraphHandle[i]);
            sGraphHandle[i] = -1;
        }
        sWidth[i] = 0;
        sHeight[i] = 0;
    }

    sInitialized = false;
}

bool EnemyGraphics::IsLoaded(EnemyType type)
{
    int index = EnemyTypeToIndex(type);
    return sGraphHandle[index] != -1;
}

int EnemyGraphics::GetHitRadius(EnemyType type)
{
    int index = EnemyTypeToIndex(type);
    int w = sWidth[index];
    int h = sHeight[index];
    if (w <= 0 || h <= 0) return 28;

    int half = (w > h) ? w / 2 : h / 2;
    if (half < 16) half = 16;
    return half;
}

void EnemyGraphics::Draw(EnemyType type, float cx, float cy)
{
    int index = EnemyTypeToIndex(type);
    int graph = sGraphHandle[index];
    if (graph == -1) return;

    // 拡大率1.0、回転0、cx,cy を中心に描画
    DrawRotaGraphF(cx, cy, 1.0f, 0.0f, graph, TRUE, TRUE);
}
