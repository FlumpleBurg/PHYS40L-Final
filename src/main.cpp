#define BACKGROUND_COLOR CLITERAL(Color){ 24, 24, 24, 255 }
#define CART_COLOR_1 CLITERAL(Color){ 119, 202, 200, 255 }
#define CART_COLOR_2 CLITERAL(Color){ 172, 66, 66, 255 }
#define CART_COLOR_3 CLITERAL(Color){ 144, 169, 89, 255 }
#define MAIN_COLOR CLITERAL(Color){ 216, 216, 216, 255}
#define SECONDARY_COLOR CLITERAL(Color){ 168, 168, 168, 255}

#define WINDOW_W 1200
#define WINDOW_H 800
#define SCALE_FACTOR 1200
#define VIEWPORT_OFFSET_H -200
#define VIEWPORT_OFFSET_V 0

#define DELTA_TIME 0.03 // seconds
#define GRAVITY 9.8 // m/s^2
#define FRICTION_COEFF -0.04
#define FRICTION_FORCE_INIT -0.02834072788
#define FRICTION_FORCE_FINAL -0.02506254676

#define CART_WIDTH 0.161925 // meters
#define CART_HEIGHT 0.09525 // meters

#define CART_MODEL_A_MASS 0.4954 // kilograms
#define CART_MODEL_B_MASS 1.4359 // kilograms
#define CART_MODEL_INIT_VEL 0.281069444444 // m/s
#define CART_MODEL_HIT_POS 0.320362 // meters

#include <iostream>
#include <format>
#include <string>
#include <fstream>
#include <vector>
#include <raylib.h>

float physicsTime = 0.0f;

// This is a really hacky way of doing this but I'm gonna make it work
bool postCollisionExp = false;
float velocityDeltasExp[3] = {0.07073289252, 0.06928811728, 0.00144477524};
std::string velocityLabelExp = std::to_string(velocityDeltasExp[0]) + "m/s -> " + std::to_string(velocityDeltasExp[1]) + "m/s | Δ" + std::to_string(velocityDeltasExp[2]) + "m/s";
bool postCollisionMod = false;
float velocityDeltasMod[3];
std::string velocityLabelMod = "";
float expX = 0.0f;
float modX = 0.0f;

int i = 1;

std::vector<float> ticks1, ticks2;

class Cart {

public:

    // Calculation related stuff
    int id;

    // Physics related stuff
    float velocity = CART_MODEL_INIT_VEL;
    float acceleration = FRICTION_COEFF * CART_MODEL_A_MASS;
    Vector2 position; // Meters

    bool ihateeverything = false;

    float data[122] = {0.2224355, 0.2306675, 0.2392425, 0.247303, 0.255878, 0.2639385, 0.2721705, 0.280574, 0.288806, 0.2972095, 0.30527, 0.3140165, 0.3201905, 0.320362, 0.323449, 0.3249925, 0.3273935, 0.3291085, 0.331338, 0.3328815, 0.3345965, 0.336826, 0.338541, 0.340599, 0.3421425, 0.344029, 0.345744, 0.3472875, 0.349174, 0.350889, 0.352947, 0.354319, 0.3562055, 0.3579205, 0.359464, 0.3613505, 0.3627225, 0.364609, 0.365981, 0.3678675, 0.369068, 0.3709545, 0.372498, 0.37387, 0.375585, 0.376957, 0.378672, 0.3798725, 0.3815875, 0.382788, 0.38416, 0.3857035, 0.3870755, 0.388619, 0.3898195, 0.391363, 0.3925635, 0.3935925, 0.395479, 0.3966795, 0.398223, 0.399595, 0.4011385, 0.401996, 0.403025, 0.4042255, 0.4052545, 0.4066265, 0.4076555, 0.408856, 0.4097135, 0.410914, 0.4117715, 0.4124575, 0.4134865, 0.414344, 0.415373, 0.4158875, 0.416745, 0.4176025, 0.418117, 0.419146, 0.419489, 0.4203465, 0.4206895, 0.421547, 0.42189, 0.422233, 0.4227475, 0.422919, 0.423605, 0.423605, 0.424291, 0.4244625, 0.4244625, 0.424977, 0.424977, 0.4251485, 0.424977, 0.4254915, 0.4251485, 0.4251485, 0.42532, 0.4251485, 0.4254915, 0.42532, 0.4254915, 0.4254915, 0.4254915, 0.4254915, 0.42532, 0.4254915, 0.42532, 0.42532, 0.42532, 0.425663, 0.4254915, 0.42532, 0.4254915, 0.42532, 0.4254915, 0.42532};

    // Display related stuff
    Color color;

    Vector2 onScreenPos;
    Vector2 onScreenSize;

    Cart(Color COLOR, Vector2 POSITION, int ID) {

        id = ID;

        color    = COLOR;
        position = POSITION;

        onScreenSize = onScreenSizeConversion(Vector2{CART_WIDTH, CART_HEIGHT});

    }

