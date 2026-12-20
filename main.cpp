#include "raylib.h"
#include <string>
using namespace std;

// Maps each integer color code (0-8) to its Raylib Color
Color getPixelColor(int code)
{
    switch(code)
    {
        case 0: return Color{7, 23, 44, 255};
        case 1: return Color{255, 226, 41, 255};
        case 2: return Color{255, 174, 0, 255};
        case 3: return Color{120, 51, 28, 255};
        case 4: return Color{49, 187, 60, 255};
        case 5: return Color{8, 123, 48, 255};
        case 6: return Color{231, 108, 40, 255};
        case 7: return Color{164, 69, 34, 255};
        case 8: return Color{98, 200, 239, 255};
        default: return BLACK;
    }
}

int main()
{
    const int screenWidth = 1040;
    const int screenHeight = 760;

    const int GRID_SIZE = 24;
    const int NUM_COLORS = 9;

    InitWindow(screenWidth, screenHeight,
               "Sunflower Pixel Art Gallery");

    SetTargetFPS(60);

    // Student & card metadata
    string studentName = "Imama Mazhar";
    string rollNumber = "260201047";
    string section = "CS07B";
    string cardNumber = "CARD 01";

    string artworkTitle = "SUNFLOWER PIXEL GALLERY";
    string theme = "Nature - Pixel Art";

    // 1D string array storing color names matching codes 0-8
    string colorNames[NUM_COLORS] = {
        "Background",
        "Yellow",
        "Orange Yellow",
        "Brown",
        "Green",
        "Dark Green",
        "Terracotta",
        "Dark Terracotta",
        "Light Blue"
    };

    // 2D integer array storing the 24x24 sunflower artwork
    int art[GRID_SIZE][GRID_SIZE] = {
        {0,0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,0,0,0,0,8,0,0,0,0},
        {0,0,0,8,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,1,2,2,1,1,1,1,1,1,2,2,1,0,0,0,0,0,0},
        {0,0,0,0,0,1,1,2,2,3,3,3,3,3,3,2,2,1,1,0,8,0,0,0},
        {0,0,0,0,1,1,2,2,3,3,7,3,3,7,3,3,2,2,1,1,0,0,0,0},
        {0,0,0,0,1,1,2,2,3,7,3,3,3,3,7,3,2,2,1,1,0,0,0,0},
        {0,0,0,0,0,1,2,2,3,3,3,7,3,3,3,3,2,2,1,0,0,0,0,0},
        {0,0,0,0,0,1,2,2,3,3,3,3,7,3,3,3,2,2,1,0,0,0,0,0},
        {0,0,0,0,0,0,1,2,2,3,7,3,3,7,3,2,2,1,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,2,2,1,1,1,1,1,1,2,2,0,0,0,0,0,0,0},
        {0,0,8,0,0,0,0,0,1,1,1,1,1,1,1,1,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,0,4,4,0,0,0,0,0,0,0,0,8,0,0},
        {0,0,0,0,0,0,4,4,4,4,4,4,4,0,0,0,0,0,0,0,0,0,0,0},
        {0,0,0,0,4,5,4,4,4,4,4,4,4,4,4,4,4,5,4,0,0,0,0,0},
        {0,0,8,4,5,4,4,4,5,4,0,4,4,0,4,4,4,4,5,4,4,0,0,0},
        {0,0,0,0,4,5,4,4,5,4,0,4,4,0,4,5,4,5,4,4,0,0,0,0},
        {0,0,0,0,0,0,4,4,4,4,0,4,4,0,4,4,4,4,0,0,0,0,0,0},
        {0,0,0,0,0,0,6,6,6,6,6,6,6,6,6,6,6,6,0,0,0,0,0,0},
        {0,0,0,0,0,0,7,7,7,7,7,7,7,7,7,7,7,7,0,0,0,0,0,0},
        {0,0,0,0,0,0,6,7,6,6,6,6,6,6,6,6,7,6,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,7,6,6,6,6,6,6,6,6,7,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,7,6,6,6,6,6,6,6,6,7,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,7,6,6,6,6,6,6,6,6,7,0,0,0,0,0,0,0}
    };

    // Dynamically count how many pixels use each color code
    int counts[NUM_COLORS] = {0};

    for(int row = 0; row < GRID_SIZE; row++)
    {
        for(int col = 0; col < GRID_SIZE; col++)
        {
            int code = art[row][col];

            if(code >= 0 && code < NUM_COLORS)
            {
                counts[code]++;
            }
        }
    }

    int totalCells = GRID_SIZE * GRID_SIZE;
    int artworkPixels = totalCells - counts[0];
    int colorsUsed = 0;

    for(int i = 0; i < NUM_COLORS; i++)
    {
        if(counts[i] > 0)
        {
            colorsUsed++;
        }
    }

    // 5-box layout coordinates (uniform margins and gaps)
    const int outerMargin = 12;
    const int boxPad = 20;
    const int boxGap = 16;

    const int headerX = outerMargin + boxPad;
    const int headerY = outerMargin + boxPad;
    const int headerW = screenWidth - 2 * (outerMargin + boxPad);
    const int headerH = 92;

    const int middleY = headerY + headerH + boxGap;
    const int middleH = 532;

    const int canvasX = headerX;
    const int canvasW = 548;

    const int legendX = canvasX + canvasW + 18;
    const int legendW = headerX + headerW - legendX;

    const int footerX = headerX;
    const int footerY = middleY + middleH + boxGap;
    const int footerW = headerW;
    const int footerH = 40;

    // Centered pixel grid inside the canvas box
    const int cellSize = 19;
    const int gridPixelSize = GRID_SIZE * cellSize;
    const int gridX = canvasX + (canvasW - gridPixelSize) / 2;
    const int gridY = middleY + 54;

    // Theme palette
    Color background = Color{7, 23, 44, 255};
    Color borderColor = Color{49, 134, 200, 255};
    Color gridLineColor = Color{45, 80, 115, 255};
    Color swatchBorderColor = Color{160, 195, 225, 255};
    Color textColor = Color{220, 235, 255, 255};
    Color accentColor = Color{98, 200, 239, 255};

    while(!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(background);

        // 1. Outer Frame & Margins
        DrawRectangleLinesEx(
            Rectangle{(float)outerMargin, (float)outerMargin,
                      (float)(screenWidth - 2 * outerMargin),
                      (float)(screenHeight - 2 * outerMargin)},
            3,
            borderColor
        );

        // 2. Header Box (Top)
        DrawRectangleLinesEx(
            Rectangle{(float)headerX, (float)headerY, (float)headerW, (float)headerH},
            2,
            borderColor
        );

        int titleFontSize = 34;
        int titleWidth = MeasureText(artworkTitle.c_str(), titleFontSize);
        DrawText(
            artworkTitle.c_str(),
            headerX + (headerW - titleWidth) / 2,
            headerY + 14,
            titleFontSize,
            YELLOW
        );

        int themeFontSize = 20;
        string themeText = "Theme: " + theme + " (24x24 Color-by-Number)";
        int themeWidth = MeasureText(themeText.c_str(), themeFontSize);
        DrawText(
            themeText.c_str(),
            headerX + (headerW - themeWidth) / 2,
            headerY + 56,
            themeFontSize,
            accentColor
        );

        // 3. Pixel Art Canvas Box (Left)
        DrawRectangleLinesEx(
            Rectangle{(float)canvasX, (float)middleY, (float)canvasW, (float)middleH},
            2,
            borderColor
        );

        string canvasHeading = "24 x 24 PIXEL ART CANVAS";
        int canvasHeadingW = MeasureText(canvasHeading.c_str(), 20);
        DrawText(
            canvasHeading.c_str(),
            canvasX + (canvasW - canvasHeadingW) / 2,
            middleY + 18,
            20,
            textColor
        );

        // Render grid cell-by-cell with nested loops and switch-based color mapper
        for(int row = 0; row < GRID_SIZE; row++)
        {
            for(int col = 0; col < GRID_SIZE; col++)
            {
                int x = gridX + col * cellSize;
                int y = gridY + row * cellSize;

                Color pixelColor = getPixelColor(art[row][col]);

                DrawRectangle(x, y, cellSize, cellSize, pixelColor);
                DrawRectangleLines(x, y, cellSize, cellSize, gridLineColor);
            }
        }

        // Crisp border around the entire 24x24 pixel grid
        DrawRectangleLines(
            gridX, gridY,
            gridPixelSize, gridPixelSize,
            borderColor
        );

        // 4. Color Legend & Stats Box (Right)
        DrawRectangleLinesEx(
            Rectangle{(float)legendX, (float)middleY, (float)legendW, (float)middleH},
            2,
            borderColor
        );

        string legendHeading = "COLOR LEGEND & STATS";
        int legendHeadingW = MeasureText(legendHeading.c_str(), 20);
        DrawText(
            legendHeading.c_str(),
            legendX + (legendW - legendHeadingW) / 2,
            middleY + 18,
            20,
            textColor
        );

        // Loop-rendered color swatches, names, and dynamic pixel counts
        int swatchX = legendX + 28;
        int swatchSize = 26;
        int rowStartY = middleY + 56;
        int rowStep = 37;

        for(int i = 0; i < NUM_COLORS; i++)
        {
            int y = rowStartY + i * rowStep;

            DrawRectangle(swatchX, y, swatchSize, swatchSize, getPixelColor(i));
            DrawRectangleLines(swatchX, y, swatchSize, swatchSize, swatchBorderColor);

            DrawText(
                TextFormat("%d - %s", i, colorNames[i].c_str()),
                swatchX + swatchSize + 14,
                y + 4,
                17,
                textColor
            );

            int countWidth = MeasureText(TextFormat("%d px", counts[i]), 17);
            DrawText(
                TextFormat("%d px", counts[i]),
                legendX + legendW - 28 - countWidth,
                y + 4,
                17,
                accentColor
            );
        }

        int dividerY = middleY + 396;
        DrawLine(legendX + 26, dividerY, legendX + legendW - 26, dividerY, borderColor);

        DrawText(
            TextFormat("Total Grid Cells: %d", totalCells),
            swatchX,
            dividerY + 18,
            19,
            textColor
        );

        DrawText(
            TextFormat("Artwork Pixels (1-8): %d", artworkPixels),
            swatchX,
            dividerY + 52,
            19,
            textColor
        );

        DrawText(
            TextFormat("Colors Used: %d (Codes 0-8)", colorsUsed),
            swatchX,
            dividerY + 86,
            19,
            textColor
        );

        // 5. Footer Box (Bottom)
        DrawRectangleLinesEx(
            Rectangle{(float)footerX, (float)footerY, (float)footerW, (float)footerH},
            2,
            borderColor
        );

        int footerTextY = footerY + (footerH - 18) / 2;
        DrawText(
            TextFormat("Student: %s   |   Roll No: %s   |   Section: %s",
                       studentName.c_str(), rollNumber.c_str(), section.c_str()),
            footerX + 20,
            footerTextY,
            18,
            textColor
        );

        int cardW = MeasureText(cardNumber.c_str(), 18);
        DrawText(
            cardNumber.c_str(),
            footerX + footerW - 20 - cardW,
            footerTextY,
            18,
            YELLOW
        );

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
