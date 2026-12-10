#include "Player.h"
#include"Attack.h"

Texture2D Texture_playeridle;
Texture2D Texture_playerattack_motar;
Texture2D Texture_playerattack_blink;
Texture2D Texture_playerattack_push1;
Texture2D Texture_playerattack_push2;

void LoadPlayer_Image() {
	Texture_playeridle = LoadTexture("player.png");
	Texture_playerattack_motar = LoadTexture("player_motar.png");
	Texture_playerattack_blink = LoadTexture("blink.png");
	Texture_playerattack_push1 = LoadTexture("playerwizard1.png");
	Texture_playerattack_push2 = LoadTexture("playerwizard2.png");
}

Attack_cooltime Base_Attack_cool = { 50.0f, 3.0f, 10, 10 };
Attack_cooltime Bomb_Attack_cool = { 50.0f, 4.0f, 100, 100 };
Attack_cooltime Push_Attack_cool = { 50.0f, 5.0f, 2, 2 };
Attack_cooltime Plate_Attack_cool = { 50.0f, 9.0f, 100, 100 };

void ResetAttack() {
	Base_Attack_cool = { 50.0f, 3.0f, 10, 10 };
	Bomb_Attack_cool = { 50.0f, 4.0f, 100, 100 };
	Push_Attack_cool = { 50.0f, 5.0f, 2, 2 };
	Plate_Attack_cool = { 50.0f, 9.0f, 100, 100 };
}

	




#define UI_SIZE1 100
#define UI_SIZE2 6
#define Y_POS  WINDOW_HEIGHT / 5 * 4

void AttackUI(Player& player) {
	float fir_rec = UI_SIZE1 ;
	float sec_rec = UI_SIZE1 + UI_SIZE2*2;

	Color outui_color1 = WHITE;
	Color outui_color2 = WHITE;
	Color outui_color3 = WHITE;
	Color outui_color4 = WHITE;

	if (player.Return_Animation_State() == attack_mortar) {
		outui_color1 = RED;
	}
	if (player.Return_Animation_State() == attack_bomb) {
		outui_color2 = RED;
	}
	if (player.Return_Animation_State() == attack_push) {
		outui_color3 = RED;
	}
	if (player.Return_Animation_State() == attack_plate) {
		outui_color4 = RED;
	}

	DrawRectangle(WINDOW_WIDTH / 5, Y_POS, sec_rec, sec_rec, outui_color1);
	DrawRectangle(WINDOW_WIDTH / 5 * 2, Y_POS, sec_rec, sec_rec, outui_color2);
	DrawRectangle(WINDOW_WIDTH / 5 * 3, Y_POS, sec_rec, sec_rec, outui_color3);
	DrawRectangle(WINDOW_WIDTH / 5 * 4, Y_POS, sec_rec, sec_rec, outui_color4);

	DrawRectangle(WINDOW_WIDTH / 5 + UI_SIZE2, Y_POS + UI_SIZE2, fir_rec, fir_rec, { 50,50,50,200 });
	DrawRectangle(WINDOW_WIDTH / 5 *2 + UI_SIZE2, Y_POS + UI_SIZE2, fir_rec, fir_rec, { 50,50,50,200 });
	DrawRectangle(WINDOW_WIDTH / 5 *3 + UI_SIZE2, Y_POS + UI_SIZE2, fir_rec, fir_rec, { 50,50,50,200 });
	DrawRectangle(WINDOW_WIDTH / 5 *4 + UI_SIZE2, Y_POS + UI_SIZE2, fir_rec, fir_rec, { 50,50,50,200 });

	DrawRectangle(WINDOW_WIDTH / 5 + UI_SIZE2, Y_POS + UI_SIZE2, Base_Attack_cool.cooltime / Base_Attack_cool.maxcooltime * fir_rec, fir_rec, {0,0,0,200});
	DrawRectangle(WINDOW_WIDTH / 5 * 2 + UI_SIZE2 , Y_POS + UI_SIZE2, Bomb_Attack_cool.cooltime / Bomb_Attack_cool.maxcooltime * fir_rec, fir_rec, { 0,0,0,200 });
	DrawRectangle(WINDOW_WIDTH / 5 * 3 + UI_SIZE2 , Y_POS + UI_SIZE2 , Push_Attack_cool.cooltime / Push_Attack_cool.maxcooltime * fir_rec, fir_rec, { 0,0,0,200 });
	DrawRectangle(WINDOW_WIDTH / 5 * 4 + UI_SIZE2 , Y_POS + UI_SIZE2 , Plate_Attack_cool.cooltime / Plate_Attack_cool.maxcooltime * fir_rec, fir_rec, { 0,0,0,200 });

	DrawText(TextFormat("%d", Base_Attack_cool.count), WINDOW_WIDTH / 5 + fir_rec-30, Y_POS + 10, 30, WHITE);
	DrawText(TextFormat("%d", Bomb_Attack_cool.count), WINDOW_WIDTH / 5 * 2 + fir_rec-30, Y_POS + 10, 30, WHITE);
	DrawText(TextFormat("%d", Push_Attack_cool.count), WINDOW_WIDTH / 5 * 3 + fir_rec-30, Y_POS + 10, 30, WHITE);
	DrawText(TextFormat("%d", Plate_Attack_cool.count), WINDOW_WIDTH / 5 * 4 + fir_rec-30, Y_POS + 10, 30, WHITE);
}

