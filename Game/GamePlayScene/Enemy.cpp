#include "pch.h"
#include "Enemy.h"

Enemy::Enemy()
	: m_position{ 0,0 }
	, m_draw{ 0.0f,0.0f }
	, m_velocity{ 0.0f,0.0f }
	, m_ghEnemy{ -1 }
{
}
