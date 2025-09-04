#ifndef ZOMBIE_H
#define ZOMBIE_H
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
	spawn(30, 630, 10, 0);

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
		printf("Zombie %d  Player Distance: %.2f\n", i, distance);

		if (distance < 800) {
			z->state = 1;
			// Start chasing
		}
		else {
			z->state = 0; // Idle
		}

		if (z->state == 1) {
			// Simple chase logic
			if (z->state == 1) {
				if (dx > 0 && canMoveZombie(z->x + z->speed, z->y)) z->x += z->speed;
				if (dx < 0 && canMoveZombie(z->x - z->speed, z->y)) z->x -= z->speed;
				if (dy > 0 && canMoveZombie(z->x, z->y + z->speed)) z->y += z->speed;
				if (dy < 0 && canMoveZombie(z->x, z->y - z->speed)) z->y -= z->speed;
			}

		}
		printf("Zombie %d at (%d, %d), state: %d\n", i, z->x, z->y, z->state);

	}

}
void loadZombie(){
	zombieImage = iLoadImage("assets/zombie.png");
}
#endif