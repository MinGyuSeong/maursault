#pragma once
#include "Base_information.h"


//class Player;

class Player;
void Attack_cool(float dt);

struct Attack_cooltime {
	float cooltime;
	float maxcooltime;
	int count;
	int maxcount;

	void Update(float dt);
};

//Attack_cooltime Base_Attack_cool = { 0, 1.0f, 0, 1 };
//Attack_cooltime Push_Attack_cool = { 0, 1.0f, 0, 1 };
//Attack_cooltime Bomb_Attack_cool = { 0, 1.0f, 0, 1 };
//Attack_cooltime Plate_Attack_cool = { 0, 1.0f, 0, 1 };

class Attack
{
public:
	Attack(){}
	~Attack(){}

	virtual void Attack_Before(Player& player);//공격하기전 보여주는 ui 공격 마크
	virtual void Attack_(Player& player);//플레이어에서 인풋시 실행 공격 (불렛 생성)
	
	
	void update(Player& player);
	void draw();//만들어 놓고 안씀 
};
///////////////
class Base_Attack : public Attack {
public:
	Base_Attack(){}
	~Base_Attack(){}
private:

public:
	virtual void Attack_Before(Player& player) override;
	virtual void Attack_(Player& player) override;
};

class Push_Attack : public Attack {
public:
	Push_Attack() {}
	~Push_Attack() {}
private:

public:
	virtual void Attack_Before(Player& player) override;
	virtual void Attack_(Player& player) override;

};

class Bomb_Attack: public Attack {
public:
	Bomb_Attack() {}
	~Bomb_Attack() {}
private:

public:
	virtual void Attack_Before(Player& player) override;
	virtual void Attack_(Player& player) override;
};

class Plate_Attack : public Attack {
public:			
	Plate_Attack() {}
	~Plate_Attack() {}
private:

public:
	virtual void Attack_Before(Player& player) override;
	virtual void Attack_(Player& player) override;
};
