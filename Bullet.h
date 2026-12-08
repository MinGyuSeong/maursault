#pragma once
#include "Base_information.h"
#include "Monster.h"

class Monster;

void draw_bullets(float dt);
void update_bullets(float dt);
void collision_bullets(Monster& monster);

void LoadBullet_Image();

struct Vector2_double
{
	double x;
	double y;
};

class Bullet
{
public:
	Bullet(Vector2 pos, Vector2 direction);
	~Bullet();
protected:
	int atk;
	float speed;

	Vector2 pos;
	Vector2 direction;
	Vector2_double direction_unit;

	int size_x;
	int size_y;
	Vector2 size;

	std::map<Monster*, double> checkcol;
	double atk_cooltime;

	bool isactive;
	//
	Vector2_double Unit_Vector(Vector2& direction);
	void isactive_false();

public:
	bool Return_isactive();

	virtual void Move(float dt);//총알이 낭아가는 경로 함수
	virtual void collision(Monster& monster);//몬스터와의 충돌 체크 미완
	virtual void draw_bullet(float dt);
	void Update(float dt);//
	void Draw(float dt);

};

struct effect
{
	float size;
	float time;
};

//https://minecraft.fandom.com/ko/wiki/%ED%8F%AD%EB%B0%9C
class Bullet_Mortar :public Bullet
{
public:
	Bullet_Mortar(Vector2 pos, Vector2 direction);
	~Bullet_Mortar();
private:
	float speed_y;
	float gravity;

	bool is_boom;

	void boom(float dt);
	void collision_boom(Monster& monster);
	effect morar_effect;

public:
	virtual void Move(float dt) override;
	virtual void collision(Monster& monster) override;
	virtual void draw_bullet(float dt) override;
};

class Bullet_Push :public Bullet
{
public:
	float cool;

	Bullet_Push(Vector2 pos, Vector2 direction);
	~Bullet_Push();

	virtual void Move(float dt) override;
	virtual void collision(Monster& monster) override;
	virtual void draw_bullet(float dt) override;
};

class Bullet_Bomb :public Bullet
{
public:
	Bullet_Bomb(Vector2 pos, Vector2 direction);
	~Bullet_Bomb();

	virtual void Move(float dt) override;
	virtual void collision(Monster& monster) override;
	virtual void draw_bullet(float dt) override;
private:
	effect boom_effect;

	float cool;
	float acceleration;

	void bombwait(float dt);
	void boom(float dt);
	void collision_boom(Monster& monster);

	bool isboom;
	bool isbombwait;
};

class Bullet_Plate :public Bullet
{
public:
	Bullet_Plate(Vector2 pos, Vector2 direction);
	~Bullet_Plate();

	virtual void Move(float dt) override;
	virtual void collision(Monster& monster) override;
	virtual void draw_bullet(float dt) override;
private:
	float frame;
	float cool;
};