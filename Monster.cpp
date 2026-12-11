#include "Monster.h"

//#include "windows.h"
//enum Monster_Direction 
//{
//	RIGHT,
//	LEFT
//};

int score = 0;
int max_score = 0;
int Get_Score() {
	return score;
}
int Get_Max_Score() {
	return max_score;
}

Texture2D Texture_monsters;
Texture2D Texture_monster_Dog;
Texture2D Texture_monster_Wizard;
Texture2D Texture_monster_Golam;
Texture2D Texture_monster_Gundam;
Texture2D Texture_monster_Fly;
Texture2D Texture_monster_Fly_1;
Texture2D TextureFall;
void LoadMonster_Image() {
	Texture_monsters = LoadTexture("monster.png");
	Texture_monster_Dog = LoadTexture("dog.png");
	Texture_monster_Wizard = LoadTexture("wizard.png");
	Texture_monster_Golam = LoadTexture("golam.png");
	Texture_monster_Gundam = LoadTexture("Gundam.png");
	Texture_monster_Fly = LoadTexture("Fly.png");
	Texture_monster_Fly_1 = LoadTexture("after_fly.png");
	TextureFall = LoadTexture("effect.png");
}



std::vector<Monster*> monsters;
enum Monster_type
{
	FISH,
	FLY,
	BAE,
	Dog,
	Wizard,
	Golam,
	Gundam,
	FLYT
};
enum Monster_State
{
	MOVE,
	ATTACK,
	DIE,
	HIT,
	STOP
};

struct Monster_spawn
{
	Monster_type type;
	Vector2 pos;
	Direction dir;
	float time = 0.0f;
};
static std::vector<Monster_spawn> monster_spawn;


//static std::vector<Monster_spawn> monster_spawn;
static std::vector<Monster_spawn> monster_spawn_phase;
void draw_monsters(float dt) {
	for (auto monster : monsters) {
		monster->Draw(dt);
	}
}
void draw_monsters2(float dt) {
	for (auto monster : monsters) {
		monster->Draw2(dt);
	}
}

void Reset_Monster() {
	for (auto mob = monsters.begin(); mob != monsters.end(); ) {
		Monster* monster = *mob;
		delete* mob;
		mob = monsters.erase(mob);
	}
	score = 0;
	monsters.clear();
	monster_spawn.clear();
	monster_spawn_phase.clear();
}

void update_monsters(float dt, Player& player) {
	for (auto mob = monsters.begin(); mob != monsters.end(); ) {
		Monster* monster = *mob;
		(*mob)->Update(dt, player);

		if ((*mob)->is_dead()) {
			delete* mob;
			mob = monsters.erase(mob);
			score += 1;
			if (score > max_score){
				max_score = score;
			}
			//std::cout << "Monster Update" << std::endl;
		}
		else {
			++mob;
		}
	}
	if (monsters.empty()==true) {
		//std::cout << "All monsters are dead!" << std::endl;
	}
}

bool is_alldie() {
	if (monsters.empty() == true)
		return true;
	else
		return false;
}

