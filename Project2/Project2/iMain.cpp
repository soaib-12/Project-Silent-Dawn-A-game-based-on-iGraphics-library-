#include "iGraphics.h"
#include <math.h>


#include "Variables.h";
#include "Character.h";

typedef struct {
	int x, y;      // wall position (in map coordinates)
	int w, h;      // wall width & height
} Wall;

Wall walls[100];
int wallCount = 0;
void addWall(int x, int y, int w, int h) {
	if (wallCount < 100){
		Wall p = { x, y, w, h };
		walls[wallCount] = p;
		wallCount++;
	}
}
void level1walls(){
	addWall(40, 300, 120, 100);
	addWall(210, 160, 50, 85);
	addWall(340, 109, 100, 136);
	addWall(104, 33, 164, 52);
	addWall(265, 361, 80 + 50, 30);
	addWall(55, 160, 49, 70);//left lower side room
	addWall(30, 590, 380, 40);
	addWall(255, 630, 155, 50);
	addWall(30, 806, 40, 164);
	addWall(150, 806, 40, 164);
	addWall(255, 806 + 30, 150, 125 - 20);
	addWall(90, 627, 70 - 10, 67 - 10);
}
int isColliding(int px, int py, int pw, int ph, Wall w){
	if (px<w.x + w.w && px + pw>w.x && py<w.y + w.h && py + ph>w.y){
		return 1;//collides
	}
	return 0;
}
int canMove(int testX, int testY) {
	for (int i = 0; i < wallCount; i++) {
		if (isColliding(testX, testY, p_width, p_height, walls[i])) {
			return 0; // collision
		}
	}
	return 1; // free to move
}
typedef struct{
	int x, y;
	int speed;
	int state;
}Zombie;
Zombie zombies[10];
int zombiecount = 0;
void spawn(int x, int y, int speed, int state){
	zombies[zombiecount] = { x, y, speed, state };
	zombiecount++;
}
void zombieSpawn(){
	spawn(30, 630, 5, 0);
	spawn(30, 280, 5, 0);
}
int canMoveZombie(int testX, int testY){
	for (int i = 0; i < wallCount; i++){
		if (isColliding(testX, testY, 50, 50, walls[i])) { // assuming zombie size is 50x50
			return 0;
		}
	}
	return 1;

}
void updateZombies() {

	int playerMapX = -map_x + m_centerX;
	int playerMapY = -map_y + m_centerY;

	for (int i = 0; i < zombiecount; i++) {
		Zombie* z = &zombies[i];

		// Distance to player
		int dx = playerMapX - z->x;
		int dy = playerMapY - z->y;
		float distance = sqrtf(dx * dx + dy * dy);
		//printf("Zombie %d  Player Distance: %.2f\n", i, distance);

		if (distance < 800) {
			z->state = 1;
			// chase start
		}
		else {
			z->state = 0; // stand
		}

		if (z->state == 1) {
			

			if (z->state == 1) {
				if (dx > 0 && canMoveZombie(z->x + z->speed, z->y)) z->x += z->speed;
				if (dx < 0 && canMoveZombie(z->x - z->speed, z->y)) z->x -= z->speed;
				if (dy > 0 && canMoveZombie(z->x, z->y + z->speed)) z->y += z->speed;
				if (dy < 0 && canMoveZombie(z->x, z->y - z->speed)) z->y -= z->speed;
			}

		}
		//printf("Zombie %d at (%d, %d), state: %d\n", i, z->x, z->y, z->state);

	}

}
void loadZombie(){
	zombieImage = iLoadImage("assets/zombie.png");
}


double calculateAngle(int x1, int y1, int x2, int y2){
	double dx = x2 - x1;
	double dy = y2 - y1;
	double angle = atan2(dy, dx)*(180 / 3.1416);

	return angle;

}
void rotation(){
	degree = calculateAngle(p_mouseX, p_mouseY, m_centerX, m_centerY);
	if (degree < 0)
	{
		degree += 360;
	}
	frameIndex = (int)degree / 10;
	if (frameIndex >= 36) frameIndex = 35;
	if (frameIndex <= 0) frameIndex = 0;
	iShowImage(m_centerX, m_centerY, 70, 70, heroRotation[frameIndex]);
	//printf("Angle:%.2f,frame:%d\n", degree, frameIndex);//degree frame


}

void iMouseMove(int mx, int my) // Triggered when the mouse is moved with a button pressed/while clicked
{

}

void iPassiveMouseMove(int mx, int my) // Triggered when mouse moves without any button pressed
{
	p_mouseX = mx;
	p_mouseY = my;
	//printf("mx= %d, my=%d \n", mx, my);
}

