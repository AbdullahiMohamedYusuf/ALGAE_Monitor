#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

void draw_sensor_bar(const char *label, const char *unit, int *level, int maxLevel,
                     float *timer, int y)
{
    // Animate
    if (*timer > 0.0f)
    {
        *timer -= GetFrameTime();
        *level += 1;
    }

    if (*level < 0)
        *level = 0;
    if (*level > maxLevel)
        *level = maxLevel;

    float pct = (float)*level / (float)maxLevel;
    int fillWidth = (int)(390 * pct);

    Color barColor;
    if (pct < 0.4f)
        barColor = GREEN;
    else if (pct < 0.7f)
        barColor = YELLOW;
    else
        barColor = RED;

    DrawText(label, 50, y - 22, 18, (Color){180, 180, 200, 255});
    DrawText(TextFormat("%d %s", *level, unit), 460, y - 22, 18, barColor);

    DrawRectangleLinesEx((Rectangle){50, y, 430, 36}, 2, (Color){180, 180, 180, 200});
    DrawRectangle(51, y + 1, 428, 34, (Color){20, 20, 30, 255});

    int blockSize = 12, gap = 3, padding = 4;
    int totalBlocks = (430 - padding * 2) / (blockSize + gap);
    int filledBlocks = (int)(totalBlocks * pct);

    for (int i = 0; i < totalBlocks; i++)
    {
        int bx = 50 + padding + i * (blockSize + gap);
        int by = y + padding;
        int bh = 36 - padding * 2;
        if (i < filledBlocks)
        {
            DrawRectangle(bx, by, blockSize, bh, barColor);
            DrawRectangle(bx, by, blockSize, 3, (Color){255, 255, 255, 60});
        }
        else
        {
            DrawRectangle(bx, by, blockSize, bh, (Color){255, 255, 255, 12});
        }
    }

    // + / - buttons
    if (GuiButton((Rectangle){490, y, 36, 36}, "+") && *level < maxLevel)
    {
        *timer = 0.5f;
    }
    if (GuiButton((Rectangle){532, y, 36, 36}, "-") && *level > 0)
    {
        *level -= 10;
        if (*level < 0)
            *level = 0;
    }
}

void draw_threat_meter(float threat)
{
    int x = 660, y = 80, w = 100, h = 390;
    DrawText("TOTAL", x + 10, y - 55, 18, WHITE);
    DrawText("THREAT", x + 5, y - 35, 18, WHITE);

    DrawRectangleLinesEx((Rectangle){x, y, w, h}, 2, (Color){180, 180, 180, 200});
    DrawRectangle(x + 1, y + 1, w - 2, h - 2, (Color){20, 20, 30, 255});

    int blockSize = 14, gap = 3, padding = 5;
    int totalBlocks = (h - padding * 2) / (blockSize + gap);
    int filledBlocks = (int)(totalBlocks * threat);

    for (int i = 0; i < totalBlocks; i++)
    {
        int bx = x + padding;
        int by = y + h - padding - (i + 1) * (blockSize + gap);
        int bw = w - padding * 2;

        if (i < filledBlocks)
        {
            float t = (float)i / totalBlocks;
            Color c;
            if (t < 0.5f)
                c = (Color){(unsigned char)(t * 2 * 255), 200, 50, 255};
            else
                c = (Color){255, (unsigned char)((1.0f - (t - 0.5f) * 2) * 200), 50, 255};
            DrawRectangle(bx, by, bw, blockSize, c);
            DrawRectangle(bx, by, bw, 3, (Color){255, 255, 255, 50});
        }
        else
        {
            DrawRectangle(bx, by, bw, blockSize, (Color){255, 255, 255, 12});
        }
    }

    Color tc = threat > 0.7f ? RED : threat > 0.4f ? YELLOW
                                                   : GREEN;
    DrawText(TextFormat("%.0f%%", threat * 100), x + 22, y + h + 10, 22, tc);
}

int main()
{
    InitWindow(800, 520, "Algae-Halt | Water Monitor");
    SetTargetFPS(60);

    int ph_level = 30, ph_target = 30;
    float ph_timer = 0.0f;

    int al_level = 50, al_target = 50;
    float al_timer = 0.0f;

    int tmp_level = 20, tmp_target = 20;
    float tmp_timer = 0.0f;

    int trb_level = 10, trb_target = 10;
    float trb_timer = 0.0f;

    float time = 0.0f;

    while (!WindowShouldClose())
    {
        time += GetFrameTime();

        float threat = ((float)ph_level / 100.0f +
                        (float)al_level / 100.0f +
                        (float)tmp_level / 100.0f +
                        (float)trb_level / 100.0f) /
                       4.0f;

        BeginDrawing();
        ClearBackground((Color){12, 12, 18, 255});

        for (int gx = 0; gx < 800; gx += 40)
            DrawLine(gx, 0, gx, 520, (Color){255, 255, 255, 8});
        for (int gy = 0; gy < 520; gy += 40)
            DrawLine(0, gy, 800, gy, (Color){255, 255, 255, 8});

        DrawText("ALGAE-HALT", 50, 15, 30, WHITE);
        DrawText("WATER QUALITY MONITOR v0.1", 50, 48, 13, (Color){100, 100, 120, 255});
        DrawLine(50, 68, 580, 68, (Color){255, 255, 255, 40});

        draw_sensor_bar("pH LEVEL", "pH", &ph_level, 100, &ph_timer, 90);
        draw_sensor_bar("ALUMINIUM", "ppb", &al_level, 100, &al_timer, 175);
        draw_sensor_bar("TEMPERATURE", "C", &tmp_level, 100, &tmp_timer, 260);
        draw_sensor_bar("TURBIDITY", "NTU", &trb_level, 100, &trb_timer, 345);

        DrawLine(50, 405, 580, 405, (Color){255, 255, 255, 40});
        const char *status = threat > 0.7f ? "STATUS: DANGER" : threat > 0.4f ? "STATUS: WARNING"
                                                                              : "STATUS: NOMINAL";
        Color sc = threat > 0.7f ? RED : threat > 0.4f ? YELLOW
                                                       : GREEN;
        DrawText(status, 50, 418, 18, sc);
        DrawText("LAKE MALAREN - NODE 01", 50, 442, 13, (Color){80, 80, 100, 255});
        DrawText(TextFormat("UPTIME: %.0fs", time), 50, 460, 13, (Color){80, 80, 100, 255});

        draw_threat_meter(threat);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}