void Attack_cooltime::Update(float dt) {
	if (count >= maxcount) {
		count = maxcount;
		cooltime = maxcooltime;
		return;
	}
	cooltime -= dt;
	if (cooltime < 0) {
		cooltime = maxcooltime;
		count += 1;
	}
}

void Attack_cool(float dt) {
	Base_Attack_cool.Update(dt);
	Push_Attack_cool.Update(dt);
	Bomb_Attack_cool.Update(dt);
	Plate_Attack_cool.Update(dt);
}


Player::Player()
	:hp(100000), maxhp(100000), mp(100), atk(10), def(0), exp(0), level(0), p_direc(Direction::RIGHT)
	, pos({ WINDOW_WIDTH / 2,WINDOW_HEIGHT / 2 +200}),
	size{ 300,300 },
	Texture_player(Texture_playerattack_blink){
	//Texture_player = Load_Texture_player;
	//size{551/2,565/2}
	anime_size = size;
	anime_time = 0;

	this->attack = new Attack();
	
	this->base_attack = new Base_Attack();
	this->push_attack = new Push_Attack();
	this->bomb_attack = new Bomb_Attack();
	this->plate_attack = new Plate_Attack();

	this->attack_null = new Attack();
	this->hp = maxhp;
	ChangeDirection = false;
}

void Player::Update(float dt) {
	Input_Direction();
	attack->Attack_Before(*this);
	Input_Select_Weapon();
	 Player_Ui();
	Input_Attack();//에택 다양한 무기로 공격할 예정
	Attack_cool(dt);

	//기초 미완
}

void Player::Draw(float dt) {
	//DrawRectangle(pos.x, pos.y, size_x, size_y, BLACK);
	Anmation_AD(dt);
	Animation_Idle(dt);
	Animation_Blink(dt);
	Animation_Attack(dt);

	//DrawTexturePro();

	int direction = 1;
	if (p_direc == Direction::LEFT)
		direction = -1;
	else
		direction = 1;

	DrawTexturePro(Texture_player,
		{ anime_pos.x,anime_pos.y,
		768.0f * direction,768 },
		{ pos.x,pos.y,(float)anime_size.x,(float)anime_size.y },
		{ (float)anime_size.x / 2 ,(float)anime_size.y }, 0.0f, WHITE);

	if (Get_Draw_Collider()) {
		//std::cout << "Draw_Collider player" << std::endl;
		DrawRectangleLinesEx(
			{
				pos.x - (float)anime_size.x / 2,
				pos.y - (float)anime_size.y ,
				(float)anime_size.x,(float)anime_size.y
			}, 3, RED
		);
		DrawCircle(
			pos.x,
			pos.y,
			10, RED);
	}
}

#pragma region input
void Player::Input_Direction() {
	if (IsKeyPressed(KEY_A)) {
		p_direc = Direction::RIGHT;
		ChangeDirection=true;
	}
	else if (IsKeyPressed(KEY_D)) {
		p_direc = Direction::LEFT;
		ChangeDirection = true;
	}
}

void Player::Input_Select_Weapon() {
	if (IsKeyPressed(KEY_ONE)) {
		Texture_player =Texture_playerattack_motar;
		attack = base_attack;
		Animation_Change_state(attack_mortar);
	}
	if (IsKeyPressed(KEY_ZERO)) {
		Texture_player = Texture_playerattack_blink;
		attack = attack_null;
		Animation_Change_state(idle);
	}
	if (IsKeyPressed(KEY_TWO)) {
		Texture_player = Texture_playerattack_push1;
		attack = bomb_attack;
		Animation_Change_state(attack_bomb);
	}
	if (IsKeyPressed(KEY_THREE)) {
		Texture_player = Texture_playerattack_push1;
		attack = push_attack;
		Animation_Change_state(attack_push);
	}
	if (IsKeyPressed(KEY_FOUR)) {
		Texture_player = Texture_playerattack_push1;
		attack = plate_attack;
		Animation_Change_state(attack_plate);
	}
}