void iMouse(int button, int state, int mx, int my) //Triggered when the mouse is clicked (either button down or up).
{

	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		if (gameState == 0 && mx >= 300 && mx <= 450 && my >= 205 && my <= 250){
			gameState = 1;
		}
		if (gameState == 0 && mx >= 300 && mx <= 450 && my >= 145 && my <= 180){
			gameState = 3;
		}
		if (gameState == 0 && mx >= 300 && mx <= 450 && my >= 85 && my <= 120){
			exit(0);
		}
		if (gameState == 1 && my >= 20 && my <= 590)
		{
			if (mx >= 20 && mx <= 240) {
				selectedCharacter = 1; // SOAP
				heroLoad(); // <- reload correct images
				gameState = 2;
			}
			/*else if (mx >= 275 && mx <= 500) {
				selectedCharacter = 2; // GHOST
				heroLoad();
				gameState = 2;
			}
			else if (mx >= 520 && mx <= 750) {
				selectedCharacter = 3; // PRICE
				heroLoad();
				gameState = 2;
			}*/
		}


	}
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN && gameState == 2) {
		if (bulletCount < 100) {
			double angle = calculateAngle(m_centerX, m_centerY, mx, my);
			double rad = angle * (3.1416 / 180);
			bullets[bulletCount].x = m_centerX + 35; // center 
			bullets[bulletCount].y = m_centerY + 35;
			bullets[bulletCount].dx = cos(rad);
			bullets[bulletCount].dy = sin(rad);
			bullets[bulletCount].speed = 10;
			bullets[bulletCount].active = true;
			bulletCount++;
		}
	}



	if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN)
	{
		printf("iMouse called %d %d\n",mx, my);
	}
}

// Special Keys:
// GLUT_KEY_F1, GLUT_KEY_F2, GLUT_KEY_F3, GLUT_KEY_F4, GLUT_KEY_F5, GLUT_KEY_F6, GLUT_KEY_F7, GLUT_KEY_F8, GLUT_KEY_F9, GLUT_KEY_F10, GLUT_KEY_F11, GLUT_KEY_F12, 
// GLUT_KEY_LEFT, GLUT_KEY_UP, GLUT_KEY_RIGHT, GLUT_KEY_DOWN, GLUT_KEY_PAGE UP, GLUT_KEY_PAGE DOWN, GLUT_KEY_HOME, GLUT_KEY_END, GLUT_KEY_INSERT

void fixedUpdate()
{
	int playerMapX = -map_x + m_centerX;
	int playerMapY = -map_y + m_centerY;

	if ((isKeyPressed('a') || isSpecialKeyPressed(GLUT_KEY_LEFT)) && map_x < 350)
	{
		if (canMove(playerMapX - PlayerSpeed, playerMapY))
			map_x += PlayerSpeed;

	}
	if ((isKeyPressed('s') || isSpecialKeyPressed(GLUT_KEY_DOWN)) && map_y < 350) {
		if (canMove(playerMapX, playerMapY - PlayerSpeed)) {
			map_y += PlayerSpeed;
		}
	}


	if ((isKeyPressed('w') || isSpecialKeyPressed(GLUT_KEY_UP)) && map_y>-600) {
		if (canMove(playerMapX, playerMapY + PlayerSpeed)) {
			map_y -= PlayerSpeed;
		}
	}

	if ((isKeyPressed('d') || isSpecialKeyPressed(GLUT_KEY_RIGHT)) && map_x>-600) {
		if (canMove(playerMapX + PlayerSpeed, playerMapY)) {
			map_x -= PlayerSpeed;
		}
	}


	characterInCenter(player_x, player_y);
	updateZombies();
	if (isKeyPressed(' ')) {
		// Playing the audio once
		mciSendString("play ggsong from 0", NULL, 0, NULL);
	}
	for (int i = 0; i < bulletCount; i++) {
		if (bullets[i].active) {
			bullets[i].x += bullets[i].dx * bullets[i].speed;
			bullets[i].y += bullets[i].dy * bullets[i].speed;

			// Deactivate if out of screen
			if (bullets[i].x < 0 || bullets[i].x > s_width || bullets[i].y < 0 || bullets[i].y > s_height) {
				bullets[i].active = false;
			}
		}
	}

}
void iDraw()
{
	iClear();
	if (gameState == 0)
	{
		iShowImage(0, 0, s_width, s_height, menu);
	}
	else if (gameState == 1)
	{
		iShowImage(0, 0, s_width, s_height, charselection);
	}
	else if (gameState == 2)
	{

		iShowImage(map_x, map_y, 1000, 1000, mapImage);
		characterInCenter(player_x, player_y);
		rotation();
		for (int i = 0; i < zombiecount; i++){
			iShowImage(zombies[i].x + map_x, zombies[i].y + map_y, 50, 50, zombieImage);
		}
		for (int i = 0; i < bulletCount; i++) {
			if (bullets[i].active) {
				iSetColor(0, 0, 0); // black bullets
				iFilledCircle(bullets[i].x, bullets[i].y, 5); 
			}
		}

	}
	else if (gameState == 3){
		iShowImage(0, 0, s_width, s_height, options);
	}






}
int main()
{
	// Opening/Loading the audio files
	//mciSendString("open \"Audios//background.mp3\" alias bgsong", NULL, 0, NULL); //background sound
	mciSendString("open \"Audios//gameover.mp3\" alias ggsong", NULL, 0, NULL); //gameover sound

	// Playing the background audio on repeat
	mciSendString("play bgsong repeat", NULL, 0, NULL);

	// If the use of an audio is finished, close it to free memory
	// mciSendString("close bgsong", NULL, 0, NULL);
	// mciSendString("close ggsong", NULL, 0, NULL);

	iInitialize(s_width, s_height, "Project Silent Dawn");

	menu = iLoadImage("assets/mainmenu.jpg");
	charselection = iLoadImage("assets/charselection.jpg");
	mapImage = iLoadImage("assets/mapImage.jpg");
	options = iLoadImage("assets/options.jpg");
	heroLoad();
	level1walls();
	loadZombie();
	zombieSpawn();
	iStart();
	return 0;
}