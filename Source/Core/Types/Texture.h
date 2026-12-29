//
// Created by addic on 2026/12/10.
//

#ifndef SHOOTER_RAYLIB_TEXTURE_H
#define SHOOTER_RAYLIB_TEXTURE_H
#include <cstdint>

#include "raylib.h"

inline uint8_t COLOR_Magenta[] = {255, 0, 187};
inline uint8_t COLOR_Black[] = {0, 0, 0};

class TextureWrapped
{
public:
	TextureWrapped(const char *FileName, int Width, int Height)
	{
		Texture = LoadTexture(FileName);
		if (Texture.id == 0)
			OnFailedToLoad();
	}

	TextureWrapped() {};
	int width() { return Texture.width;}
	int height() { return Texture.width;}
	Texture2D texture() { return Texture;}

private:
	Texture2D Texture;
	void OnFailedToLoad();
};

#endif //SHOOTER_RAYLIB_TEXTURE_H
