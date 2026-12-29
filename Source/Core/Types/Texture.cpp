//
// Created by addic on 2026/12/10.
//

#include "Texture.h"

void TextureWrapped::OnFailedToLoad()
{
	Image FailedToLoadImage
	{
		.width = 256,
		.height = 256,
		.mipmaps = 1,
		.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8,
	};

	int HalfSizeWidth = FailedToLoadImage.width / 2;
	int HalfSizeHeight = FailedToLoadImage.height / 2;

	// Allocate size for RGB8
	const size_t size = (FailedToLoadImage.width * FailedToLoadImage.height) * 3;
	uint8_t *TextureData = new uint8_t[size];

	// Create a dynamic version of our material using Magenta and black
	for (int y = 0; y < FailedToLoadImage.height; y++)
	{
		for (int x = 0; x < FailedToLoadImage.width; x++)
		{
			for (int i = 0; i < 3; i++)
			{
				int Pos = (y * FailedToLoadImage.width + x) * 3 + i;
				if ((x < HalfSizeWidth) == (y < HalfSizeHeight))
				{
					TextureData[Pos] = COLOR_Magenta[i];
				} else if ((x >= HalfSizeWidth) != (y >= HalfSizeHeight))
				{
					TextureData[Pos] = COLOR_Black[i];
				}
			}
		}
	}

	FailedToLoadImage.data = (void *) TextureData;
	Texture = LoadTextureFromImage(FailedToLoadImage);
	delete[] TextureData;
}