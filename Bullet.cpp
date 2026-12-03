#include "Bullet.h"

Bullet::Bullet(Vector2 pos, Vector2 direction)
	: pos(pos), direction(direction), speed(5.0f),isactive(true),
	size({
		10,10
		}) {
	direction_unit = {
		direction.x / sqrt(direction.x * direction.x + direction.y * direction.y),
		direction.y / sqrt(direction.x * direction.x + direction.y * direction.y)
	};
}

Bullet::~Bullet() {}

void Bullet::Move(float dt) {}
void Bullet::collision(Monster& monster) {}
void Bullet::draw_bullet(float dt) {}
void Bullet::Update(float dt) {
	if (!isactive) {
		return;
	}

	Move(dt);

	//https://life-with-coding.tistory.com/305
	for (auto mon : checkcol) {
		if (!isactive) {
			return;
		}

		if (mon.first == nullptr) {
			checkcol.erase(mon.first);
			continue;
		}

		mon.second -= dt;
		if (mon.second <= 0) {
			checkcol.erase(mon.first);
		}
		//std::cout << "why " << std::endl;
	}//몬스터와 충돌시 쿨타임을 줌
}
void Bullet::Draw(float dt) {
	//DrawRectangle(pos.x, pos.y, size.x, size.y, BLACK);
	draw_bullet(dt);
}

Vector2_double Bullet::Unit_Vector(Vector2& direction) {
	double unit = sqrt(direction.x * direction.x + direction.y * direction.y);
	return { (double)direction.x / unit, (double)direction.y / unit };
}
void Bullet::isactive_false(){
	isactive = false;
}

#pragma region immortar
Bullet_Mortar::Bullet_Mortar(Vector2 pos, Vector2 direction):
	Bullet(pos, direction) {
	this->pos = pos;
	this->atk = 10;

	this->speed = 2;
	this->speed_y = 20;
	this->gravity = 2;
	this->direction = direction;
	this->size = { 10,10 };

	this->boom_cool = 0.0f;
	this->is_boom = false;
}

Bullet_Mortar::~Bullet_Mortar() {

}
//https://www.omnicalculator.com/physics/trajectory-projectile-motion
//https://www.reddit.com/r/gamedev/comments/vb47cp/formula_for_an_arching_trajectory_for_2d_game/
void Bullet_Mortar::Move(float dt) {
	if (!isactive) {
		return;
	}
	if (is_boom) {
		boom(dt);
		return;
	}
	pos.x += direction.x * speed * dt * 4;
	pos.y -= direction.y * speed_y * dt *4;
	pos.y += direction.y * gravity/2 * dt * 4;
	gravity += gravity * dt * 4;
	if (gravity > 200) {
		gravity = 200;
	}
	//총알 움직임 박격포 움직임 패치 예정
}

//https://jgcoding.tistory.com/11
void Bullet_Mortar::collision(Monster& monster) {
	if (!isactive) {
		return;
	}

	Rectangle bullet_rect = { pos.x, pos.y, (float)size.x, (float)size.y };
	Rectangle monster_rect = monster.Return_Rect();

	if (CheckCollisionRecs(bullet_rect, monster_rect)) {

		if (!isactive) {
			return;
		}
		if (checkcol.find(&monster) != checkcol.end())
		{
			std::cout << "Bullet Attack Monster CoolTime" << std::endl;
			return;
		}
		//if (pos.y<) {
		//	boom();
		//	return;
		//}
		is_boom = true;
		checkcol.insert({ &monster, 0.1f });
		monster.Get_Damage(atk);
		std::cout << "Bullet Attack Monster" << std::endl;
	}
}

void Bullet_Mortar::boom(float dt) {
	if (boom_cool >1.0f) {
		isactive = false;
	}
	boom_cool += dt;
	DrawCircle(pos.x, pos.y, 100, RED);
}

void Bullet_Mortar::draw_bullet(float dt) {
	if (!isactive) {
		return;
	}
	DrawRectangle(pos.x, pos.y, size.x, size.y, BLACK);
}

#pragma endregion

#pragma region PUSH
Bullet_Push::Bullet_Push(Vector2 pos, Vector2 direction) 
	:Bullet(pos,direction){
	this->atk = 1;
	this-> size = {300,200};
	this->cool = 0;
}

void Bullet_Push::Move(float dt) {
	if (!isactive) {
		return;
	}
	if (cool > 0.5f) {
		isactive = false;
		return;
	}

	DrawRectangle(100, 100, 100, 100, BLACK);
	cool += dt;
}

void Bullet_Push::collision(Monster& monster) {
	if (!isactive) {
		return;
	}
	int dir = 0;
	if (direction.x <0) {
		dir = -1;
	}

	Rectangle bullet_rect = { pos.x + dir*size.x, pos.y,
		(float)size.x, (float)size.y };

	 dir = 1;
	if (direction.x < 0) {
		dir = -1;
	}
	Rectangle monster_rect = monster.Return_Rect();

	if (CheckCollisionRecs(bullet_rect, monster_rect)) {
		Direction bullet_direc = LEFT;
		if (dir<0) {
			bullet_direc = RIGHT;
		}
		
		if (monster.Return_Direc() != bullet_direc) {
			return;
		}

		std::cout << "aa";
		if (checkcol.find(&monster) != checkcol.end())
		{
			std::cout << "Bullet Attack Monster CoolTime" << std::endl;
			return;
		}

		checkcol.insert({ &monster, 0.1f });

		monster.Get_Damage(atk);
		monster.Get_Force({ (float)500 *dir, 0 });
		std::cout << "Bullet PUSH Attack Monster" << std::endl;
	}
}

void Bullet_Push::draw_bullet(float dt) {
	if (!isactive) {
		return;
	}
	int dir = 0;
	if (direction.x < 0) {
		dir = -1;
	}
	//std::cout << "aa" << std::endl;
	DrawRectangle(pos.x + dir * size.x, pos.y,
		(float)size.x , (float)size.y,RED);
}

#pragma endregion

#pragma region Bullet_Bomb
Bullet_Bomb::Bullet_Bomb(Vector2 pos, Vector2 direction) :
	Bullet(pos, direction) {
	this->pos = pos;
	this->atk = 10;

	this->speed = 2;
	this->acceleration = 0;

	this->direction = direction;
	this->size = { 10,10 };
}

Bullet_Bomb::~Bullet_Bomb() {

}

void Bullet_Bomb::Move(float dt) {
	pos.x += direction.x * speed * dt * 4;
	pos.y -= direction.y * speed * dt * 4;
	direction.y -= acceleration * dt * 4;
	acceleration += acceleration * dt * 4;
	if (acceleration > 200) {
		acceleration = 200;
	}
}

void Bullet_Bomb::collision(Monster& monster) {
	if (cool > 0.5f) {
		return;
	}
	Rectangle bullet_rect = { pos.x, pos.y,
		(float)size.x, (float)size.y };
	Rectangle monster_rect = monster.Return_Rect();

	if (CheckCollisionRecs(bullet_rect, monster_rect)) {
		if (checkcol.find(&monster) != checkcol.end())
		{
			std::cout << "Bullet Attack Monster CoolTime" << std::endl;
			return;
		}
		checkcol.insert({ &monster, 0.1f });
		monster.Get_Damage(atk);


		std::cout << "Bullet PUSH Attack Monster" << std::endl;
	}
}

void Bullet_Bomb::draw_bullet(float dt) {
	DrawRectangle(pos.x, pos.y,
		(float)size.x, (float)size.y, RED);
}

#pragma endregion 


#pragma region 



#pragma endregion

