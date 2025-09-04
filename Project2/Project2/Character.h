#ifndef CHARACTER_H
#define CHARACTER_H
void heroLoad() {
	char heroImages[100];

	for (int i = 0; i < 36; i++) {
		if (selectedCharacter == 1) { // SOAP
			sprintf_s(heroImages, "assets/Hero%d.png", i);
		}
		else if (selectedCharacter == 2) { // GHOST
			sprintf_s(heroImages, "assets/ghost/Hero%d.png", i);
		}
		else if (selectedCharacter == 3) { // PRICE
			sprintf_s(heroImages, "assets/price/Hero%d.png", i);
		}
		else { // fallback
			sprintf_s(heroImages, "assets/Hero%d.png", i);
		}

		heroRotation[i] = iLoadImage(heroImages);
	}
}
void characterInCenter(int player_x, int player_y)
{
	c_centerx = player_x + (p_width / 2);
	c_centery = player_y + (p_height / 2);
}
#endif