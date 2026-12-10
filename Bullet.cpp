#include "Bullet.h"
#include "Monster.h"

Texture2D Texture_boom;
Texture2D Texture_push;

void LoadBullet_Image() {
	Texture_boom = LoadTexture("boooom.png");
	Texture_push = LoadTexture("effect.png");
}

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

		//if (mon.first == nullptr) {
		//	//std::cout << "Bullet Attack Monster CoolTime Erase" << std::endl;
		//	checkcol.erase(mon.first);
		//	continue;
		//}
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
bool Bullet::Return_isactive() {
	return isactive;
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

	this->is_boom = false;

	this->morar_effect = { 0.0f, 1.0f };
}

Bullet_Mortar::~Bullet_Mortar() {

}
//https://www.omnicalculator.com/physics/trajectory-projectile-motion
//https://www.reddit.com/r/gamedev/comments/vb47cp/formula_for_an_arching_trajectory_for_2d_game/
void Bullet_Mortar::Move(float dt) {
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
	if (is_boom) {
		collision_boom(monster);
		return;
	}
	

	Rectangle bullet_rect = { pos.x, pos.y, (float)size.x, (float)size.y };
	Rectangle monster_rect = monster.Return_Rect();

	if (CheckCollisionRecs(bullet_rect, monster_rect)) {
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
		monster.Base_KnockBack();
		std::cout << "Bullet Attack Monster" << std::endl;
	}
}

void Bullet_Mortar::boom(float dt) {
	//DrawCircle(pos.x, pos.y, morar_effect.size, BLUE);
	morar_effect.size += 100 * dt;
	DrawEllipseLines(pos.x, pos.y, morar_effect.size, morar_effect.size, BLUE);
	DrawEllipseLines(pos.x, pos.y, morar_effect.size-1 , morar_effect.size-1, BLUE);
	DrawEllipseLines(pos.x, pos.y, morar_effect.size - 2, morar_effect.size - 2, BLUE);
	
	morar_effect.time -= dt;
	if (morar_effect.time <0) {
		isactive = false;
	}
}
void Bullet_Mortar::collision_boom(Monster& monster) {

	Rectangle monster_rect = monster.Return_Rect();
	bool col = false;
	if(pos.x - morar_effect.size < monster_rect.x + monster_rect.width &&
		pos.x + morar_effect.size > monster_rect.x &&
		pos.y - morar_effect.size < monster_rect.y + monster_rect.height &&
		pos.y + morar_effect.size > monster_rect.y)
	{
		col = true;
	}

	if (col) {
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
		monster.Base_KnockBack();
		std::cout << "Bullet Attack Monster" << std::endl;
	}
}


void Bullet_Mortar::draw_bullet(float dt) {
	if (!isactive) {
		return;
	}

	DrawCircle(pos.x, pos.y, size.x, BLUE);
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

	Rectangle bullet_rect = { pos.x + dir*size.x, pos.y-100,
		(float)size.x, (float)size.y+300 };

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
	int dir = 1;
	if (direction.x < 0) {
		dir = -1;
	}
	//std::cout << "aa" << std::endl;
	//DrawRectangle(pos.x + dir * size.x, pos.y+10,
	//	(float)size.x , (float)size.y,RED);
	DrawTexturePro(
		Texture_push,
		{ 336,30,(float)221 * dir,279 },
		{ pos.x + 200*dir , pos.y+150, (float)size.x, (float)size.y },
		{ size.x / 2   ,(float)size.y / 2 }, 0.0f, WHITE
	);

	
}

#pragma endregion              

#pragma region Bullet_Bomb
Bullet_Bomb::Bullet_Bomb(Vector2 pos, Vector2 direction) :
	Bullet(pos, direction) {
	this->pos = pos;
	this->atk = 10;

	this->speed = 500;
	this->acceleration = 0;

	this->direction = direction;
	this->size = { 10,10 };

	this->isboom = false;
	this->isbombwait = false;

	this->boom_effect = {10,1.0f};
}

Bullet_Bomb::~Bullet_Bomb() {

}

void Bullet_Bomb::Move(float dt) {
	if (isboom) {
		boom(dt);
		return;
	}
	if (isbombwait) {
		bombwait(dt);
		return;
	}

	pos.x += direction.x * speed * dt * 4;
	//pos.y -= direction.y * speed * dt * 4;
	//direction.y -= acceleration * dt * 4;
	//acceleration += acceleration * dt * 4;
	if (acceleration > 200) {
		acceleration = 200;
	}
}