    void update() {

        // Physics related stuff
        float iminpain = position.x;
        switch (id) {

        case 0:
            // position.x = data[static_cast<int>(physicsTime / DELTA_TIME)];
            
            position.x = data[i] - data[0];
            velocity = (position.x - iminpain) / DELTA_TIME;
            // std::cout << static_cast<int>(physicsTime / DELTA_TIME) << std::endl;
            expX = position.x;
            // std::cout << velocity << std::endl;

            if (i % 5 == 0) ticks1.push_back(position.x);
            break;
            

        case 1:
            if (!ihateeverything && postCollisionMod) {

                std::cout << velocity << "m/s -> ";

                velocity = (velocity * CART_MODEL_A_MASS) / (CART_MODEL_A_MASS + CART_MODEL_B_MASS);

                std::cout << velocity << "m/s" << std::endl;

                ihateeverything = true;

            }

            if (!postCollisionMod) {

                // position.x += 0.5 * FRICTION_COEFF * GRAVITY * DELTA_TIME * DELTA_TIME + velocity * DELTA_TIME;
                velocity += acceleration * DELTA_TIME;
                position.x += velocity * DELTA_TIME;
                // position.x += -0.04*DELTA_TIME*DELTA_TIME + velocity * DELTA_TIME;

            } else {

                // position.x += 0.5 * 4 * FRICTION_COEFF * GRAVITY * DELTA_TIME * DELTA_TIME + velocity * DELTA_TIME;
                velocity += acceleration * DELTA_TIME;
                position.x += velocity * DELTA_TIME;
                // std::cout << (-0.03 * physicsTime * physicsTime + velocity * physicsTime) / physicsTime << std::endl;
                // position.x += -0.03 * DELTA_TIME*DELTA_TIME;

            }
            // std::cout << "Acceleration: " << acceleration << " Velocity: " << velocity << " Position: " << position.x << std::endl;
            modX = position.x;
            if (velocity <= 0.0f) acceleration = 0.0f;

            if (i % 5 == 0) ticks2.push_back(position.x);
            break;

        case 2:
            if (postCollisionExp) {

                
                position.x = expX + CART_WIDTH;
                velocity = (position.x - iminpain) / DELTA_TIME;

            } else {

                velocity = 0.0f;

            }
            break;

        case 3:
            if (postCollisionMod) {

                
                position.x = modX + CART_WIDTH;
                velocity = (position.x - iminpain) / DELTA_TIME;

            } else {

                velocity = 0.0f;

            }
            break;

        default:
            std::cout << "Calculations for cart ID do not exist yet\n";
            break;

        }

        // Display related stuff
        onScreenPos = onScreenPositionConversion(position);

    }

    void draw() {

        std::string cartLabel;
        std::string velocityData;

        switch (id) {

        case 0:
            if (!postCollisionExp) {

                velocityData = std::to_string(velocity) + "m/s";

            } else {

                velocityData = velocityLabelExp;

            }

            cartLabel = std::to_string(CART_MODEL_A_MASS) + "g";
            for (float n : ticks1) {

                DrawCircleV(onScreenPositionConversion(Vector2{static_cast<float>(n + (CART_WIDTH / 2)), 0.07}), 2, SECONDARY_COLOR);

            }

            // DrawText(velocityData.c_str(), 100, 20, 40, LIGHTGRAY);
            break;

        case 1:
            cartLabel = std::to_string(CART_MODEL_A_MASS) + "g";
            for (float n : ticks2) {

                DrawCircleV(onScreenPositionConversion(Vector2{static_cast<float>(n + (CART_WIDTH / 2)), -0.16}), 2, SECONDARY_COLOR);

            }
            break;
        
        default:
            cartLabel = std::to_string(CART_MODEL_B_MASS) + "g";
            break;
        }

        cartLabel = cartLabel + "\n" + std::to_string(velocity) + "m/s";
        DrawRectangleV(onScreenPos, onScreenSize, color);
        DrawText(cartLabel.c_str(), onScreenPos.x + 10, onScreenPos.y + 25, 20, BACKGROUND_COLOR);

    }

private:

