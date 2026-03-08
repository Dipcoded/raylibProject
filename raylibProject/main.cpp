#include "raylib.h" 

int player_score = 0;
int cpu_score = 0;

Color green = { 10, 160, 133, 255 };
Color white = { 255, 255, 255, 175 };

class Ball {
public:
    float x, y;
    float xspeed, yspeed;
    float radius;
    
    void draw(){
        DrawCircle(x, y, radius, WHITE);
	    }
    void update(){
        x += xspeed;
        y += yspeed;

        // move the ball if hits walls
        if (y + radius >= GetScreenHeight() || y - radius <= 0){
            yspeed *= -1;

			// add a sccoring system
        }if (x + radius >= GetScreenWidth()) {
			cpu_score++;
            Reset();
        }if (x - radius <= 0){
			player_score++;
            Reset();
        }
       
		}
    void Reset() {
        x = GetScreenWidth() / 2;
        y = GetScreenHeight() / 2; 
		// randomize the direction of the ball
        int speedChoice[2] = { 1,-1 };
        xspeed *= speedChoice[GetRandomValue(0,1)];
        yspeed *= speedChoice[GetRandomValue(0, 1)];
	}
};
class Paddle {
 
public:

    float x, y;
    float height, width;
    float speed; 
     
    void movement() {
        if (y <= 0) {
            y = 0;
        }
        if (y + height >= GetScreenHeight()) {
            y = GetScreenHeight() - height;
        }
    }


    void draw() {
        DrawRectangle(x,y, width, height, white);
    }
    void update() {
        if (IsKeyDown(KEY_UP)) {
            y -= 5;
        }
        if (IsKeyDown(KEY_DOWN)) {
            y += 5;
        }
        movement();
       
    }
};
class Cpaddle:public Paddle{
public:
    void update(int ball_y) {
        if (y + height / 2 > ball_y) {
            y = y - speed;
        }
        if (y + height / 2 <= ball_y) {
            y = y + speed;
        }
        movement();
    }


};
    
Ball ball;
Paddle paddle;
Cpaddle cpaddle;

int main() {
    // Initialization
    const float screenWidth = 1000;
    const float screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "raylib");

    // Game Definitions
   
    SetTargetFPS(60);

	ball.x = screenWidth / 2;
	ball.y = screenHeight / 2; 
	ball.radius = 20;
	ball.xspeed = 10;
    ball.yspeed = 10;


    cpaddle.x = screenWidth-35;
	cpaddle.y = screenHeight / 2 - 60;
	cpaddle.height = 120;
	cpaddle.width = 25;
    cpaddle.speed = 7;

    paddle.x = 10;
    paddle.y = screenHeight / 2 - 60;
    paddle.height = 120;
    paddle.width = 25;
    paddle.speed = 15;


    // Game Loop
    while (WindowShouldClose() == false) {

        // 3. Drawing
      
        ball.update();
        paddle.update();
        cpaddle.update(ball.y);
        ClearBackground(green);
		// check if ball collides with paddles
		// if variables are int make sure tto use (float) to avoid errors
        if (CheckCollisionCircleRec(Vector2{ ball.x, ball.y }, ball.radius, Rectangle{paddle.x,paddle.y,paddle.width,paddle.height})) {
			ball.xspeed *= -1;
        }
        if (CheckCollisionCircleRec(Vector2{ ball.x, ball.y }, ball.radius, Rectangle{ cpaddle.x,cpaddle.y,cpaddle.width,cpaddle.height })) {
            ball.xspeed *= -1;
        }

        BeginDrawing();
        ball.draw();
        paddle.draw();
		cpaddle.draw();
        DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, white);
		// text format for scores
        DrawText(TextFormat("%i",cpu_score),screenWidth/4 -20,20,80,WHITE);
        DrawText(TextFormat("%i", player_score), 3*screenWidth / 4 - 20, 20, 80, WHITE);
        EndDrawing();
    }

    CloseWindow();

    return 0;
}