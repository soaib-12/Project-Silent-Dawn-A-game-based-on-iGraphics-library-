#ifndef VARIABLES_H
#define VARIABLES_H



int s_height = 750; //screen height
int s_width = 750; //screen width
int player_x = 50; //player's x co 
int player_y = 50; //player's y co
int p_width = 50; //player width
int p_height = 50; // player height
int map_x = -120; //map's x
int map_y = 320; //map's y
int PlayerSpeed = 5;
int c_centerx = 0;
int c_centery = 0;
int m_centerX = (s_width / 2) - (p_width / 2);//setting the rect 
int m_centerY = (s_height / 2) - (p_height / 2);//	"	"
int mapImage;
int p_mouseX;
int p_mouseY;
int frameIndex;
int menu;
int charselection;
double degree;
int gameState = 0;
int options;
int zombieImage;
int selectedCharacter = 0;
int heroRotation[36];
struct Bullet {
	double x, y;       
	double dx, dy;     
	double speed;      
	bool active;   
};

Bullet bullets[100]; // Max 100 bullets
int bulletCount = 0;

#endif