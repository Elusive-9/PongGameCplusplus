#pragma once
#include <allegro5/allegro.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>

constexpr const char* WINDOW_NAME = "[2D project] Ping-pong game";
constexpr double FRAMES_PER_SECOND = 1.0 / 60.0;
constexpr float WINDOW_WIDTH = 1920.0f;
constexpr float WINDOW_HEIGHT = 1080.0f;
constexpr float OFFSET_FROM_SCREEN_X = 20.0f;
constexpr float ARENA_THICKNESS = 10.0f;
constexpr float OBJECT_HEIGHT = 220.0f;
constexpr float OBJECT_OUTER_THICKNESS = 3;
constexpr float PLAYER_SPEED = 20.0f;
constexpr int PLAYER_INDEX = 0;
constexpr int BOT_INDEX = 1;
constexpr int BALL_INDEX = 2;

struct Vector2D {
	float x;
	float y;
};

enum ObjectType {
	PLATFORM,
	BALL
};

class GameObject {
private:
	const ObjectType type;
	const ALLEGRO_COLOR color;
public:
	Vector2D origin = { 0, 0 };
	Vector2D dimensions = { 0, 0 };
	Vector2D direction = { 0, 0 };
	Vector2D intersection = { 0, 0 };
	bool movePositiveByX = true, movePositiveByY = false;

	GameObject(ObjectType type, Vector2D position, Vector2D dimensions, ALLEGRO_COLOR color) :
		type(type), origin(position), dimensions(dimensions), color(color) {}

	void DrawObject() const {
		switch (this->type) {
		case PLATFORM:
			al_draw_filled_rectangle(this->origin.x - OBJECT_OUTER_THICKNESS, this->origin.y - OBJECT_OUTER_THICKNESS, 
				this->dimensions.x + OBJECT_OUTER_THICKNESS, this->dimensions.y + OBJECT_OUTER_THICKNESS,
				al_map_rgb(150, 250, 150));
			al_draw_filled_rectangle(this->origin.x, this->origin.y, this->dimensions.x, this->dimensions.y, this->color);
			break;
		case BALL:
			al_draw_filled_circle(this->origin.x, this->origin.y, this->dimensions.x, this->color);
			break;
		}
	}

	void MoveObject(float units, bool movePositive, bool moveByY) {
		if (this->type == PLATFORM) {
			float speed = units * (movePositive ? 1.0f : -1.0f);

			if (moveByY) {
				this->origin.y = this->origin.y + speed;
				this->dimensions.y = this->dimensions.y + speed;
			}
			else {
				this->origin.x = this->origin.x + speed;
				this->dimensions.x = this->dimensions.x + speed;
			}
		}
	}

	void MoveObject(float units) {
		static float oldPosX = 0.0f, oldPosY = 0.0f;

		if (this->type == BALL) {
			float speedByX = units * (movePositiveByX ? 1.0f : -1.0f);
			float speedByY = units * (movePositiveByY ? 1.0f : -1.0f);

			this->origin.x = this->origin.x + speedByX;
			this->origin.y = this->origin.y + speedByY;

			this->direction.x = this->origin.x - oldPosX;
			this->direction.y = this->origin.y - oldPosY;

			oldPosX = this->origin.x;
			oldPosY = this->origin.y;

			intersection = this->GetIntersectionPoint(true, WINDOW_WIDTH - OFFSET_FROM_SCREEN_X * 2.0f);
		}
	}

	Vector2D GetIntersectionPoint(bool intersecitonByY, float N) {
		Vector2D intersection = { 0, 0 };
		// A(x0 - x) + B(y0 - y) + C = 0 => origin.x * direction.x + origin.y * direction.y + C = 0
		// By = - Ax - C => y = (-A*x - C) / B
		// Ax = - By - C => x = (-B*y - C) / A;
		// Колинеарен вектор (x; y)=(a; b), нормалen вектор (-y; x)=(-b; a)

		float A = -this->direction.y;
		float B = this->direction.x;
		float C = -A * this->origin.x - B * this->origin.y;

		if (intersecitonByY) {
			intersection.x = N;
			intersection.y = (A * N + C) / -B;
		}
		else {
			intersection.x = (B * N + C) / -A;
			intersection.y = N;
		}

		return intersection;
	}
};