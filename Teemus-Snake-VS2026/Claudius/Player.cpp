#include "Player.h"
#include <cmath>
#include "RenderManager.h"
#include <iostream>

void Player::Initialize()
{
	color.SetColor(0, 255, 0, 0);
	rect.SetBounds(0, 0, size, size);
	trans.SetPosition(starting_x, starting_y);
	player_score = 0;

	for (int i = 0; i < player_size; i++)
	{
		parts[i].color.SetColor(255, 0, 0, 0);
		parts[i].rect.SetBounds(0, 0, size, size);
		parts[i].trans.SetPosition(trans.GetX(), trans.GetY());
	}
}

void Player::Render(RenderManager& renderManager)
{
	renderManager.Render(rect, color, trans);

	for (int i = 0; i < player_score; i++)
	{
		renderManager.Render(parts[i].rect, parts[i].color, parts[i].trans);
	}
}

void Player::Update(double dt)
{
	if (direction.x == 0 && direction.y == 0) return;

	for (int i = player_size - 1; i > 0; i--)
	{
		parts[i].trans = parts[i - 1].trans;
	}

	parts[0].trans = trans;

	trans.ChangePosition(direction.x * movement_speed,
		direction.y * movement_speed);
}

void Player::OnKeyDown(SDL_Keycode key)
{
	if (key == SDLK_LEFT)
	{
		direction = { -1.0f,0.f };
	}
	else if (key == SDLK_RIGHT)
	{
		direction = { 1.f,0.f };

	}
	else if (key == SDLK_UP)
	{
		direction = { .0f,-1.f };

	}
	else if (key == SDLK_DOWN)
	{
		direction = { .0f,1.f };

	}
}

void Player::ResetPlayer()
{
	player_score = 0;
	direction = { .0f, .0f };

	trans.SetPosition(starting_x, starting_y);
}