    Vector2 onScreenPositionConversion(Vector2 VECTOR) {

        Vector2 onScreenVector;
        onScreenVector.x =             ((VECTOR.x - (CART_WIDTH  / 2)) * SCALE_FACTOR) + (WINDOW_W / 2)  + VIEWPORT_OFFSET_H;
        onScreenVector.y = WINDOW_H - (((VECTOR.y + (CART_HEIGHT / 2)) * SCALE_FACTOR) + (WINDOW_H / 2)) - VIEWPORT_OFFSET_V;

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

    if ((CART1.position.x + (CART_WIDTH / 2)) >= (CART2.position.x - (CART_WIDTH / 2))) {
        
        if (CART1.id == 0) postCollisionExp = true;
        if (CART1.id == 1) postCollisionMod = true;

    }

}

Vector2 onScreenPositionConversion(Vector2 VECTOR) {

    Vector2 onScreenVector;
    onScreenVector.x = (VECTOR.x * SCALE_FACTOR) + (WINDOW_W / 2) + VIEWPORT_OFFSET_H;
    onScreenVector.y = (VECTOR.y * SCALE_FACTOR) + (WINDOW_H / 2) - VIEWPORT_OFFSET_V;

    return onScreenVector;

}

int main() {

    std::ofstream modelData;
    modelData.open("model.txt", std::fstream::out);

    InitWindow(WINDOW_W, WINDOW_H, "PHYS40L Final Model");

    SetTargetFPS(60);

    // Handle the video stuff
    // FILE* ffmpeg = _popen(
    //     "ffmpeg -y -f rawvideo -pix_fmt rgba -s 1200x800 -r 60 -i - "
    //     "-c:v libx264 -crf 14 -preset slow -pix_fmt yuv420p output.mp4",
    //     "wb"
    // );

    FILE* ffmpeg = _popen(
        "ffmpeg -y -f rawvideo -pix_fmt rgba -s 1200x800 -r 60 -i - "
        "-c:v libx264 -crf 10 -preset slow -pix_fmt yuv444p output.mp4",
        "wb"
    );

    //while (true) {

        double lastTime = GetTime();
        postCollisionExp = false;
        postCollisionMod = false;

        // Initialize the carts
        Cart cart1{CART_COLOR_1, Vector2{0,  0.05}, 0},
             cart2{CART_COLOR_2, Vector2{0, -0.05}, 1};
        Cart cart3{CART_COLOR_3, Vector2{static_cast<float>(CART_MODEL_HIT_POS + CART_WIDTH - cart1.data[0]),  0.05}, 2},
             cart4{CART_COLOR_3, Vector2{static_cast<float>(CART_MODEL_HIT_POS + CART_WIDTH - cart1.data[0]), -0.05}, 3};

        for(i = 1; i < sizeof(cart1.data) / sizeof(cart1.data[0]); i++) {

            physicsTime += DELTA_TIME;
            while (GetTime() - lastTime < DELTA_TIME) {

                // std::cout << GetTime() - lastTime << std::endl;

            }
            // std::cout << (GetTime() - lastTime) << std::endl;
            lastTime = GetTime();
            // std::cout << physicsTime << std::endl;
            detectCollision(cart1, cart3);
            detectCollision(cart2, cart4);
            cart1.update();
            cart2.update();
            cart3.update();
            cart4.update();

            modelData << cart2.velocity << std::endl;

            BeginDrawing();

                ClearBackground(BACKGROUND_COLOR);

                // Axes
                DrawLineV(onScreenPositionConversion(Vector2{0, 100}), onScreenPositionConversion(Vector2{0, -100}), SECONDARY_COLOR);
                DrawLineV(onScreenPositionConversion(Vector2{100, 0}), onScreenPositionConversion(Vector2{-100, 0}), SECONDARY_COLOR);
                for (float f = -10; f <= 10; f++) {

                    std::string label;
                    if (static_cast<int>(f * 10) % 25 == 0) {

                        label = std::format("{}", f / 10); + "m";
                        DrawText(label.c_str(), onScreenPositionConversion(Vector2{f / 10, 0}).x + 10, onScreenPositionConversion(Vector2{0, 0.01}).y, 30, SECONDARY_COLOR);

                    }
                    DrawLineV(onScreenPositionConversion(Vector2{f / 10.0f, -0.01}), onScreenPositionConversion(Vector2{f / 10.0f, 0.01}), SECONDARY_COLOR);
                    DrawLineV(onScreenPositionConversion(Vector2{-0.01, f / 10.0f}), onScreenPositionConversion(Vector2{0.01, f / 10.0f}), SECONDARY_COLOR);
                    // std::cout << "Start: <" << onScreenPositionConversion(Vector2{i, -2}).x << ", " << onScreenPositionConversion(Vector2{i, -2}).y;

                }

                DrawText("Experimental", onScreenPositionConversion(Vector2{-0.3, 0}).x, onScreenPositionConversion(Vector2{0, -0.05}).y, 30, MAIN_COLOR);
                DrawText("Model",        onScreenPositionConversion(Vector2{-0.3, 0}).x, onScreenPositionConversion(Vector2{0,  0.01}).y, 30, MAIN_COLOR);

                // Draw the carts
                cart1.draw();
                cart2.draw();
                cart3.draw();
                cart4.draw();
                // std::cout << cart1.onScreenSize.x << ", " << cart1.onScreenSize.y << std::endl;
                // std::cout << cart1.onScreenPos.x << ", " << cart1.onScreenPos.y << std::endl;

            EndDrawing();

            if (ffmpeg) {

                Image frame = LoadImageFromScreen();
                fwrite(frame.data, 1, WINDOW_W * WINDOW_H * 4, ffmpeg);
                UnloadImage(frame); // Crucial to prevent memory leaks

            }

            if (WindowShouldClose()) {

                goto close_program;

            }

        }

    //}

    close_program:
    modelData.close();
    if (ffmpeg) _pclose(ffmpeg);
    TakeScreenshot("output.png");
    CloseWindow();
    return 0;

}