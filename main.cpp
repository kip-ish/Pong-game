#include <raylib.h>
#include <raymath.h>

#include <iostream>

const int SCR_WIDTH = 800;
const int SCR_HEIGHT = 450;
const char* TITLE = "RAYLIB-PONG";

int playerScore = 0;
int aiScore = 0;

const enum Control {
	Mouse, 
	Keyboard
};


class Paddle {
public:
	int width;
	int height;
	Color color{};
	Vector2 position{};
	Paddle(int width, int height, Color color) {
		this->width = width;
		this->height = height;
		this->color = color;
		position = { width / 2.0f, height / 2.0f };
	}

	void Draw() {
		//DrawRectangle(position.x, position.y, width, height, color);
		float roundness = 20.0f;
		int segments = 10;
		DrawRectangleRounded(GetRect(), roundness, segments, color);
	}

	Rectangle GetRect() {
		return Rectangle{ position.x, position.y, (float)width, (float)height };
	}
protected:
	void CheckScreenBoundaries() {
		if (position.y <= 0) {
			position.y = 0;
		}

		if (position.y + height >= GetScreenHeight()) {
			position.y = (float)GetScreenHeight() - height;
		}
	}
};

class Ball {
public:
	int x, y;
	Vector2 speed{ 7.0f, 7.0f };
	float radius;
	Ball(int x, int y, float radius) {
		this->x = x;
		this->y = y;
		this->radius = radius;
		startingPos = { (float)x, (float)y };
	}
	void Draw() {
		DrawCircle(x, y, radius, WHITE);
	}
	void Update() {
		x += speed.x;
		y += speed.y;

		if (x - radius <= 0) {
			aiScore++;
			ResetBall();
		}
		if (x + radius >= GetScreenWidth()) {
			playerScore++;
			ResetBall();
		}

		if (y - radius <= 0 || y + radius >= GetScreenHeight()) {
			speed.y *= -1.0f;
		}
	}
	void CheckCollision(Rectangle rect) {
		Vector2 pos{ x, y };
		if (CheckCollisionCircleRec(pos, radius, rect)) {
			speed.x *= -1;
		}
	}

private:
	Vector2 startingPos{};
	void ResetBall() {
		x = startingPos.x;
		y = startingPos.y;

		float dir[] = { -1.0f, 1.0f };
		int getRandomDir = GetRandomValue(0, 1);

		speed.x *= dir[getRandomDir];
		speed.y *= dir[getRandomDir];
	}
};

class Player : public Paddle {
public:
	float speed = 6.0f;
	Control control;
	Player(int width, int height, Color color, Control control) : Paddle(width, height, color) {
		this->control = control;
		currentControl = (int)control;
	}
	void Update() {
		switch (control) {
			case Mouse:
				MouseControl();
				break;
			default:
				KeyboardControl();
				break;
		}
		CheckScreenBoundaries();
		if (IsKeyPressed(KEY_TAB)) {
			currentControl++;
			if (currentControl > 1) {
				currentControl = 0;
			}
			control = (Control)currentControl;
		}
	}
private:
	int currentControl = 0;
	void KeyboardControl() {
		if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) {
			position.y -= speed;
		}

		if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) {
			position.y += speed;
		}
	}

	void MouseControl() {
		position.y = GetMousePosition().y;
	}
};

class AIEnemy : public Paddle {
public:
	float speed = 6.0f;
	AIEnemy(int width, int height, Color color) : Paddle(width, height, color) {

	}

	void Update(Vector2 ballPosition) {
		if (ballPosition.y > position.y + height) {
			position.y += speed;
		}
		if (ballPosition.y < position.y + height) {
			position.y -= speed;
		}
		CheckScreenBoundaries();
	}
};


void MainProgram() {
	InitWindow(SCR_WIDTH, SCR_HEIGHT, TITLE);
	SetTargetFPS(60);
	DisableCursor();

	Player player{ 20, 100, DARKBLUE, Mouse };
	player.position = { player.position.x, GetScreenHeight() / 2.0f - player.position.y };

	AIEnemy aiPaddle{ 20, 100, RAYWHITE};
	aiPaddle.position = { GetScreenWidth() - (aiPaddle.position.x + player.width), GetScreenHeight() / 2.0f - aiPaddle.position.y };

	Ball ball{
		GetScreenWidth() / 2,
		GetScreenHeight() / 2,
		15.0f
	};

	while (!WindowShouldClose()) {
		player.Update();
		aiPaddle.Update({(float)ball.x, (float)ball.y});
		ball.Update();
		ball.CheckCollision(aiPaddle.GetRect());
		ball.CheckCollision(player.GetRect());

		BeginDrawing();
		ClearBackground(DARKGRAY);
		DrawRectangle(0, 0, SCR_WIDTH / 2, SCR_HEIGHT, SKYBLUE);
		DrawRectangle(SCR_WIDTH / 2, 0, SCR_WIDTH / 2, SCR_HEIGHT, DARKGREEN);

		ball.Draw();
		player.Draw();
		aiPaddle.Draw();

		DrawText(TextFormat("%i", playerScore), 200, 50, 50, BLACK);
		DrawText(TextFormat("%i", aiScore), GetScreenWidth() - 200, 50, 50, WHITE);

		EndDrawing();
	}

	CloseWindow();
}

#if _DEBUG
int main() {
	MainProgram();
	return 0;
}
#else
int WinMain() {
	MainProgram();
	return 0;
}
#endif