#include <raylib.h>
#include <iostream>

#define WIDTH 2355
#define HEIGHT 1200
float width = 1200.0f;

//TODO

// camara para enseñar el ultimo cuadrado
// pantalla se adapta al tamaño del ultimo cuadrado, estando centrado
// elegir manualmente el numero de cuadrados de fibonacci


int fibonacci(int num) {
    int x = 0;
    int y = 1;
    if (num == 0) {
        return 1;
    }

    for (int i = 0; i <= num - 1; i++) {
        x += y;
        y = x - y;
    }
    return x;
}


float drawFibonacci(int count) {
    
    int startXPosition = GetScreenWidth() / 2 ;
    int startYPosition = GetScreenHeight() / 2;
    int size = 35;
    
    // 0 abajo
    // 1 derecha
    // 2 arriba
    // 3 izquierda

    for (int i = 0; i <= count; i++) {
        if (i == 0) {
            DrawRectangle(startXPosition, startYPosition, fibonacci(i) * size, fibonacci(i) * size, DARKGRAY);
            Vector2 center = { startXPosition + size, startYPosition };
            DrawCircleSectorLines(center, fibonacci(i + 1) * size, 180, 90, 100, RED);
        }
        if (i % 4 == 0 and i != 0) {
            DrawRectangle(startXPosition , startYPosition + fibonacci(i )* size, fibonacci(i + 1) * size, fibonacci(i + 1) * size, DARKGRAY);
            Vector2 center = { startXPosition + fibonacci(i+1) * size, startYPosition + size * fibonacci(i)};
            DrawCircleSectorLines(center, fibonacci(i + 1) * size, 90, 180, 100, RED);
        }
        if (i % 4 == 1) {
            DrawRectangle(startXPosition + fibonacci(i) * size, startYPosition, fibonacci(i + 1) * size, fibonacci(i + 1) * size, DARKGRAY);
            Vector2 center = { startXPosition + fibonacci(i) * size , startYPosition };
            DrawCircleSectorLines(center, fibonacci(i + 1) * size, 0, 90, 100, RED);
        }
        if (i % 4 == 2) {
            DrawRectangle(startXPosition, startYPosition - fibonacci(i + 1) * size, fibonacci(i + 1) * size, fibonacci(i + 1) * size, DARKGRAY);
            Vector2 center = { startXPosition, startYPosition};
            DrawCircleSectorLines(center, fibonacci(i+1) * size, 270, 360, 100, RED);
         

        }
        if (i % 4 == 3) {
            DrawRectangle(startXPosition - size * fibonacci(i + 1), startYPosition - fibonacci(i) * size, fibonacci(i + 1) * size, fibonacci(i + 1) * size, DARKGRAY);
            // no tengo la menor idea de por que funciona
            Vector2 center = { startXPosition, startYPosition + size *fibonacci(i-1)};
            DrawCircleSectorLines(center, fibonacci(i + 1) * size, 270, 180, 100, RED);
            startXPosition = startXPosition - fibonacci(i + 1) * size ;
            startYPosition = startYPosition - fibonacci(i) * size;
            
        }
        if (i == count) {
            return startXPosition * 2 - fibonacci(i + 1) * size;
        }
    }
}

int main() {
    InitWindow(WIDTH, HEIGHT, "Fibonacci");
    
    Camera2D camera = { 0 };
    float screenWidth = GetScreenWidth() / 2;
    float screenHeight = GetScreenHeight() / 2;
    camera.target = Vector2{ screenWidth, screenHeight };
    camera.rotation = 0.0f;
    camera.zoom = drawFibonacci(10);

    SetTargetFPS(60);

    //std::cout << fibonacci(3);
    std::cout << drawFibonacci(10);
    
    
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        drawFibonacci(8);
        EndDrawing();
    }
    
    CloseWindow();

    return 0;
}