float spawn_monster() {
	int random = GetRandomValue(0, 110);

	// https://hijuworld.tistory.com/52
	if (random <=3) {
		monsters.push_back(new Monster_Golam({ 0, WINDOW_HEIGHT / 2 + 200 },Direction::RIGHT));
		monsters.push_back(new Monster_Golam({ 1980, WINDOW_HEIGHT / 2 + 200 },Direction::LEFT));
		monsters.push_back(new Monster_Wizard({ 1980, WINDOW_HEIGHT / 2 + 200 },Direction::LEFT));
		monsters.push_back(new Monster_Wizard({ 0, WINDOW_HEIGHT / 2 + 200 },Direction::RIGHT));
		monsters.push_back(new Monster_Dog({ 0, WINDOW_HEIGHT / 2 + 200 },Direction::RIGHT));
		monsters.push_back(new Monster_Dog({ 1980, WINDOW_HEIGHT / 2 + 200 },Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 0, WINDOW_HEIGHT / 2 + 200 },Direction::RIGHT));
		monsters.push_back(new Monster_Gundam({ 1980, WINDOW_HEIGHT / 2 + 200 },Direction::LEFT));
		monsters.push_back(new Monster_Fly({ 0, WINDOW_HEIGHT / 2 },Direction::RIGHT));
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 },Direction::LEFT));
		return 16.0f;
	}
	if(random <=10){
		monsters.push_back(new Monster_Dog({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Dog({ 1980, WINDOW_HEIGHT / 2 + 200 },Direction::LEFT));
		monsters.push_back(new Monster_Fly({ 0, WINDOW_HEIGHT / 2 }, Direction::RIGHT));
		return 5.8f;
	}
	if (random <= 20) {
		monsters.push_back(new Monster_Golam({ 0, WINDOW_HEIGHT / 2 + 200 },Direction::RIGHT));
		//Sleep(100);
		monsters.push_back(new Monster_Golam({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		//Sleep(100);
		monsters.push_back(new Monster_Golam({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Wizard({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 },Direction::LEFT));
		//Sleep(100); // Pause for 1 second
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 }, Direction::LEFT));
		return 4.0f;
	}
	if (random <= 30) {
		monsters.push_back(new Monster_Dog({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Dog({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Wizard({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 }, Direction::LEFT));
		return 4.0f;
	}
	if (random <= 40) {
		monsters.push_back(new Monster_Dog({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Dog({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Wizard({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 }, Direction::LEFT));
		return 4.0f;
	}
	if (random <= 50) {
		monsters.push_back(new Monster_Golam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		//Sleep(100);
		monsters.push_back(new Monster_Golam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Wizard({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		return 4.0f;
	}
	if (random <= 60) {
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Gundam({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Wizard({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		return 3.0f;
	}
	if (random <= 70) {
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Wizard({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		return 4.0f;
	}
	if (random <= 80) {
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Wizard({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Gundam({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 }, Direction::LEFT));
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 }, Direction::LEFT));
		monsters.push_back(new Monster_Golam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		return 4.8f;
	}
	if (random <= 90) {
		monsters.push_back(new Monster_Golam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Dog({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Dog({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Gundam({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Fly({ 1980, WINDOW_HEIGHT / 2 }, Direction::LEFT));
		return 1.0f;
	}
	if (random <= 100) {
		monsters.push_back(new Monster_Golam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		monsters.push_back(new Monster_Golam({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		return 0.5f;
	}
	if (random <= 110) {
		monsters.push_back(new Monster_Dog({ 0, WINDOW_HEIGHT / 2 + 200 }, Direction::RIGHT));
		monsters.push_back(new Monster_Dog({ 1980, WINDOW_HEIGHT / 2 + 200 }, Direction::LEFT));
		return 0.5f;
	}
	//if (!monster_spawn.empty()) {
	//	Monster_spawn monster = monster_spawn.back();
	//	monster_spawn.pop_back();
	//	monsters.push_back(new Monster_Fish(monster.pos, monster.dir));

	//	monsters.push_back(new Monster_Fly_1(monster.pos, monster.dir));
	//	monsters.push_back(new Monster_Bae(monster.pos, monster.dir));
	//}
	return 0;
}

void spawn_monster2() {
	if (!monster_spawn.empty()) {
		Monster_spawn monster = monster_spawn.back();
		monster_spawn.pop_back();
		if (monster.type == Monster_type::FISH) {
			monsters.push_back(new Monster_Fish(monster.pos, monster.dir));
		}
		else if (monster.type == Monster_type::FLY) {
			monsters.push_back(new Monster_Fly_1(monster.pos, monster.dir));
		}
		else if (monster.type == Monster_type::BAE) {
			monsters.push_back(new Monster_Bae(monster.pos, monster.dir));
		}
		else if (monster.type == Monster_type::Golam)
		{
			monsters.push_back(new Monster_Golam(monster.pos, monster.dir));
		}
		else if (monster.type == Monster_type::Dog)
		{
			monsters.push_back(new Monster_Dog(monster.pos, monster.dir));
		}
		else if (monster.type == Monster_type::Wizard)
		{
			monsters.push_back(new Monster_Wizard(monster.pos, monster.dir));
		}
		else if (monster.type == Monster_type::Gundam)
		{
			monsters.push_back(new Monster_Gundam(monster.pos, monster.dir));
		}
		else if (monster.type == Monster_type::FLYT)
		{
			monsters.push_back(new Monster_Fly(monster.pos, monster.dir));

		}
	}
}

void spawn_wantMonster() {
	if (IsKeyPressed(KEY_F5)){
		monster_spawn.push_back(Monster_spawn(Golam, { 1980,WINDOW_HEIGHT / 2 + 200 }, LEFT));
	}
	if (IsKeyPressed(KEY_F6)) {
		monster_spawn.push_back(Monster_spawn(Dog, { 1980,WINDOW_HEIGHT / 2 + 200 }, LEFT));
	}
	if (IsKeyPressed(KEY_F7)) {
		monster_spawn.push_back(Monster_spawn(Wizard, { 1980,WINDOW_HEIGHT / 2 + 200 }, LEFT));
		monster_spawn.push_back(Monster_spawn(Wizard, { 0, WINDOW_HEIGHT / 2 + 200 }, RIGHT));
	}
	if (IsKeyPressed(KEY_F8)) {
		monster_spawn.push_back(Monster_spawn(Gundam, { 1980,WINDOW_HEIGHT / 2 + 200 }, LEFT));
	}
	if (IsKeyPressed(KEY_F9)) {
		monster_spawn.push_back(Monster_spawn(FLYT, { 1980,WINDOW_HEIGHT / 2}, LEFT));
	}
}




std::vector<Monster*> return_monsters() {
	return monsters;
}

Monster::Monster(Vector2 position, Direction direction) :
	isfall(false), fall_pos({0,0}),isfish(false), max_hp(100), hp(100), atk(10),
	speed(5.0f), attack_range(5.0f), get_force(0),
	is_hit(0), hitcolor({ 255,0,0 }),
	pos(position), m_direc(direction),
	Texture_monster(Texture_monsters),
	size({ 100,100 }),
	anime_size({ 100,100 }) {
}
Monster::~Monster() {}

void Monster::MoveState(float dt, Player& player) {}
void Monster::Attack_State(float dt, Player& player) {}
void Monster::Die_State(float dt, Player& player) {}
void Monster::Hit_State(float dt, Player& player) {}
void Monster::Stop_State(float dt, Player& player) {}

void Monster::Attack_Player(float dt, Player& player) {}

void Monster::Draw_anime(float dt) {}
void Monster::Draw_hpuI() {
	if (isfish) {
		return;
	}


	float hp_width = (float)hp / (float)max_hp * 98.0f;
	DrawRectangle(pos.x -50, pos.y - size.y - 50, 100, 10, BLACK);
	DrawRectangle(pos.x + 1 -49, pos.y - size.y - 50 + 1, 98, 8, WHITE);
	DrawRectangle(pos.x + 1 -49, pos.y - size.y - 50 + 1, hp_width, 8, RED);
}

Rectangle Monster::Return_Rect() {
	return { pos.x, pos.y, size.x, size.y };
}
Vector2 Monster::Return_Pos() {
	return pos;
}
Direction Monster::Return_Direc() {
	return m_direc;
}


void Monster::Update(float dt, Player& player) {
	if (m_state == DIE) {
		return;
	}
	if(isfall)
	{
		return;
	}
	MoveState(dt, player);
	Attack_State(dt, player);
	Die_State(dt, player);
	Hit_State(dt, player);

	//
	Update_Force(dt);
	Update_Ahit(dt);
}
void Monster::Get_Force(Vector2 add_force) {
	get_force = add_force;
}
void Monster::Update_Force(float dt) {
	if (abs(get_force.x) < 30) {
		get_force.x = 0;
		return;
	}
	if (m_direc == RIGHT) {
		pos.x -= speed * dt;
	}
	else {
		pos.x += speed * dt;
	}
	pos.x += get_force.x * dt;
	get_force.x -= get_force.x / 50;
}

void Monster::Draw(float dt) {
	if (Monster_State::DIE == m_state) {
		is_dead();
		return;
	}
	if (isfall)
	{
		DrawTexturePro(TextureFall,
			{ 26,106,224, 106 },
			{ fall_pos.x, fall_pos.y , (float)200, (float)200 },
			{ 100 ,0 }, 0.0f, WHITE);
		pos.y += 500 * dt;
		if (pos.y > 1000) {
			m_state = DIE;
		}
		return;
	}
	Draw_anime(dt);
	Draw_hpuI();
	//DrawRectangle(pos.x, pos.y, size_x, size_y, RED);
}
void Monster::Draw2(float dt) {
	if (isfall)
	{
		Draw_anime(dt);
		Draw_hpuI();
	}


	//DrawRectangle(pos.x, pos.y, size_x, size_y, RED);
}
void Monster::Update_Ahit(float dt) {
	if (!ais_hit) {
		return;
	}
	else if (ais_hit) {
		ahit_timer += dt;
		if (ahit_timer > ahit_during) {
			ais_hit = false;
			ahit_timer = 0;
			m_state = MOVE;
		}
	}
}

void Monster::Get_Damage(int damage) {
	if (m_state == STOP) {
		return;
	}
	hp -= damage;

	if (hp < 0) {
		hp = 0;
	}

	is_hit = true;

	ais_hit = true;
	ahit_timer = 0;

	m_state = HIT;
}

void Monster::Base_KnockBack() {
	int dir = 1;
	if (m_direc == RIGHT) {
		dir = -1;
	}
	this->Get_Force({ (float)50 * dir, 0 });
}

bool Monster::is_dead() {
	return m_state == DIE;
}

#pragma region Monster_Golam
/// 
Monster_Golam::Monster_Golam(Vector2 position, Direction direction)
	:Monster(position, direction) {
	this->max_hp = 20;
	this->atk = 8;
	this->speed = 100;

	this->attack_range = 188;
	this->attack_coolTime = 4;

	this->size = { 191 * 1.2 / 2, 285 * 1.2 / 2 };

	this->Texture_monster = Texture_monster_Golam;

	////////////
	this->hp = max_hp;
	this->attack_timer = 0;
	this->pos = position;
	this->anime_size = size;
	this->anime_rotate = 0;

	this->m_direc = direction;
	this->m_state = MOVE;
}

Monster_Golam::~Monster_Golam() {}
/*
move 스테이트가 아닐때 실행안함
방향에 따라 한쪽으로 계속 움직임
사정거리안에 플레이어가 있으면
Attack_State변경
*/
void Monster_Golam::MoveState(float dt, Player& player) {
	if (m_state != MOVE)
	{
		return;
	}
	if (m_direc == RIGHT) {
		pos.x += speed * dt;
	}
	else {
		pos.x -= speed * dt;
	}

	if (player.Return_Pos().x <= pos.x + attack_range &&
		player.Return_Pos().x >= pos.x - attack_range) {
		m_state = ATTACK;
		attack_timer = attack_coolTime / 2;//선 공격 쿨타임
	}
}
/*
attack state가 아닐때 실행안함
거리가 멀어지면 movestate로 변경
쿨타임 제기 시작
쿨이 돌때마다 플레이어 공격

거리가 멀어지면 movestate로 변경
*/
void Monster_Golam::Attack_State(float dt, Player& player) {
	if (m_state != ATTACK)
	{
		return;
	}
	if (player.Return_Pos().x > pos.x + attack_range ||
		player.Return_Pos().x < pos.x - attack_range) {
		m_state = MOVE;
		return;
	}
	if (attack_timer >= attack_coolTime) {
		//std::cout << "Getcool" << std::endl;
		attack_timer = 0;
		//Attack_Player(dt, player);
		return;
	}
	attack_timer += dt;
}
//주금

void Monster_Golam::Die_State(float dt, Player& player) {
	if (isfall) {
		return;
	}
	if (hp <= 0) {
		isfall = true;
		fall_pos = pos;
	}
}

/*플레이어 공격로직
플레이어 사각형 가져오기
몬스터 사각형 가져오기
퉁돌이면 데미지

인데 "몬스터 사각형 가져오기"이걸
공격 collision 을 따로 만드는 방식으로 바꿀거임
*/

void Monster_Golam::Attack_Player(float dt, Player& player) {
	player.Get_Damage(atk);
	//std::cout << "Monster Attack Player" << std::endl;
	return;
	//std::cout << "Try Attack" << std::endl;
}

Rectangle Monster_Golam::Return_Rect() {
	return { pos.x - size.x / 2, pos.y - size.y, size.x, size.y };
}

void Monster_Golam::Draw_anime(float dt) {
	int direction = 1;
#pragma region anime
	if (m_direc == RIGHT) {
		direction = -1;
	}

	if (m_state == ATTACK) {
		//anime_rotate = 0;
		anime_timer = 0;
	}
	else if (m_state == MOVE) {
		if (anime_timer < 0.4) {
			if (anime_rotate == 12) {
				anime_size.x = size.x;
				anime_size.y = size.y;
			}
			anime_rotate = -2;
		}
		else if (anime_timer < 0.8) {
			if (anime_rotate == -2) {
				anime_size.x = size.x;
				anime_size.y = size.y;
			}
			anime_rotate = 12;
		}
		else {
			anime_timer = 0;
		}

		if (anime_timer > 0.35 && anime_timer < 0.4) {
			anime_size.y -= 500 * dt;
		}
		if (anime_timer > 0.75 && anime_timer < 0.8) {
			anime_size.y -= 500 * dt;
		}
	}
	else if (m_state == HIT) {
		if (m_direc == RIGHT) {
			anime_rotate = -7;
		}
		else {
			anime_rotate = 7;
		}
	}
	if (m_state == DIE) {

	}

#pragma endregion
	Color ahit_color = WHITE;

	if (ais_hit) {
		ahit_color = RED;
	}
	else {
		ahit_color = WHITE;
	}

	DrawTexturePro(Texture_monster,
		{ 0, 0,
		(float)191 * direction, 285 },
		{ pos.x, pos.y,
		anime_size.x, anime_size.y },
		{ anime_size.x / 2, anime_size.y },
		anime_rotate, ahit_color);

	if (Get_Draw_Collider()) {
		DrawRectangleLinesEx(
			{
				pos.x - anime_size.x / 2,
				pos.y - anime_size.y ,
				anime_size.x,
				anime_size.y
			}, 3, BLUE
		);
		DrawRectangleLinesEx(
			Return_Rect(), 1, RED
		);
		DrawCircle(pos.x, pos.y,
			10, RED);
	}
	anime_timer += dt;
}


#pragma endregion

#pragma region Monster_Wizard
/// 
Monster_Wizard::Monster_Wizard(Vector2 position, Direction direction)
	:Monster(position, direction) {
	this->max_hp = 9;
	this->atk = 18;
	this->speed = 100;

	this->attack_range = 550;
	this->attack_coolTime = 4;

	this->Texture_monster = Texture_monster_Wizard;

	this->idle_img = { 10,7,151,223 };
	this->attack_ready_img = { 230,21,383, 207 };
	this->zoom = 0.8f;

	////////////
	this->hp = max_hp;
	this->attack_timer = 0;
	this->pos = position;
	this->anime_cut = idle_img;
	this->size = { anime_cut.width * zoom, anime_cut.height * zoom }
	;
	this->anime_size = size;
	this->anime_rotate = 0;


	this->m_direc = direction;
	this->m_state = MOVE;
	this->attack = false;
}

Monster_Wizard::~Monster_Wizard() {}

void Monster_Wizard::MoveState(float dt, Player& player) {
	if (m_state != MOVE)
	{
		return;
	}
	if (m_direc == RIGHT) {
		pos.x += speed * dt;
	}
	else {
		pos.x -= speed * dt;
	}
	if (player.Return_Pos().x < pos.x + attack_range &&
		player.Return_Pos().x > pos.x - attack_range) {
		m_state = ATTACK;
		attack_timer = attack_coolTime / 2;//선 공격 쿨타임

		anime_cut = attack_ready_img;
		size = { anime_cut.width * zoom, anime_cut.height * zoom };
		anime_size = size;
	}
}

void Monster_Wizard::Attack_State(float dt, Player& player) {
	if (m_state != ATTACK)
	{
		return;
	}
	if (player.Return_Pos().x > pos.x + attack_range ||
		player.Return_Pos().x < pos.x - attack_range) {
		m_state = MOVE;
		anime_cut = idle_img;
		size = { anime_cut.width * zoom, anime_cut.height * zoom };
		anime_size = size;
		return;
	}
	if (attack_timer >= attack_coolTime) {
		//std::cout << "Getcool" << std::endl;
		attack_timer = 0;
		Attack_Player(dt, player);
		return;
	}
	attack_timer += dt;
}
//주금
void Monster_Wizard::Die_State(float dt, Player& player) {
	if (isfall) {
		return;
	}
	if (hp <= 0) {
		isfall = true;
		fall_pos = pos;
	}
}

void Monster_Wizard::Hit_State(float dt, Player& player) {
	if (m_state != HIT)
	{
		return;
	}
	else {
		anime_cut = idle_img;
		size = { anime_cut.width * zoom, anime_cut.height * zoom };
		anime_size = size;
	}
}

void Monster_Wizard::Attack_Player(float dt, Player& player) {
	monster_spawn.push_back(Monster_spawn(FISH, pos, m_direc));

	//std::cout << "Monster Attack Player Get Fish " << std::endl;
	return;
	//std::cout << "Try Attack" << std::endl;
}

Rectangle Monster_Wizard::Return_Rect() {
	return { pos.x - size.x / 2, pos.y - size.y, size.x / 8 * 7, size.y };
}

void Monster_Wizard::Draw_anime(float dt) {

	int direction = 1;
#pragma region anime
	if (m_direc == RIGHT) {
		direction = -1;
	}

	if (m_state == ATTACK) {
		//anime_rotate = 0;
		anime_timer = 0;
		anime_rotate = 0;

		if (attack_coolTime - 0.1 < attack_timer) {

			anime_size.y -= 200 * dt;
			if (m_direc == RIGHT) {
				anime_rotate = -5;
			}
			else {
				anime_rotate = 5;
			}
		}
		else if (attack_timer < 0.1) {
			anime_size.y += 200 * dt;
			if (m_direc == RIGHT) {
				anime_rotate = -8;
			}
			else {
				anime_rotate = 8;
			}
		}
		else {
			anime_size.y = size.y;
		}
	}
	else if (m_state == MOVE) {
		if (anime_timer < 0.4) {
			if (anime_rotate == 5) {
				anime_size.x = size.x;
				anime_size.y = size.y;
			}
			anime_rotate = -5;
		}
		else if (anime_timer < 0.8) {
			if (anime_rotate == -5) {
				anime_size.x = size.x;
				anime_size.y = size.y;
			}
			anime_rotate = 5;
		}
		else {
			anime_timer = 0;
		}

		if (anime_timer > 0.35 && anime_timer < 0.4) {
			anime_size.y -= 500 * dt;
		}
		if (anime_timer > 0.75 && anime_timer < 0.8) {
			anime_size.y -= 500 * dt;
		}
	}
	else if (m_state == HIT) {
		if (m_direc == RIGHT) {
			anime_rotate = -7;
		}
		else {
			anime_rotate = 7;
		}
	}
	if (m_state == DIE) {

	}

#pragma endregion

	Color ahit_color = WHITE;
	if (ais_hit) {
		ahit_color = RED;
	}
	else {
		ahit_color = WHITE;
	}

	DrawTexturePro(Texture_monster,
		{
			anime_cut.x ,
			anime_cut.y,
			anime_cut.width * direction,
			anime_cut.height
		},
		{ pos.x, pos.y,
		anime_size.x, anime_size.y },
		{ anime_size.x / 2, anime_size.y },
		anime_rotate, ahit_color);

	if (Get_Draw_Collider()) {
		DrawRectangleLinesEx(
			{
				pos.x - anime_size.x / 2,
				pos.y - anime_size.y ,
				anime_size.x,
				anime_size.y
			}, 3, BLUE
		);
		DrawRectangleLinesEx(
			Return_Rect(), 1, RED
		);
		DrawCircle(pos.x, pos.y,
			10, RED);
	}
	anime_timer += dt;
}
#pragma endregion

#pragma region Monster_Fish
/// 
Monster_Fish::Monster_Fish(Vector2 position, Direction direction)
	:Monster(position, direction) {
	this->isfish = true;
	this->max_hp = 1;
	this->atk = 5;
	this->speed = 300;

	this->attack_range = 1;
	this->attack_coolTime = 2;

	this->size = { 225 / 2, 84 / 2 };

	this->Texture_monster = Texture_monster_Wizard;
	////////////
	this->hp = max_hp;
	this->attack_timer = 0;
	this->pos = position;
	this->anime_size = size;

	this->m_direc = direction;
	this->m_state = ATTACK;
}

Monster_Fish::~Monster_Fish() {}

void Monster_Fish::MoveState(float dt, Player& player) {
	if (m_state != MOVE)
	{
		return;
	}

	if (m_direc == RIGHT) {
		pos.x += speed;
	}
	else {
		pos.x -= speed;
	}
	if (player.Return_Pos().x <= pos.x + attack_range ||
		player.Return_Pos().x >= pos.x - attack_range) {
		m_state = ATTACK;
		attack_timer = attack_coolTime / 2;//선 공격 쿨타임
	}
}

void Monster_Fish::Attack_State(float dt, Player& player) {
	if (m_state != ATTACK) {
		return;
	}
	//std::cout << "Monster Attack Player Fish s" << std::endl;
	//std::cout << "Monster Attack Player Fish sadafda" << std::endl;
	if (m_direc == RIGHT) {
		pos.x += speed * dt;
	}
	else {
		pos.x -= speed * dt;
	}

	Attack_Player(dt, player);
}
void Monster_Fish::Die_State(float dt, Player& player) {
	if (isfall) {
		return;
	}
	if (hp <= 0) {
		isfall = true;
		fall_pos = pos;
	}
}
Rectangle Monster_Fish::Return_Rect() {
	return {
		pos.x - anime_size.x / 2, pos.y - anime_size.y / 2,
		anime_size.x,
		anime_size.y
	};
}
void Monster_Fish::Attack_Player(float dt, Player& player) {
	//std::cout << "FISH HIT?" << std::endl;
	Rectangle player_rect = player.Return_Rect();
	player_rect.x += 50;
	player_rect.width -= 100;
	//DrawRectangleLinesEx(player_rect, 3, YELLOW);
	
	Rectangle monster_rect = Return_Rect();
	if (m_direc == LEFT) {
		monster_rect.x += monster_rect.width;
	}
	//DrawRectangleLinesEx(monster_rect, 3, YELLOW);
	if (CheckCollisionRecs(player_rect, monster_rect)) {
		std::cout << "FISH HIT!" << std::endl;
		player.Get_Damage(atk);
		m_state = DIE;
	}
}



void Monster_Fish::Draw_anime(float dt) {
	int direction = 1;
	if (m_direc == RIGHT) {
		direction = -1;
	}

	DrawTexturePro(Texture_monster,
		{ 43 ,288,
		(float)230 * direction,88 },
		{ pos.x, pos.y - 100 , anime_size.x, anime_size.y },
		{ 0 ,0 }, 0, WHITE);

	anime_timer += GetFrameTime();
}
#pragma endregion

#pragma region Monster_Dog
Monster_Dog::Monster_Dog(Vector2 position, Direction direction)
	:Monster(position, direction) {
	this->max_hp = 12;
	this->atk = 2;
	this->speed = 400;

	this->attack_range = 168;
	this->attack_coolTime = 1.7f;


	this->Texture_monster = Texture_monster_Dog;
	//3,32,492,230    570,45,590, 230 1148, 6, 485, 287 
	this->idle_img = { 3,32,492,230 };
	this->attack_img = { 570,45,590, 230 };
	this->hit_img = { 1148, 6, 485, 287 };
	this->zoom = 2.6f;

	this->size = { anime_cut.width / zoom, anime_cut.height / zoom };

	////////////
	this->hp = max_hp;
	this->attack_timer = 0;
	this->pos = position;
	this->anime_cut = idle_img;
	this->anime_size = size;

	this->m_direc = direction;
	this->m_state = MOVE;
}

Monster_Dog::~Monster_Dog() {}

void Monster_Dog::MoveState(float dt, Player& player) {
	if (m_state != MOVE)
	{
		return;
	}
	if (m_direc == RIGHT) {
		pos.x += speed * dt;
	}
	else {
		pos.x -= speed * dt;
	}


	if (player.Return_Pos().x < pos.x + attack_range &&
		player.Return_Pos().x > pos.x - attack_range) {
		m_state = ATTACK;
		attack_timer = attack_coolTime / 2;//선 공격 쿨타임

		anime_cut = attack_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
	else {
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
}

void Monster_Dog::Attack_State(float dt, Player& player) {
	if (m_state != ATTACK)
	{
		return;
	}
	if (player.Return_Pos().x > pos.x + attack_range ||
		player.Return_Pos().x < pos.x - attack_range) {
		m_state = MOVE;
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
		attack_timer = 0;
		return;
	}

	if (attack_timer < attack_coolTime / 2) {
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
	else if (attack_timer < attack_coolTime * 0.8) {
		anime_cut = attack_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
	else if (attack_timer >= attack_coolTime) {
		attack_timer = 0;
		Attack_Player(dt, player);
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
	//
	//if (attack_timer >= attack_coolTime) {
	//	//std::cout << "Getcool" << std::endl;
	//	attack_timer = 0;
	//	Attack_Player(dt, player);
	//	anime_cut = idle_img;
	//	size = { anime_cut.width / zoom, anime_cut.height / zoom };
	//	anime_size = size;
	//	return;
	//}
	//else if (attack_timer > attack_coolTime / 2 && attack_timer < attack_coolTime) {
	//	anime_cut = attack_img;
	//	size = { anime_cut.width / zoom, anime_cut.height / zoom };
	//	anime_size = size;
	//}
	attack_timer += dt;
}
//주금
void Monster_Dog::Hit_State(float dt, Player& player) {
	if (m_state != HIT)
	{
		return;
	}
	else {
		anime_cut = hit_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
}
void Monster_Dog::Die_State(float dt, Player& player) {
	if (isfall) {
		return;
	}
	if (hp <= 0) {
		isfall = true;
		fall_pos = pos;
	}
}

void Monster_Dog::Attack_Player(float dt, Player& player) {
	Rectangle player_rect = player.Return_Rect();
	Rectangle monster_rect = Return_Rect();



	if (CheckCollisionRecs(player_rect, monster_rect)) {
		player.Get_Damage(atk);
		//std::cout << "Dog Monster Attack Player" << std::endl;
		return;
	}
	attack_timer = 0;
	//std::cout << "Dog Try Attack" << std::endl;
	return;
}

Rectangle Monster_Dog::Return_Rect() {
	return { pos.x - size.x / 2
		, pos.y - size.y, size.x, size.y };
}

void Monster_Dog::Draw_anime(float dt) {
	int direction = 1;
#pragma region anime
	if (m_direc == RIGHT) {
		direction = -1;
	}

	if (m_state == ATTACK) {
		//anime_rotate = 0;
		anime_timer = 0;


		if (attack_timer >= 1.1 && attack_timer <= 1.7) {

			if (m_direc == RIGHT) {
				anime_size.y = (anime_size.y + 28 * (1 - (attack_timer - 1.0f) / 0.5f));
				anime_rotate = 8;
			}
			else {
				anime_size.y = (anime_size.y + 28 * (1 - (attack_timer - 1.0f) / 0.5f));
				anime_rotate = -6;
			}
		}
		else if (attack_timer >= 0.5 && attack_timer < 1.1) {
			if (m_direc == RIGHT) {
				anime_size.y = (anime_size.y - 20 * (1 - (attack_timer - 0.5f) / 0.5f));
				anime_rotate = -10;
			}
			else {
				anime_size.y = (anime_size.y - 20 * (1 - (attack_timer - 0.5f) / 0.5f));
				anime_rotate = 10;
			}
		}
		else {
			anime_size.y = size.y;
			anime_rotate = 3;
		}

	}
	else if (m_state == MOVE) {

		if (anime_timer < 0.2) {
			anime_size.x = size.x;
			anime_size.y = size.y;

			if (m_direc == RIGHT) {
				anime_rotate = -8;
			}
			else {
				anime_rotate = 6;
			}
		}
		else if (anime_timer < 0.4) {
			if (anime_rotate == -2) {
				anime_size.x = size.x;
				anime_size.y = size.y;
			}
			if (m_direc == RIGHT) {
				anime_rotate = 3;
			}
			else {
				anime_rotate = -2;
			}
		}
		else {
			anime_timer = 0;
		}

		if (anime_timer > 0.35 && anime_timer < 0.4) {
			anime_size.y -= 100 * dt;
		}
		if (anime_timer > 0.75 && anime_timer < 0.8) {
			anime_size.y -= 100 * dt;
		}
	}
	else if (m_state == HIT) {
		if (m_direc == RIGHT) {
			anime_rotate = -17;
		}
		else {
			anime_rotate = 17;
		}
	}
	if (m_state == DIE) {

	}

#pragma endregion
	Color ahit_color = WHITE;
	if (ais_hit)
	{
		ahit_color = RED;
	}
	else {
		ahit_color = WHITE;
	}

	DrawTexturePro(Texture_monster,
		{
			anime_cut.x ,
			anime_cut.y,
			anime_cut.width * direction,
			anime_cut.height
		},
		{ pos.x, pos.y,
		anime_size.x, anime_size.y },
		{ anime_size.x / 2, anime_size.y },
		anime_rotate, ahit_color);

	if (Get_Draw_Collider()) {
		DrawRectangleLinesEx(
			{
				pos.x - anime_size.x / 2,
				pos.y - anime_size.y ,
				anime_size.x,
				anime_size.y
			}, 3, BLUE
		);
		DrawRectangleLinesEx(
			Return_Rect(), 1, RED
		);
		DrawCircle(pos.x, pos.y,
			10, RED);
	}

	anime_timer += dt;
}
#pragma endregion


#pragma region Monster_Gundam
/// 
Monster_Gundam::Monster_Gundam(Vector2 position, Direction direction)
	:Monster(position, direction) {
	this->max_hp = 10;
	this->atk = 1;
	this->speed = 60;

	this->attack_range = 380;
	this->attack_coolTime = 1;

	this->Texture_monster = Texture_monster_Gundam;

	this->idle_img = { 80, 0, 200, 180 };
	this->attack_img = { 260, 0, 265, 180 };

	////////////
	this->hp = max_hp;
	this->attack_timer = 0;
	this->pos = position;
	this->zoom = 1.4 / 1.6;
	this->anime_cut = idle_img;
	this->size = { anime_cut.width / zoom, anime_cut.height / zoom };

	this->anime_size = size;
	this->anime_rotate = 0;


	this->m_direc = direction;
	this->m_state = MOVE;
}

Monster_Gundam::~Monster_Gundam() {}


void Monster_Gundam::MoveState(float dt, Player& player) {
	if (m_state != MOVE)
	{
		return;
	}
	if (m_direc == RIGHT) {
		pos.x += speed * dt;
	}
	else {
		pos.x -= speed * dt;
	}
	if (player.Return_Pos().x < pos.x + attack_range &&
		player.Return_Pos().x > pos.x - attack_range) {
		m_state = ATTACK;
		attack_timer = attack_coolTime / 2;//선 공격 쿨타임

		anime_cut = attack_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
		//if (attack_coolTime - 0.1 < attack_timer) {
		//	anime_cut = idle_img;
		//	size = { anime_cut.width / zoom, anime_cut.height / zoom };
		//	anime_size = size;	
		//
		//}
	}
	else {
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
}

void Monster_Gundam::Attack_State(float dt, Player& player) {
	if (m_state != ATTACK)
	{
		return;
	}
	if (player.Return_Pos().x > pos.x + attack_range ||
		player.Return_Pos().x < pos.x - attack_range) {
		m_state = MOVE;
		anime_cut = idle_img;
		return;
	}
	if (attack_timer >= attack_coolTime) {
		//std::cout << "Getcool" << std::endl;
		attack_timer = 0;
		Attack_Player(dt, player);
		return;
	}
	attack_timer += dt;
}
//주금
void Monster_Gundam::Hit_State(float dt, Player& player) {
	if (m_state != HIT)
	{
		return;
	}
	else {
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
}

void Monster_Gundam::Die_State(float dt, Player& player) {
	if (isfall) {
		return;
	}
	if (hp <= 0) {
		isfall = true;
		fall_pos = pos;
	}
}

void Monster_Gundam::Attack_Player(float dt, Player& player) {
	player.Get_Damage(atk);

	return;
	//std::cout << "Try Attack" << std::endl;

}

Rectangle Monster_Gundam::Return_Rect() {
	if (m_state == ATTACK) {
		return { pos.x - (size.x / 2) + 10 + 20, pos.y - size.y + 40, size.x - 30 - 100, size.y - 40 };
	}
	return { pos.x - (size.x / 2) +10 , pos.y - size.y +40, size.x-30-30, size.y-40 };
}

void Monster_Gundam::Draw_anime(float dt) {

	int direction = 1;
#pragma region anime
	if (m_direc == RIGHT) {
		direction = -1;
	}

	if (m_state == ATTACK) {
		//anime_rotate = 0;
		anime_timer = 0;
		anime_rotate = 0;

		if (attack_coolTime - 0.1 < attack_timer) {

			anime_size.y -= 400 * dt;
			if (m_direc == RIGHT) {
				anime_rotate = -4;
			}
			else {
				anime_rotate = 4;
			}
		}
		else if (attack_timer < 0.1) {
			anime_size.y += 200 * dt;
			if (m_direc == RIGHT) {
				anime_rotate = -6;
			}
			else {
				anime_rotate = 6;
			}
		}
		else {
			anime_size.y = size.y;
		}
	}
	else if (m_state == MOVE) {
		if (anime_timer < 0.8) {
			if (anime_rotate == 5) {
				anime_size.x = size.x;
				anime_size.y = size.y;
			}
			anime_rotate = -5;
		}
		else if (anime_timer < 1.6) {
			if (anime_rotate == -5) {
				anime_size.x = size.x;
				anime_size.y = size.y;
			}
			anime_rotate = 5;
		}
		else {
			anime_timer = 0;
		}

		if (anime_timer > 0.35 && anime_timer < 0.4) {
			anime_size.y -= 500 * dt;
		}
		if (anime_timer > 0.75 && anime_timer < 0.8) {
			anime_size.y -= 500 * dt;
		}
	}
	else if (m_state == HIT) {
		if (m_direc == RIGHT) {
			anime_rotate = -7;
		}
		else {
			anime_rotate = 7;
		}
	}
	if (m_state == DIE) {

	}


#pragma endregion

	Color ahit_color = WHITE;
	if (ais_hit) {
		ahit_color = RED;
	}
	else {
		ahit_color = WHITE;
	}

	DrawTexturePro(Texture_monster,
		{
			anime_cut.x ,
			anime_cut.y,
			anime_cut.width * direction,
			anime_cut.height
		},
		{ pos.x, pos.y,
		anime_size.x, anime_size.y },
		{ anime_size.x / 2, anime_size.y },
		anime_rotate, ahit_color);

	if (Get_Draw_Collider()) {
		DrawRectangleLinesEx(
			{
				pos.x - anime_size.x / 2 / 9 * 7,
				pos.y - anime_size.y ,
				anime_size.x / 7 * 6,
				anime_size.y
			}, 3, BLUE
		);
		DrawRectangleLinesEx(
			Return_Rect(), 1, RED
		);
		DrawCircle(pos.x, pos.y,
			10, RED);
	}
	anime_timer += dt;
}
#pragma endregion


#pragma region Monster_Fly
/// 
Monster_Fly::Monster_Fly(Vector2 position, Direction direction)
	:Monster(position, direction) {
	this->max_hp = 10;
	this->atk = 8;
	this->speed = 150;

	this->attack_range = 400;

	this->Texture_monster = Texture_monster_Fly;

	this->idle_img = { 15,45,195,316 };

	////////////
	this->hp = max_hp;
	this->attack_timer = 0;
	this->pos = position;
	this->zoom = 2;
	this->anime_cut = idle_img;
	this->size = { anime_cut.width / zoom, anime_cut.height / zoom };

	this->anime_size = size;
	this->anime_rotate = 0;


	this->m_direc = direction;
	this->m_state = MOVE;
}

Monster_Fly::~Monster_Fly() {}


void Monster_Fly::MoveState(float dt, Player& player) {
	if (m_state != MOVE)
	{
		return;
	}
	if (m_direc == RIGHT) {
		pos.x += speed * dt;
	}
	else {
		pos.x -= speed * dt;
	}

	if (player.Return_Pos().x < pos.x + attack_range &&
		player.Return_Pos().x > pos.x - attack_range) {
		monster_spawn.push_back(Monster_spawn(FLY, pos, m_direc,0));  //플라이 위치맞춰서 생성
		monster_spawn.push_back(Monster_spawn(BAE, pos, m_direc,0));  // 가나디 위치맞춰서 생성
		m_state = DIE;
	}
}

void Monster_Fly::Attack_State(float dt, Player& player) {
	if (m_state != ATTACK)
	{
		return;
	}
}
//주금
void Monster_Fly::Hit_State(float dt, Player& player) {
	if (m_state != HIT)
	{
		return;
	}
}

void Monster_Fly::Die_State(float dt, Player& player) {
	if (isfall) {
		return;
	}
	if (hp <= 0) {
		isfall = true;
		fall_pos.x = pos.x;
		fall_pos.y = pos.y + 200;
	}
}

void Monster_Fly::Attack_Player(float dt, Player& player) {
	return;
}

Rectangle Monster_Fly::Return_Rect() {
	return { pos.x - size.x / 2, pos.y - size.y, size.x, size.y / 8 * 7 };
}

void Monster_Fly::Draw_anime(float dt) {

	int direction = 1;
#pragma region anime
	if (m_direc == RIGHT) {
		direction = -1;
	}

	if (m_state == MOVE) {
		if (m_direc == RIGHT)
		{
			anime_rotate = 8;
		}
		else {
			anime_rotate = -8;
		}
	}
	else if (m_state == HIT) {
		if (m_direc == RIGHT) {
			anime_rotate = -7;
		}
		else {
			anime_rotate = 7;
		}
	}


#pragma endregion
	Color ahit_color = WHITE;
	if (ais_hit) {
		ahit_color = RED;
	}
	else {
		ahit_color = WHITE;
	}

	DrawTexturePro(Texture_monster,
		{
			anime_cut.x ,
			anime_cut.y,
			anime_cut.width * direction,
			anime_cut.height
		},
		{ pos.x, pos.y,
		anime_size.x, anime_size.y },
		{ anime_size.x / 2, anime_size.y },
		anime_rotate, ahit_color);

	if (Get_Draw_Collider()) {
		DrawRectangleLinesEx(
			{
				pos.x - anime_size.x / 2,
				pos.y - anime_size.y ,
				anime_size.x,
				anime_size.y / 8 * 7
			}, 3, BLUE
		);
		DrawRectangleLinesEx(
			Return_Rect(), 1, RED
		);
		DrawCircle(pos.x, pos.y,
			10, RED);
	}
	anime_timer += dt;
}
#pragma endregion

#pragma region Monster_Fly_1
/// 
Monster_Fly_1::Monster_Fly_1(Vector2 position, Direction direction)
	:Monster(position, direction) {
	this->max_hp = 10;
	this->atk = 0;
	this->speed = 150;

	this->attack_range = 400;

	this->Texture_monster = Texture_monster_Fly_1;
	//15, 45, 195, 316   200,178,240,306   400,178, 230, 306
	this->idle_img = { 15, 45, 195, 316 };

	////////////
	this->hp = max_hp;
	this->attack_timer = 0;
	this->pos = position;
	this->zoom = 2;
	this->anime_cut = idle_img;
	this->size = { anime_cut.width / zoom, anime_cut.height / zoom };

	this->anime_size = size;
	this->anime_rotate = 0;


	this->m_direc = direction;
	this->m_state = MOVE;
}

Monster_Fly_1::~Monster_Fly_1() {}


void Monster_Fly_1::MoveState(float dt, Player& player) {
	if (m_state != MOVE)
	{
		return;
	}
	if (m_direc == RIGHT) {
		pos.x += speed * dt;
		if (pos.x > WINDOW_WIDTH + 200) {
			m_state = DIE;
		}
	}
	else {
		pos.x -= speed * dt;
		if (pos.x < -200) {
			m_state = DIE;
		}
	}
	if (player.Return_Pos().x < pos.x + attack_range &&
		player.Return_Pos().x > pos.x - attack_range && drop == false) {

		m_state = STOP;
	}
}

void Monster_Fly_1::Stop_State(float dt, Player& player) {
	if (m_state != STOP)
	{
		return;
	}
}

void Monster_Fly_1::Attack_State(float dt, Player& player) {
	if (m_state != ATTACK)
	{
		return;
	}
}
//주금
void Monster_Fly_1::Hit_State(float dt, Player& player) {
	if (m_state != HIT)
	{
		return;
	}
}

void Monster_Fly_1::Die_State(float dt, Player& player) {
	if (isfall) {
		return;
	}
	if (hp <= 0) {
		isfall = true;
		fall_pos.x = pos.x ;
		fall_pos.y = pos.y +200;
	}
}

void Monster_Fly_1::Attack_Player(float dt, Player& player) {
	return;
}

Rectangle Monster_Fly_1::Return_Rect() {
	return { pos.x - size.x / 2, pos.y - size.y, size.x, size.y / 2 };
}

void Monster_Fly_1::Draw_anime(float dt) {

	int direction = 1;
#pragma region anime
	if (m_direc == RIGHT) {
		direction = -1;
	}

	if (m_state == MOVE) {
		if (m_direc == RIGHT)
		{
			anime_rotate = 8;
		}
		else {
			anime_rotate = -8;
		}
	}
	else if (m_state == HIT) {
		if (m_direc == RIGHT) {
			anime_rotate = -7;
		}
		else {
			anime_rotate = 7;
		}
	}
	else if (m_state == STOP && drop == false) {
		anime_rotate = 0;

		if (anime_timer > 1.2) {
			drop = true;
			m_state = MOVE;
		}
		else if (anime_timer < 0.2) {
			pos.y += 5;
			anime_size.y += 5;
			if (m_direc == RIGHT) {
				anime_rotate = 5;
			}
			else {
				anime_rotate = -5;
			}
		}
		else if (anime_timer < 0.4) {
			pos.y -= 8;
			anime_size.y -= 8;
			if (m_direc == RIGHT) {
				anime_rotate = -2;
			}
			else {
				anime_rotate = 2;
			}
		}
		else if (anime_timer < 0.5) {
			pos.y += 6;
			anime_size.y += 6;
			anime_rotate = 0;
		}
	}


#pragma endregion

	Color ahit_color = WHITE;
	if (ais_hit) {
		ahit_color = RED;
	}
	else {
		ahit_color = WHITE;
	}

	DrawTexturePro(Texture_monster,
		{
			anime_cut.x ,
			anime_cut.y,
			anime_cut.width * direction,
			anime_cut.height
		},
		{ pos.x, pos.y,
		anime_size.x, anime_size.y },
		{ anime_size.x / 2, anime_size.y },
		anime_rotate, ahit_color);

	if (Get_Draw_Collider()) {
		DrawRectangleLinesEx(
			{
				pos.x - anime_size.x / 2,
				pos.y - anime_size.y ,
				anime_size.x,
				anime_size.y / 2
			}, 3, BLUE
		);
		DrawRectangleLinesEx(
			Return_Rect(), 1, RED
		);
		DrawCircle(pos.x, pos.y,
			10, RED);
	}
	anime_timer += dt;
}
#pragma endregion

#pragma region Monster_Bae
/// 
Monster_Bae::Monster_Bae(Vector2 position, Direction direction)
	:Monster(position, direction) {
	//std::cout << "Draw Bae" << std::endl;

	this->max_hp =1;
	this->atk = 1;
	this->speed = 300;

	this->attack_range = 80;
	this->attack_coolTime = 0.3;

	this->Texture_monster = Texture_monster_Fly_1;

	this->idle_img = { 200,178,240,306 };
	this->attack_img = { 400,178, 230, 306 };

	////////////
	this->hp = max_hp;
	this->attack_timer = 0;
	this->pos = position;
	this->zoom = 2;
	this->anime_cut = idle_img;
	this->size = { anime_cut.width / zoom, anime_cut.height / zoom };

	this->anime_size = size;
	this->anime_rotate = 0;


	this->m_direc = direction;
	this->m_state = MOVE;
}

Monster_Bae::~Monster_Bae() {}


void Monster_Bae::MoveState(float dt, Player& player) {
	if (m_state != MOVE)
	{
		return;
	}
	if (m_direc == RIGHT) {
		pos.x += speed * dt;
	}
	else {
		pos.x -= speed * dt;
	}
	if (player.Return_Pos().x < pos.x + 400 &&
		player.Return_Pos().x > pos.x - 400 && drop == false) {

		m_state = STOP;
	}

	if (player.Return_Pos().x < pos.x + attack_range &&
		player.Return_Pos().x > pos.x - attack_range && drop == true) {
		m_state = ATTACK;
		attack_timer = attack_coolTime / 2;//선 공격 쿨타임

		anime_cut = attack_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
	else {
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
}

void Monster_Bae::Stop_State(float dt, Player& player) {
	if (m_state != STOP)
	{
		return;
	}
}

void Monster_Bae::Attack_State(float dt, Player& player) {
	if (m_state != ATTACK)
	{
		return;
	}
	if (player.Return_Pos().x > pos.x + attack_range ||
		player.Return_Pos().x < pos.x - attack_range) {
		m_state = MOVE;
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
		attack_timer = 0;
		return;
	}

	attack_timer += dt;

	if (attack_timer < attack_coolTime / 2) {
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
	else if (attack_timer < attack_coolTime * 0.8) {
		anime_cut = attack_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
	else if (attack_timer >= attack_coolTime) {
		attack_timer = 0;
		Attack_Player(dt, player);
		anime_cut = idle_img;
		size = { anime_cut.width / zoom, anime_cut.height / zoom };
		anime_size = size;
	}
}
//주금
void Monster_Bae::Hit_State(float dt, Player& player) {
	if (m_state != HIT)
	{
		return;
	}
}
void Monster_Bae::Die_State(float dt, Player& player) {
	if (isfall) {
		return;
	}
	if (hp <= 0) {
		isfall = true;
		fall_pos.x = pos.x;
		fall_pos.y = pos.y -50;
	}
}

void Monster_Bae::Attack_Player(float dt, Player& player) {
	Rectangle player_rect = player.Return_Rect();
	Rectangle monster_rect = Return_Rect();

	if (CheckCollisionRecs(player_rect, monster_rect)) {
		player.Get_Damage(atk);
		return;
	}
	attack_timer = 0;
	return;
}

Rectangle Monster_Bae::Return_Rect() {
	return { pos.x - size.x / 2, pos.y - size.y, size.x, size.y / 2 };
}

void Monster_Bae::Draw_anime(float dt) {
	int direction = 1;
#pragma region anime
	if (m_direc == RIGHT) {
		direction = -1;
	}

	if (m_state == MOVE) {
		if (anime_timer < 0.2) {
			anime_size.x = size.x;
			anime_size.y = size.y;

			if (m_direc == RIGHT) {
				anime_rotate = -8;
			}
			else {
				anime_rotate = 6;
			}
		}
		else if (anime_timer < 0.4) {
			if (anime_rotate == -2) {
				anime_size.x = size.x;
				anime_size.y = size.y;
			}
			if (m_direc == RIGHT) {
				anime_rotate = 3;
			}
			else {
				anime_rotate = -2;
			}
		}
		else {
			anime_timer = 0;
		}

		if (anime_timer > 0.35 && anime_timer < 0.4) {
			anime_size.y -= 100 * dt;
		}
		if (anime_timer > 0.75 && anime_timer < 0.8) {
			anime_size.y -= 100 * dt;
		}
	}

	else if (m_state == STOP && drop == false) {
		anime_rotate = 0;
		pos.y += 3;

		if (anime_timer > 1.65) {
			drop = true;
			m_state = MOVE;
		}
		else if (anime_timer < 0.2) {
			anime_rotate += 2;
		}
		else if (anime_timer < 0.4) {
			anime_rotate -= 4;
		}
		else if (anime_timer < 0.6) {
			anime_rotate += 4;
		}
		else if (anime_timer < 0.8) {
			anime_rotate -= 4;
		}
		else if (anime_timer < 1.0) {
			anime_rotate += 4;
		}
		else if (anime_timer < 1.2) {
			anime_rotate -= 4;
		}
		else if (anime_timer < 1.4) {
			anime_rotate += 4;
		}
		else if (anime_timer < 1.6) {
			anime_rotate -= 4;
		}
		else {
			anime_rotate = 0;
		}
	}

	else if (m_state == HIT) {
		if (m_direc == RIGHT) {
			anime_rotate = -17;
		}
		else {
			anime_rotate = 17;
		}
	}
	else if (m_state == ATTACK) {
		//anime_rotate = 0;
		anime_timer = 0;

		//0.3 쿨타임 기준임
		if (attack_timer < 0.2) {
			anime_size.y -= 10;
			if (m_direc == RIGHT) {
				anime_rotate -= 2;
			}
			else {
				anime_rotate += 2;
			}
		}
		else if (attack_timer < 0.28) {
			anime_size.y += 20;
			if (m_direc == RIGHT) {
				anime_rotate += 3;
			}
			else {
				anime_rotate -= 3;
			}
		}
		else {
			anime_size.y = size.y;
			anime_rotate = 0;
		}

	}



#pragma endregion

	Color ahit_color = WHITE;
	if (ais_hit) {
		ahit_color = RED;
	}
	else {
		ahit_color = WHITE;
	}

	DrawTexturePro(Texture_monster,
		{
			anime_cut.x ,
			anime_cut.y,
			anime_cut.width * direction,
			anime_cut.height
		},
		{ pos.x, pos.y,
		anime_size.x, anime_size.y },
		{ anime_size.x / 2, anime_size.y },
		anime_rotate, ahit_color);

	if (Get_Draw_Collider()) {
		DrawRectangleLinesEx(
			{
				pos.x - anime_size.x / 2,
				pos.y - anime_size.y ,
				anime_size.x,
				anime_size.y / 2
			}, 3, BLUE
		);
		DrawRectangleLinesEx(
			Return_Rect(), 1, RED
		);
		DrawCircle(pos.x, pos.y,
			10, RED);
	}
	anime_timer += dt;
}
#pragma endregion