void Bullet_Bomb::collision(Monster& monster) {
	if (isboom) {
		collision_boom(monster);
		return;
	}
	else if (isbombwait) {
		return;
	}

	if (cool > 0.5f) {
		return;
	}
	Rectangle bullet_rect = { pos.x, pos.y,
		(float)size.x, (float)size.y };
	Rectangle monster_rect = monster.Return_Rect();

	if (CheckCollisionRecs(bullet_rect, monster_rect)) {
		monster.Get_Damage(atk);
		monster.Base_KnockBack();
		isbombwait = true;
		pos.y += 100;
		std::cout << "Bullet BOMB Attack Monster" << std::endl;
	}
}

void Bullet_Bomb::bombwait(float dt) {
	if (IsKeyPressed(KEY_SPACE)) {
		isboom = true;
	}
}
void Bullet_Bomb::boom(float dt) {
	boom_effect.size += 100 * dt;
	DrawEllipseLines(pos.x, pos.y, boom_effect.size, boom_effect.size , BLUE);
	DrawEllipseLines(pos.x, pos.y, boom_effect.size - 1, boom_effect.size - 1, BLUE);
	DrawEllipseLines(pos.x, pos.y, boom_effect.size - 2, boom_effect.size - 2, BLUE);

	boom_effect.time -= dt;
	if (boom_effect.time < 0) {
		isactive = false;
	}
}
void Bullet_Bomb::collision_boom(Monster& monster) {
	Rectangle monster_rect = monster.Return_Rect();
	bool col = false;
	if (pos.x - boom_effect.size < monster_rect.x + monster_rect.width &&
		pos.x + boom_effect.size > monster_rect.x &&
		pos.y - boom_effect.size < monster_rect.y + monster_rect.height &&
		pos.y + boom_effect.size > monster_rect.y)
	{
		col = true;
	}

	if (col) {
		if (checkcol.find(&monster) != checkcol.end())
		{
			std::cout << "Bullet Attack Monster CoolTime" << std::endl;
			return;
		}
		checkcol.insert({ &monster, 0.1f });
		monster.Get_Damage(atk);
		monster.Base_KnockBack();
		std::cout << "Bullet Attack Monster" << std::endl;
	}
}

void Bullet_Bomb::draw_bullet(float dt) {
	if (isbombwait) {
		DrawTexturePro(Texture_boom,
			{0,0, (float)Texture_boom.width/3,(float)Texture_boom.height },
			{ pos.x,pos.y ,
			(float)(Texture_boom.width / 3) / 5,(float)Texture_boom.height / 5 },
			{ (float)(Texture_boom.width / 3) / 10,(float)Texture_boom.height / 10 },0,WHITE
		);
		return;
	}

	DrawRectangle(pos.x, pos.y,
		(float)size.x, (float)size.y, BLUE);
}

#pragma endregion 


#pragma region 
Bullet_Plate::Bullet_Plate(Vector2 pos, Vector2 direction) :
	Bullet(pos, direction) {
	this->pos = pos;
	this->atk = 1000;

	this->speed = 500;

	this->direction = direction;
	this->size = { 10,10 };

	this->cool = 4.0f;
	this->frame = 0;
}

Bullet_Plate::~Bullet_Plate() {

}

void Bullet_Plate::Move(float dt) {
	frame = dt;
	cool -= dt;
	if (cool < 0) {
		isactive = false;
	}
}

void Bullet_Plate::collision(Monster& monster) {
	Rectangle bullet_rect = { pos.x - 200, pos.y,(float)400, (float)20 };
	Rectangle monster_rect = monster.Return_Rect();

	if (CheckCollisionRecs(bullet_rect, monster_rect)) {
		if (checkcol.find(&monster) != checkcol.end())
		{
			//std::cout << "Bullet Attack Monster CoolTime" << std::endl;

			checkcol[&monster] -= frame;
			if (checkcol[&monster] <= 0) {
				std::cout << "Bullet Attack Monster CoolTime" << std::endl;
				monster.Get_Damage(atk);
				checkcol[&monster] = 1.5f;
			}
			return;
		}
		//if (pos.y<) {
		//	boom();
		//	return;
		//}
		checkcol.insert({ &monster, 1.0f });
		monster.Get_Damage(atk);
		//monster.Base_KnockBack();
		//std::cout << "Bullet Attack Monster" << std::endl;
	}
}

void Bullet_Plate::draw_bullet(float dt) {
	DrawRectangle(pos.x - 200, pos.y,(float)400, (float)20 
		, {0,121,241,255});
	DrawRectangle(pos.x -200 , pos.y , (float)400, (float)10
		, {80,201,255,255});
}


#pragma endregion

