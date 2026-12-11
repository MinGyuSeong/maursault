// maursault.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include "Player.h"
#include "Attack.h"
#include "Monster.h"
#include "Bullet.h"
#include "Base_information.h"
//#include "MonsterSpawn.h"
//#include <windows.h>


int main()
{
    //SetConsoleDisplayMode(GetStdHandle(STD_OUTPUT_HANDLE), CONSOLE_FULLSCREEN_MODE, 0);
    //SetConfigFlags(FLAG_WINDOW_TOPMOST | FLAG_WINDOW_UNDECORATED);
    // 
    //https://www.raylib.com/examples/core/loader.html?name=core_window_flags
    //윈도우 사이즈
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "My Game");
    //Load_image();
    //ToggleFullscreen();
	
    Texture2D titleTexture = LoadTexture("./maursault.png");
    Texture2D buttonTexture = LoadTexture("./button.png");
    Texture2D creditTexture = LoadTexture("./DigiPen_BLACK_1024px.png");
    Texture2D EndTexture = LoadTexture("edn.png");
    Texture2D EndTextureb = LoadTexture("ednb.png");
    Texture2D BackTexture = LoadTexture("back.png");
    bool showCredit = false;
    float creditTimer = 0.0f;

    bool end = false;

    bool isTitle = true;
    float titleTimer = 0.0f;
    bool showText = true;

    LoadPlayer_Image();
	LoadMonster_Image();
    LoadBullet_Image();
    
	Player player;

    SetTargetFPS(SET_FrameRate);    

    double timer = 0;
    float nextTime =10;
    ////
	bool is_stop = false;
	int score = 0;
	int max_score = 0;
	int endy = 0;
    while (!WindowShouldClose())
    {
		score = Get_Score();
		max_score = Get_Max_Score();

        float dt = GetFrameTime() ;
        if (IsKeyPressed(KEY_F)) {
            ToggleFullscreen();
        }

        if (player.gameover) {
            BeginDrawing();
			DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, WHITE);
			DrawText("Game Over",
                WINDOW_WIDTH / 2 -100, WINDOW_HEIGHT / 2-100, 100, BLACK);
            DrawText(TextFormat("Score: %d", score),
                WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2 + 200, 100, BLACK);
            DrawText(TextFormat("Max Score: %d", max_score),
                WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2 + 300, 100, BLACK);

            EndDrawing();
            if (IsKeyPressed(KEY_R)) {
                Reset_Bullets();
                Reset_Monster();
                ResetAttack();
				Player player2;
                player = player2;
                nextTime = 8;
                timer = 0;
				
            }
            continue;
        }
        if (showCredit)
        {
            creditTimer += dt;
            if (creditTimer >= 3.0f)
            {
                showCredit = false;
            }

            BeginDrawing();
            ClearBackground(WHITE);
            DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, { 0,0,0,(unsigned char)(80 * creditTimer) });
            int creditX = (WINDOW_WIDTH - creditTexture.width) / 2;
            int creditY = (WINDOW_HEIGHT - creditTexture.height) / 2;
            DrawTexture(creditTexture, creditX, creditY, WHITE);

            EndDrawing();
            continue;
        }
        if (end) {
            if(IsKeyPressed(KEY_E)) {
                end = false;
                endy = 0;
                continue;
            }
            BeginDrawing();
            DrawTexture(EndTexture, 0, endy, WHITE);
            EndDrawing();

            endy-= dt*300;
			if ( endy < EndTexture.height *-1) {
                end = false;
				endy = 0;

			}
            continue;
        }

        if (isTitle)
        {

            int posX = (WINDOW_WIDTH - titleTexture.width) / 2 ;
            int posY = (WINDOW_HEIGHT - titleTexture.height) / 2 - 300;

            int keyX = (WINDOW_WIDTH - buttonTexture.width) / 2;
            int keyY = posY + titleTexture.height - 165;

            int keyX2 = (WINDOW_WIDTH - buttonTexture.width) / 2;
            int keyY2 = keyY + 265;

            Rectangle startBtn = { (float)keyX + 170, (float)keyY + 150, (float)buttonTexture.width - 430, (float)buttonTexture.height - 340 };
            Rectangle startBtn2 = { (float)keyX2 + 200, (float)keyY2 + 150, (float)EndTextureb.width - 500, (float)EndTextureb.height - 340 };
            


            Vector2 mousePos = GetMousePosition();
            bool isClicked = CheckCollisionPointRec(mousePos, startBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
            bool isClicked2 = CheckCollisionPointRec(mousePos, startBtn2) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
            if (isClicked2)
            {
                end = true;
				continue;
            }
            if (isClicked)
            {
                isTitle = false;
            }

            BeginDrawing();
            ClearBackground({50,50,50,100});

            DrawTexture(titleTexture, posX, posY, WHITE);
            DrawTexture(buttonTexture, keyX, keyY, WHITE);
            DrawTexture(EndTextureb, keyX2, keyY2, WHITE);  
            //DrawRectangleRec(startBtn, YELLOW);
            //DrawRectangleRec(startBtn2, RED);
            /*if (showText)
            {
                DrawTexture(buttonTexture, keyX, keyY, WHITE);
            }*/

            EndDrawing();
            continue;
        }

        timer += GetFrameTime();
		if (timer >= nextTime) {
            //monsters.push_back(new Monster_Robot({ 0, WINDOW_HEIGHT / 2 + 200 },
            //    Direction::RIGHT));
            //monsters.push_back(new Monster_Robot({ 1980, WINDOW_HEIGHT / 2 + 200 },
            //    Direction::LEFT));
            nextTime = spawn_monster();
            timer = 0;
		}//생성
        if (is_alldie() && nextTime>3.0f) {
			nextTime = 2.0f;
        }
        if (IsKeyPressed(KEY_F2)) {
            ResetAttack();
        }
        spawn_monster2();
        if (IsKeyPressed(KEY_F3)) {
			is_stop = !is_stop;
            std::cout << "is_stop" << is_stop << std::endl;
        }
        if (is_stop) {
            timer = 0;
        }
        spawn_wantMonster();
        if (IsKeyPressed(KEY_F4)) {
            Reset_Monster();
        }
        if (IsKeyPressed(KEY_F1)) {
            std::cout << "Draw_Collider" << Get_Draw_Collider() << std::endl;
            change_collider();
        }
        
        
        
        BeginDrawing();
        ClearBackground(RED);

        DrawTexturePro(BackTexture,
            { 0, 0, (float)BackTexture.width, (float)BackTexture.height },
            { 0, 0, (float)WINDOW_WIDTH , (float)WINDOW_HEIGHT },
            { 0, 0 }, 0.0f, WHITE);

        draw_monsters2(dt);
        DrawRectangle(0, WINDOW_HEIGHT / 3 * 2+10, WINDOW_WIDTH, WINDOW_HEIGHT / 5 * 4, BLACK);

        player.Draw(dt);
        player.Update(dt);//플레이어

        //for (auto monster : monsters) {
        //    monster->Draw();
        //    monster->Update(player);
        //}//몬스터
        draw_monsters(dt);
        update_monsters(dt,player);

        for (auto monster : return_monsters()) {
            collision_bullets(*monster);
            ///ret
        }

        draw_bullets(dt);
        update_bullets(dt);//총알
        
        AttackUI(player);

        EndDrawing();


    }
    CloseWindow();
    return 0;
}

// 프로그램 실행: Ctrl+F5 또는 디버그 > 디버깅하지 않고 시작 메뉴
// 프로그램 디버그: F5 키 또는 디버그 > 디버깅 시작 메뉴

// 시작을 위한 팁: 
//   1. [솔루션 탐색기] 창을 사용하여 파일을 추가/관리합니다.
//   2. [팀 탐색기] 창을 사용하여 소스 제어에 연결합니다.
//   3. [출력] 창을 사용하여 빌드 출력 및 기타 메시지를 확인합니다.
//   4. [오류 목록] 창을 사용하여 오류를 봅니다.
//   5. [프로젝트] > [새 항목 추가]로 이동하여 새 코드 파일을 만들거나, [프로젝트] > [기존 항목 추가]로 이동하여 기존 코드 파일을 프로젝트에 추가합니다.
//   6. 나중에 이 프로젝트를 다시 열려면 [파일] > [열기] > [프로젝트]로 이동하고 .sln 파일을 선택합니다.
