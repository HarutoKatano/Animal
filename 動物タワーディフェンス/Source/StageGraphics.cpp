#include "DxLib.h"
#include "StageGraphics.h"

static const int SCREEN_W = 1280;
static const int SCREEN_H = 720;

// 画面中央(360)より少し下を地面の表面とする
static const int GROUND_SURFACE_Y = 420;

int StageGraphics::sGroundHandle[3] = { -1, -1, -1 };
bool StageGraphics::sInitialized = false;

int StageGraphics::GetGroundSurfaceY()
{
    return GROUND_SURFACE_Y;
}

int StageGraphics::CreatePlaceholderGround(StageKind kind)
{
    const int w = 128;
    const int h = 64;
    int graph = MakeScreen(w, h, FALSE);
    if (graph == -1) return -1;

    int old = GetDrawScreen();
    SetDrawScreen(graph);

    int topColor = GetColor(90, 140, 60);
    int bottomColor = GetColor(60, 100, 40);
    switch (kind) {
    case StageKind::Ground:
        topColor = GetColor(100, 160, 70);
        bottomColor = GetColor(70, 110, 50);
        break;
    case StageKind::Sea:
        topColor = GetColor(50, 120, 160);
        bottomColor = GetColor(30, 80, 120);
        break;
    case StageKind::Sky:
        topColor = GetColor(200, 200, 210);
        bottomColor = GetColor(160, 170, 190);
        break;
    }

    DrawBox(0, 0, w, h / 2, topColor, TRUE);
    DrawBox(0, h / 2, w, h, bottomColor, TRUE);
    DrawLine(0, 0, w, 0, GetColor(255, 255, 255));

    SetDrawScreen(old);
    return graph;
}

int StageGraphics::LoadGroundImage(StageKind kind, const char* pathPrimary, const char* pathAlt)
{
    int graph = LoadGraph(pathPrimary);
    if (graph == -1 && pathAlt != nullptr) {
        graph = LoadGraph(pathAlt);
    }
    if (graph == -1) {
        graph = CreatePlaceholderGround(kind);
    }
    return graph;
}

void StageGraphics::LoadAll()
{
    if (sInitialized) return;

    sGroundHandle[static_cast<int>(StageKind::Ground)] =
        LoadGroundImage(StageKind::Ground,
            "Resource/Stage/ground.png",
            "Resource/Stage/ground_grass.png");

    sGroundHandle[static_cast<int>(StageKind::Sea)] =
        LoadGroundImage(StageKind::Sea,
            "Resource/Stage/sea_ground.png",
            "Resource/Stage/sea.png");

    sGroundHandle[static_cast<int>(StageKind::Sky)] =
        LoadGroundImage(StageKind::Sky,
            "Resource/Stage/sky_ground.png",
            "Resource/Stage/sky.png");

    sInitialized = true;
}

void StageGraphics::ReleaseAll()
{
    if (!sInitialized) return;

    for (int i = 0; i < 3; ++i) {
        if (sGroundHandle[i] != -1) {
            DeleteGraph(sGroundHandle[i]);
            sGroundHandle[i] = -1;
        }
    }
    sInitialized = false;
}

void StageGraphics::DrawBackground(StageKind kind)
{
    int skyColor = GetColor(135, 200, 235);
    switch (kind) {
    case StageKind::Ground: skyColor = GetColor(130, 200, 255); break;
    case StageKind::Sea:    skyColor = GetColor(80,  160, 220); break;
    case StageKind::Sky:    skyColor = GetColor(100, 180, 255); break;
    }

    DrawBox(0, 0, SCREEN_W, GROUND_SURFACE_Y, skyColor, TRUE);
}

void StageGraphics::DrawGroundStrip(StageKind kind)
{
    int index = static_cast<int>(kind);
    int graph = sGroundHandle[index];

    if (graph != -1) {
        // 地面画像を画面下まで伸ばして描画
        DrawExtendGraph(0, GROUND_SURFACE_Y, SCREEN_W, SCREEN_H, graph, FALSE);
    } else {
        int groundColor = GetColor(80, 120, 50);
        if (kind == StageKind::Sea) groundColor = GetColor(40, 90, 130);
        if (kind == StageKind::Sky) groundColor = GetColor(180, 190, 200);
        DrawBox(0, GROUND_SURFACE_Y, SCREEN_W, SCREEN_H, groundColor, TRUE);
    }

    // 地面の境界線（表面）
    int lineColor = GetColor(50, 80, 30);
    if (kind == StageKind::Sea) lineColor = GetColor(20, 60, 90);
    if (kind == StageKind::Sky) lineColor = GetColor(140, 150, 160);
    DrawLine(0, GROUND_SURFACE_Y, SCREEN_W, GROUND_SURFACE_Y, lineColor);
}

void StageGraphics::DrawStage(StageKind kind)
{
    DrawBackground(kind);
    DrawGroundStrip(kind);
}
