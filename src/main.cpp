#define BACKGROUND_COLOR CLITERAL(Color){ 80, 80, 86, 255 }

#define WINDOW_W 800
#define WINDOW_H 600
#define SCALE_FACTOR 150

#define DELTA_TIME 0.03
#define GRAVITY 9.8

#include <iostream>
#include <raylib.h>

float physicsTime = 0.0f;

// This is a really hacky way of doing this but I'm gonna make it work
bool postCollision = false;

class Cart {

public:

    // Calculation related stuff
    int id;

    // Physics related stuff
    float mass;
    float velocity = 0.0f;
    float acceleration = 5.0f;
    Vector2 position; // Meters
    Vector2 size{0.161925, 0.09525}; // Meters

    float data[168] = {0.182819, 0.183162, 0.183162, 0.1829905, 0.183162, 0.183162, 0.1829905, 0.183162, 0.1829905, 0.1833335, 0.1829905, 0.1833335, 0.183162, 0.1829905, 0.183162, 0.1829905, 0.1833335, 0.1829905, 0.1833335, 0.183162, 0.1829905, 0.1833335, 0.1829905, 0.1833335, 0.1775025, 0.1778455, 0.1761305, 0.176988, 0.1781885, 0.17836, 0.1802465, 0.1812755, 0.180418, 0.181104, 0.1778455, 0.1764735, 0.1775025, 0.1778455, 0.1764735, 0.1805895, 0.1888215, 0.1973965, 0.2056285, 0.213689, 0.2224355, 0.2306675, 0.2392425, 0.247303, 0.255878, 0.2639385, 0.2721705, 0.280574, 0.288806, 0.2972095, 0.30527, 0.3140165, 0.3201905, 0.320362, 0.323449, 0.3249925, 0.3273935, 0.3291085, 0.331338, 0.3328815, 0.3345965, 0.336826, 0.338541, 0.340599, 0.3421425, 0.344029, 0.345744, 0.3472875, 0.349174, 0.350889, 0.352947, 0.354319, 0.3562055, 0.3579205, 0.359464, 0.3613505, 0.3627225, 0.364609, 0.365981, 0.3678675, 0.369068, 0.3709545, 0.372498, 0.37387, 0.375585, 0.376957, 0.378672, 0.3798725, 0.3815875, 0.382788, 0.38416, 0.3857035, 0.3870755, 0.388619, 0.3898195, 0.391363, 0.3925635, 0.3935925, 0.395479, 0.3966795, 0.398223, 0.399595, 0.4011385, 0.401996, 0.403025, 0.4042255, 0.4052545, 0.4066265, 0.4076555, 0.408856, 0.4097135, 0.410914, 0.4117715, 0.4124575, 0.4134865, 0.414344, 0.415373, 0.4158875, 0.416745, 0.4176025, 0.418117, 0.419146, 0.419489, 0.4203465, 0.4206895, 0.421547, 0.42189, 0.422233, 0.4227475, 0.422919, 0.423605, 0.423605, 0.424291, 0.4244625, 0.4244625, 0.424977, 0.424977, 0.4251485, 0.424977, 0.4254915, 0.4251485, 0.4251485, 0.42532, 0.4251485, 0.4254915, 0.42532, 0.4254915, 0.4254915, 0.4254915, 0.4254915, 0.42532, 0.4254915, 0.42532, 0.42532, 0.42532, 0.425663, 0.4254915, 0.42532, 0.4254915, 0.42532, 0.4254915, 0.42532};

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
            if (!postCollision) {

                position.x += 1.0f * DELTA_TIME;

            } else {

                position.x += -1.0f * DELTA_TIME;

            }
            break;

        case 1:
            if (!postCollision) {

                position.x += -1.0f * DELTA_TIME;

            } else {

                position.x += 1.0f * DELTA_TIME;

            }
            // velocity += -GRAVITY * DELTA_TIME;
            // position.y += velocity * DELTA_TIME;
            // std::cout << "Acceleration: " << -GRAVITY << " Velocity: " << velocity << std::endl;
            break;

        case 2:
            position.x = data[static_cast<int>(physicsTime / DELTA_TIME)];
            std::cout << static_cast<int>(physicsTime / DELTA_TIME) << std::endl;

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

void detectCollision(Cart CART1, Cart CART2) {

    if ((CART1.position.x + (CART1.size.x / 2)) >= (CART2.position.x - (CART2.size.x / 2))) {
        
        postCollision = true;   

    }

}

Vector2 onScreenPositionConversion(Vector2 VECTOR) {

    Vector2 onScreenVector;
    onScreenVector.x =            (VECTOR.x * SCALE_FACTOR) + (WINDOW_W / 2);
    onScreenVector.y =  (VECTOR.y * SCALE_FACTOR) + (WINDOW_H / 2);

    return onScreenVector;

}

int main() {

    InitWindow(WINDOW_W, WINDOW_H, "PHYS40L Final Model");

    SetTargetFPS(60);
    double lastTime = GetTime();

    // Initialize the carts
    Cart cart1{BLUE,   Vector2{-2, -0.05}, 0.0f, 0},
         cart2{GREEN,  Vector2{ 2, -0.05}, 0.0f, 1},
         cart3{RED,    Vector2{-2,  0.05}, 0.0f, 2},
         cart4{ORANGE, Vector2{ 2,  0.05}, 0.0f, 2};

    while(!WindowShouldClose()) {

        physicsTime += DELTA_TIME;
        while (GetTime() - lastTime < DELTA_TIME) {

            // std::cout << GetTime() - lastTime << std::endl;

        }
        // std::cout << (GetTime() - lastTime) << std::endl;
        lastTime = GetTime();
        // std::cout << physicsTime << std::endl;

        detectCollision(cart1, cart2);
        cart1.update();
        cart2.update();
        cart3.update();
        cart4.update();

        BeginDrawing();

            ClearBackground(BACKGROUND_COLOR);

            // Axes
            DrawLineV(Vector2{0, WINDOW_H / 2}, Vector2{WINDOW_W, WINDOW_H / 2}, BLACK);
            DrawLineV(Vector2{WINDOW_W / 2, 0}, Vector2{WINDOW_W / 2, WINDOW_W}, BLACK);

            for (float i = -10; i <= 10; i++) {

                DrawLineV(onScreenPositionConversion(Vector2{i, -0.03}), onScreenPositionConversion(Vector2{i, 0.03}), BLACK);
                DrawLineV(onScreenPositionConversion(Vector2{-0.03, i}), onScreenPositionConversion(Vector2{0.03, i}), BLACK);
                // std::cout << "Start: <" << onScreenPositionConversion(Vector2{i, -2}).x << ", " << onScreenPositionConversion(Vector2{i, -2}).y;

            }

            // Draw the carts
            //DrawRectangleV(cart1.onScreenPos, cart1.onScreenSize, cart1.color);
            //DrawRectangleV(cart2.onScreenPos, cart2.onScreenSize, cart2.color);
            DrawRectangleV(cart3.onScreenPos, cart3.onScreenSize, cart3.color);
            //DrawRectangleV(cart4.onScreenPos, cart4.onScreenSize, cart4.color);
            // std::cout << cart1.onScreenSize.x << ", " << cart1.onScreenSize.y << std::endl;
            // std::cout << cart1.onScreenPos.x << ", " << cart1.onScreenPos.y << std::endl;

        EndDrawing();

    }

    CloseWindow();
    return 0;

}