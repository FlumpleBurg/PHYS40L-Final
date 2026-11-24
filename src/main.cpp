#define BACKGROUND_COLOR CLITERAL(Color){ 80, 80, 86, 255 }

#define WINDOW_W 800
#define WINDOW_H 600
#define SCALE_FACTOR 60

#define DELTA_TIME 0.03

#include <iostream>
#include <raylib.h>

class Cart {

public:

    // Calculation related stuff
    int id;

    // Physics related stuff
    float mass;
    Vector2 position; // Meters
    Vector2 size{0.161925, 0.09525}; // Meters

    // Display related stuff
    Color color;

    Vector2 onScreenPos;
    Vector2 onScreenSize;

    Cart(Color COLOR, Vector2 POSITION, float MASS, int ID) {

        id = ID;

        mass = MASS;

        color    = COLOR;
        position = POSITION;

        onScreenSize = onScreenSizeConversion(size);

    }

    void update() {

        // Physics related stuff
        switch (id) {

        case 0:
            position.x = position.x + 0.02f;
            break;

        case 1:
            position.x = position.x - 0.02f;
            break;

        default:
            std::cout << "Calculations for cart ID do not exist yet\n";
            break;

        }

        // Display related stuff
        onScreenPos = onScreenPositionConversion(position);

    }

private:

    Vector2 onScreenPositionConversion(Vector2 VECTOR) {

        Vector2 onScreenVector;
        onScreenVector.x =             ((VECTOR.x - (size.x / 2)) * SCALE_FACTOR) + (WINDOW_W / 2);
        onScreenVector.y = WINDOW_H - (((VECTOR.y + (size.y / 2)) * SCALE_FACTOR) + (WINDOW_H / 2));

        return onScreenVector;

    }

    Vector2 onScreenSizeConversion(Vector2 VECTOR) {

        Vector2 onScreenVector;
        onScreenVector.x = VECTOR.x * SCALE_FACTOR;
        onScreenVector.y = VECTOR.y * SCALE_FACTOR;

        return onScreenVector;

    }

};

int main() {

    InitWindow(WINDOW_W, WINDOW_H, "PHYS40L Final Model");

    SetTargetFPS(60);
    double lastTime = GetTime();

    // Initialize the carts
    Cart cart1{BLUE,  Vector2{-10, 0}, 0.0f, 0},
         cart2{GREEN, Vector2{10, 0}, 0.0f, 1};

    while(!WindowShouldClose()) {

        while (GetTime() - lastTime < DELTA_TIME) {

            // std::cout << GetTime() - lastTime << std::endl;

        }
        // std::cout << "next frame\n";
        lastTime = GetTime();

        cart1.update();
        cart2.update();

        BeginDrawing();

            ClearBackground(BACKGROUND_COLOR);

            // Axes
            DrawLineV(Vector2{0, WINDOW_H / 2}, Vector2{WINDOW_W, WINDOW_H / 2}, BLACK);
            DrawLineV(Vector2{WINDOW_W / 2, 0}, Vector2{WINDOW_W / 2, WINDOW_W}, BLACK);

            // Draw the carts
            DrawRectangleV(cart1.onScreenPos, cart1.onScreenSize, cart1.color);
            DrawRectangleV(cart2.onScreenPos, cart2.onScreenSize, cart2.color);
            std::cout << cart1.onScreenSize.x << ", " << cart1.onScreenSize.y << std::endl;
            std::cout << cart1.onScreenPos.x << ", " << cart1.onScreenPos.y << std::endl;

        EndDrawing();

    }

    CloseWindow();
    return 0;

}