void Player::Input_Attack() {   
	//cool
	if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		return;
	}
	if (anme_state == attack_mortar) {
		if (Base_Attack_cool.count <= 0) {
			return;
		}
		is_attack = true;
		Base_Attack_cool.count -= 1;
	}
	if (anme_state == attack_push) {
		if (Push_Attack_cool.count <= 0) {
			return;
		}
		is_attack = true;
		Push_Attack_cool.count -= 1;
	}
	if (anme_state == attack_bomb) {
		if (Bomb_Attack_cool.count <= 0) {
			return;
		}
		is_attack = true;
		Bomb_Attack_cool.count -= 1;
	}
	if (anme_state == attack_plate) {
		if (Plate_Attack_cool.count <= 0) {
			return;
		}
		is_attack = true;
		Plate_Attack_cool.count -= 1;
	}
	//
	attack->Attack_(*this);
//공격 실행 attack을 실행
}
#pragma endregion
//
Vector2 Player::Return_Pos() {
	return pos;
}
Direction Player::Return_Direc() {
	return p_direc;
}
Player_Animation_State Player::Return_Animation_State() {
	return anme_state;
}
Rectangle Player::Return_Rect() {
	//DrawRectangle(pos.x - (float)size_x / 2, pos.y - (float)size_y,
	//	(float)size_x, (float)size_y,RED);

	return { pos.x - (float)size.x/2, pos.y- (float)size.y ,
		(float)size.x, (float)size.y};
}

void Player::Get_Damage(int damage) {
	hp -= damage;
	if (hp < 0) {
		hp = 0;
		gameover = true;
	}
}
/////////////////////////////////

#pragma region anime
void Player::Anmation_AD(float dt) {
	double time = 0.3f;
	if (!ChangeDirection) {
		return;
		//std::cout << "A" << std::endl;
	}
	if (anime_direc_time < time) {
		anime_direc_time += dt;
	}
	else
	{
		anime_size = size;
		anime_direc_time = 0;
		ChangeDirection = false;
	}

	//std::cout << "anime" << std::endl;
	if (anime_direc_time < 0.1) {
		anime_size.x -= 5 * dt;
		anime_size.y -= 100 * dt;
	}
	else if (anime_direc_time < 0.2) {
		anime_size.x -= 10 * dt;
		anime_size.y -= 150 * dt;
	}
	else if (anime_direc_time < 0.3) {
		anime_size.x += 30 * dt;
		anime_size.y += 200 * dt;
	}
}

void Player::Animation_Idle(float dt) {
	if (anme_state != idle) {
		return;
	}
	if (anime_time>5.0f) {
		Animation_Change_state(blink);
	}
	anime_time += dt;
	anime_pos.x = 0;
	anime_pos.y = 0;
}
void Player::Animation_Blink(float dt) {
	if (anme_state != blink) {
		return;
	}
	Texture_player = Texture_playerattack_blink;
	anime_pos.x = 0;
	anime_pos.y = 0;

	if (anime_time < 0.1f) {
		anime_pos.x = 768;//1
	}
	else if (anime_time < 0.2f) {
		anime_pos.x = 768+768;//2
	}
	else if (anime_time < 0.3f)
	{
		anime_pos.x += 768 + 768 + 768;//3
	}
	else if (anime_time < 0.4f) {
		anime_pos.x += 768 + 768 + 768 + 768;//4
	}
	else if (anime_time < 0.6f) {
		anime_pos.x += 768 + 768 + 768 + 768 + 768;//5
	}
	else if (anime_time < 0.7f) {
		anime_pos.x += 768 + 768 + 768 + 768;//4
	}
	else if (anime_time < 0.8f)
	{
		anime_pos.x += 768 + 768 + 768;//3
	}
	else if (anime_time < 0.9f) {
		anime_pos.x = 768 + 768;//2
	}
	else if (anime_time < 1.0f) {
		anime_pos.x = 768;//1
	}
	else if (anime_time < 1.1f) {
		Animation_Change_state(idle);//1
	}
	anime_time += dt;
}
void Player::Animation_Change_state(Player_Animation_State state) {
	anime_pos.x = 0;
	anime_pos.y = 0;
	anime_time = 0;

	anme_state = state;
}

void Player::Animation_Attack(float dt) {
	if (anme_state == idle) {
		return;
	}
	if (anme_state == blink) {
		return;
	}
	if (anme_state == attack_mortar) {
		return;
	}
	if (is_attack == false) {
		return;
	}
	Texture_player = Texture_playerattack_push2;
	anime_time += dt;
	if (anime_time >= 0.1f) {
		anime_time = 0;
		is_attack = false;
		Texture_player = Texture_playerattack_push1;
	}
}

#pragma endregion

void Player::Player_Ui() {
	//full hp
	DrawRectanglePro(
		{ 70, 70, 500 , 50 },
		{ 0, 0 }, 0, GRAY
	);
	//current hp
	DrawRectanglePro(
		{ 70, 70, (float)hp / maxhp * 500 , 50 },
		{ 0, 0 }, 0, RED
	);
}