#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

typedef struct matrix_rgb
{
	double R;
	double G;
	double B;
	int W;
} matrix_rgb;

matrix_rgb **LOAD(char *filename, char file_type[], char max_val[], int *width, int *height, int *loaded)
{
	matrix_rgb **image;
	*loaded = 0;
	FILE *file = fopen(filename, "rb");

	if (!file)
	{
		printf("Failed to load %s\n", filename);
		return NULL;
	}

	printf("Loaded %s\n", filename);

	fgets(file_type, 3, file);
	fseek(file, 1, SEEK_CUR);

	fscanf(file, "%d %d", width, height);
	fseek(file, 1, SEEK_CUR);

	fgets(max_val, 4, file);
	fseek(file, 1, SEEK_CUR);

	*loaded = 1;
	image = (matrix_rgb **)malloc(*height * sizeof(matrix_rgb *));
	for (int i = 0; i < *height; i++)
	{
		if (strcmp(file_type, "P2") == 0 || strcmp(file_type, "P5") == 0)
		{
			image[i] = (matrix_rgb *)malloc(*width * sizeof(matrix_rgb));
		}
		else
		{
			image[i] = (matrix_rgb *)malloc(3 * (*width) * sizeof(matrix_rgb));
		}
	}

	if (!image)
	{
		fprintf(stderr, "Memory allocation error\n");
		fclose(file);
		return NULL;
	}

	unsigned char pixel;
	if (strcmp(file_type, "P2") == 0)
	{
		for (int i = 0; i < *height; i++)
		{
			for (int j = 0; j < *width; j++)
			{
				fscanf(file, "%d", &image[i][j].W);
			}
		}
	}
	else if (strcmp(file_type, "P3") == 0)
	{
		for (int i = 0; i < *height; i++)
		{
			for (int j = 0; j < *width * 3; j++)
			{
				fscanf(file, "%d", &image[i][j].W);
			}
		}
	}
	else if (strcmp(file_type, "P5") == 0)
	{
		for (int i = 0; i < *height; i++)
			for (int j = 0; j < *width; j++)
			{
				fread(&pixel, sizeof(unsigned char), 1, file);
				image[i][j].W = (int)pixel;
			}
	}
	else if (strcmp(file_type, "P6") == 0)
	{
		for (int i = 0; i < *height; i++)
			for (int j = 0; j < *width * 3; j++)
			{
				fread(&pixel, sizeof(unsigned char), 1, file);
				image[i][j].W = (int)pixel;
			}
	}

	fclose(file);
	return image;
}

void SWITCH(int *a, int *b)
{
	int temp = 0;
	temp = *a;
	*a = *b;
	*b = temp;
}

void FREE(matrix_rgb **image, int height, int loaded)
{
	if (loaded)
	{
		for (int i = 0; i < height; i++)
		{
			free(image[i]);
		}
		free(image);
	}
	else
	{
		printf("No image loaded\n");
	}
}

int ROUND(double temp)
{
	if (temp < 0)
		return (int)(temp - 0.5);
	else
		return (int)(temp + 0.5);
}

// Functia selectare coordonate
int SELECT(int *x1, int *y1, int *x2, int *y2, int width, int height, int loaded)
{

	if (!loaded)
	{
		printf("No image loaded\n");
		return 0;
	}

	if (*x1 > *x2)
	{
		SWITCH(x1, x2);
	}
	if (*y1 > *y2)
	{
		SWITCH(y1, y2);
	}

	if (*x1 == *x2 || *y1 == *y2)
	{
		printf("Invalid set of coordinates\n");
		return 0;
	}
	if (*x2 > width || *y2 > height || *x1 < 0 || *y1 < 0)
	{
		printf("Invalid set of coordinates\n");
		return 0;
	}
	if (*x2 <= 0 || *y2 <= 0 || *x1 >= width || *y1 >= height)
	{
		printf("Invalid set of coordinates\n");
		return 0;
	}

	printf("Selected %d %d %d %d\n", *x1, *y1, *x2, *y2);
	return 1;
}

matrix_rgb **CROP(matrix_rgb **image, int *x1, int *y1, int *x2, int *y2, char *file_type, int *width, int *height, int loaded)
{
	if (loaded == 0)
	{
		printf("No image loaded\n");
		return NULL;
	}
	printf("Image cropped\n");

	int new_height = *y2 - *y1;
	int new_width = *x2 - *x1;
	matrix_rgb **cropped_image;

	if (strcmp(file_type, "P2") == 0 || strcmp(file_type, "P5") == 0)
	{
		cropped_image = (matrix_rgb **)malloc(new_height * sizeof(matrix_rgb *));
		for (int i = 0; i < new_height; i++)
			cropped_image[i] = (matrix_rgb *)malloc(new_width * sizeof(matrix_rgb));

		for (int i = 0; i < new_height; i++)
			for (int j = 0; j < new_width; j++)
				cropped_image[i][j].W = image[*y1 + i][*x1 + j].W;

		*width = new_width;
	}
	else
	{
		cropped_image = (matrix_rgb **)malloc(new_height * sizeof(matrix_rgb *));
		for (int i = 0; i < new_height; i++)
			cropped_image[i] = (matrix_rgb *)malloc(3 * new_width * sizeof(matrix_rgb));

		for (int i = 0; i < new_height; i++)
			for (int j = 0; j < 3 * new_width; j++)
				cropped_image[i][j].W = image[*y1 + i][3 * (*x1) + j].W;

		*width = new_width;
	}

	FREE(image, *height, loaded);

	*height = new_height;
	*x1 = 0;
	*x2 = *width;
	*y1 = 0;
	*y2 = *height;

	return cropped_image;
}

void SAVE(matrix_rgb **image, char *file_name, char file_type[], char max_val[], int *width, int *height, int loaded)
{
	if (loaded == 0)
	{
		printf("%s\n", "No image loaded");
		return;
	}

	FILE *out;
	printf("%s ", "Saved");
	puts(file_name);

	if (strcmp(file_type, "P2") == 0 || strcmp(file_type, "P3") == 0)
	{
		out = fopen(file_name, "w");
		fprintf(out, "%s\n", file_type);
		fprintf(out, "%d %d\n", *width, *height);
		fprintf(out, "%s\n", max_val);

		if (strcmp(file_type, "P2") == 0)
		{
			for (int i = 0; i < *height; i++)
			{
				for (int j = 0; j < *width; j++)
				{
					fprintf(out, "%d ", image[i][j].W);
				}
				fprintf(out, "\n");
			}
		}
		else if (strcmp(file_type, "P3") == 0)
		{
			for (int i = 0; i < *height; i++)
			{
				for (int j = 0; j < 3 * (*width); j++)
				{
					fprintf(out, "%d ", image[i][j].W);
				}
				fprintf(out, "\n");
			}
		}
	}
	else if (strcmp(file_type, "P5") == 0 || strcmp(file_type, "P6") == 0)
	{
		out = fopen(file_name, "wb");
		fprintf(out, "%s\n", file_type);
		fprintf(out, "%d %d\n", *width, *height);
		fprintf(out, "%s\n", max_val);

		if (strcmp(file_type, "P5") == 0)
		{
			for (int i = 0; i < *height; i++)
			{
				for (int j = 0; j < (*width); j++)
				{
					unsigned char pixel = (unsigned char)image[i][j].W;
					fwrite(&pixel, sizeof(unsigned char), 1, out);
				}
			}
		}
		else if (strcmp(file_type, "P6") == 0)
		{
			for (int i = 0; i < *height; i++)
			{
				for (int j = 0; j < 3 * (*width); j++)
				{
					unsigned char pixel = (unsigned char)image[i][j].W;
					fwrite(&pixel, sizeof(unsigned char), 1, out);
				}
			}
		}
	}

	fclose(out);
}

void EDGE(char file_type[], int width, int height, int x1, int y1, int x2, int y2, int *loaded, matrix_rgb **image)
{
	if (loaded == 0)
	{
		printf("No image loaded\n");
		return;
	}
	if (strcmp(file_type, "P2") == 0 || strcmp(file_type, "P5") == 0)
	{
		printf("Easy, Charlie Chaplin\n");
		return;
	}

	matrix_rgb **aux = malloc(height * sizeof(matrix_rgb));
	for (int i = 0; i < width; i++)
		aux[i] = malloc(3 * width * sizeof(matrix_rgb));
	for (int i = 0; i < height; i++)
		for (int j = 0; j < 3 * width; j += 3)
		{
			aux[i][j].R = image[i][j].W;
			aux[i][j].G = image[i][j + 1].W;
			aux[i][j].B = image[i][j + 2].W;
		}

	for (int i = y1; i < y2; i++)
	{
		for (int j = 3 * x1; j < 3 * x2; j += 3)
		{
			if (i <= 0 || j < 3 || j >= 3 * width - 3 || i >= height - 1)
			{
				continue;
			}

			int newR =
				image[i - 1][j - 3].W * -1 +
				image[i - 1][j].W * -1 +
				image[i - 1][j + 3].W * -1 +
				image[i][j - 3].W * -1 +
				image[i][j].W * 8 +
				image[i][j + 3].W * -1 +
				image[i + 1][j - 3].W * -1 +
				image[i + 1][j].W * -1 +
				image[i + 1][j + 3].W * -1;

			int newG =
				image[i - 1][j - 2].W * -1 +
				image[i - 1][j + 1].W * -1 +
				image[i - 1][j + 4].W * -1 +
				image[i][j - 2].W * -1 +
				image[i][j + 1].W * 8 +
				image[i][j + 4].W * -1 +
				image[i + 1][j - 2].W * -1 +
				image[i + 1][j + 1].W * -1 +
				image[i + 1][j + 4].W * -1;

			int newB =
				image[i - 1][j - 1].W * -1 +
				image[i - 1][j + 2].W * -1 +
				image[i - 1][j + 5].W * -1 +
				image[i][j - 1].W * -1 +
				image[i][j + 2].W * 8 +
				image[i][j + 5].W * -1 +
				image[i + 1][j - 1].W * -1 +
				image[i + 1][j + 2].W * -1 +
				image[i + 1][j + 5].W * -1;

			if (newR > 255)
			{
				newR = 255;
			}
			else if (newR < 0)
			{
				newR = 0;
			}
			else if (newR == 0)
			{
				newR = 0;
			}

			if (newG > 255)
			{
				newG = 255;
			}
			else if (newG < 0)
			{
				newG = 0;
			}
			else if (newG == 0)
			{
				newG = 0;
			}

			if (newB > 255)
			{
				newB = 255;
			}
			else if (newB < 0)
			{
				newB = 0;
			}
			else if (newB == 0)
			{
				newB = 0;
			}

			aux[i][j].R = newR;
			aux[i][j].G = newG;
			aux[i][j].B = newB;
		}
	}

	for (int i = y1; i < y2; i++)
		for (int j = 3 * x1; j < 3 * x2; j += 3)
		{
			image[i][j].W = aux[i][j].R;
			image[i][j + 1].W = aux[i][j].G;
			image[i][j + 2].W = aux[i][j].B;
		}

	for (int i = 0; i < width; i++)
		free(aux[i]);
	free(aux);
	printf("APPLY EDGE done\n");
}

void SHARPEN(char file_type[], int width, int height, int x1, int y1, int x2, int y2, int *loaded, matrix_rgb **image)
{
	if (loaded == 0)
	{
		printf("No image loaded\n");
		return;
	}
	if (strcmp(file_type, "P2") == 0 || strcmp(file_type, "P5") == 0)
	{
		printf("Easy, Charlie Chaplin\n");
		return;
	}

	matrix_rgb **aux = malloc(height * sizeof(matrix_rgb));
	for (int i = 0; i < width; i++)
		aux[i] = malloc(3 * width * sizeof(matrix_rgb));
	for (int i = 0; i < height; i++)
		for (int j = 0; j < 3 * width; j += 3)
		{
			aux[i][j].R = image[i][j].W;
			aux[i][j].G = image[i][j + 1].W;
			aux[i][j].B = image[i][j + 2].W;
		}

	for (int i = y1; i < y2; i++)
	{
		for (int j = 3 * x1; j < 3 * x2; j += 3)
		{
			if (i <= 0 || j < 3 || j >= 3 * width - 3 || i >= height - 1)
			{
				continue;
			}

			int newR =
				image[i - 1][j - 3].W * 0 +
				image[i - 1][j].W * -1 +
				image[i - 1][j + 3].W * 0 +
				image[i][j - 3].W * -1 +
				image[i][j].W * 5 +
				image[i][j + 3].W * -1 +
				image[i + 1][j - 3].W * 0 +
				image[i + 1][j].W * -1 +
				image[i + 1][j + 3].W * 0;

			int newG =
				image[i - 1][j - 2].W * 0 +
				image[i - 1][j + 1].W * -1 +
				image[i - 1][j + 4].W * 0 +
				image[i][j - 2].W * -1 +
				image[i][j + 1].W * 5 +
				image[i][j + 4].W * -1 +
				image[i + 1][j - 2].W * 0 +
				image[i + 1][j + 1].W * -1 +
				image[i + 1][j + 4].W * 0;

			int newB =
				image[i - 1][j - 1].W * 0 +
				image[i - 1][j + 2].W * -1 +
				image[i - 1][j + 5].W * 0 +
				image[i][j - 1].W * -1 +
				image[i][j + 2].W * 5 +
				image[i][j + 5].W * -1 +
				image[i + 1][j - 1].W * 0 +
				image[i + 1][j + 2].W * -1 +
				image[i + 1][j + 5].W * 0;

			if (newR > 255)
			{
				newR = 255;
			}
			else if (newR < 0)
			{
				newR = 0;
			}
			else if (newR == 0)
			{
				newR = 0;
			}

			if (newG > 255)
			{
				newG = 255;
			}
			else if (newG < 0)
			{
				newG = 0;
			}
			else if (newG == 0)
			{
				newG = 0;
			}

			if (newB > 255)
			{
				newB = 255;
			}
			else if (newB < 0)
			{
				newB = 0;
			}
			else if (newB == 0)
			{
				newB = 0;
			}

			aux[i][j].R = newR;
			aux[i][j].G = newG;
			aux[i][j].B = newB;
		}
	}

	for (int i = y1; i < y2; i++)
		for (int j = 3 * x1; j < 3 * x2; j += 3)
		{
			image[i][j].W = aux[i][j].R;
			image[i][j + 1].W = aux[i][j].G;
			image[i][j + 2].W = aux[i][j].B;
		}

	for (int i = 0; i < width; i++)
		free(aux[i]);
	free(aux);
	printf("APPLY SHARPEN done\n");
}

void GAUSSIAN_BLUR(char file_type[], int width, int height, int x1, int y1, int x2, int y2, int *loaded, matrix_rgb **image)
{
	if (loaded == 0)
	{
		printf("No image loaded\n");
		return;
	}
	if (strcmp(file_type, "P2") == 0 || strcmp(file_type, "P5") == 0)
	{
		printf("Easy, Charlie Chaplin\n");
		return;
	}

	matrix_rgb **aux = malloc(height * sizeof(matrix_rgb));
	for (int i = 0; i < width; i++)
		aux[i] = malloc(3 * width * sizeof(matrix_rgb));
	for (int i = 0; i < height; i++)
		for (int j = 0; j < 3 * width; j += 3)
		{
			aux[i][j].R = image[i][j].W;
			aux[i][j].G = image[i][j + 1].W;
			aux[i][j].B = image[i][j + 2].W;
		}

	for (int i = y1; i < y2; i++)
	{
		for (int j = 3 * x1; j < 3 * x2; j += 3)
		{
			if (i <= 0 || j < 3 || j >= 3 * width - 3 || i >= height - 1)
			{
				continue;
			}

			int newR =
				(image[i - 1][j - 3].W * 1 +
				 image[i - 1][j].W * 2 +
				 image[i - 1][j + 3].W * 1 +
				 image[i][j - 3].W * 2 +
				 image[i][j].W * 4 +
				 image[i][j + 3].W * 2 +
				 image[i + 1][j - 3].W * 1 +
				 image[i + 1][j].W * 2 +
				 image[i + 1][j + 3].W * 1) /
				16;

			int newG =
				(image[i - 1][j - 2].W * 1 +
				 image[i - 1][j + 1].W * 2 +
				 image[i - 1][j + 4].W * 1 +
				 image[i][j - 2].W * 2 +
				 image[i][j + 1].W * 4 +
				 image[i][j + 4].W * 2 +
				 image[i + 1][j - 2].W * 1 +
				 image[i + 1][j + 1].W * 2 +
				 image[i + 1][j + 4].W * 1) /
				16;

			int newB =
				(image[i - 1][j - 1].W * 1 +
				 image[i - 1][j + 2].W * 2 +
				 image[i - 1][j + 5].W * 1 +
				 image[i][j - 1].W * 2 +
				 image[i][j + 2].W * 4 +
				 image[i][j + 5].W * 2 +
				 image[i + 1][j - 1].W * 1 +
				 image[i + 1][j + 2].W * 2 +
				 image[i + 1][j + 5].W * 1) /
				16;

			if (newR > 255)
			{
				newR = 255;
			}
			else if (newR < 0)
			{
				newR = 0;
			}
			else if (newR == 0)
			{
				newR = 0;
			}

			if (newG > 255)
			{
				newG = 255;
			}
			else if (newG < 0)
			{
				newG = 0;
			}
			else if (newG == 0)
			{
				newG = 0;
			}

			if (newB > 255)
			{
				newB = 255;
			}
			else if (newB < 0)
			{
				newB = 0;
			}
			else if (newB == 0)
			{
				newB = 0;
			}

			aux[i][j].R = newR;
			aux[i][j].G = newG;
			aux[i][j].B = newB;
		}
	}

	for (int i = y1; i < y2; i++)
		for (int j = 3 * x1; j < 3 * x2; j += 3)
		{
			image[i][j].W = aux[i][j].R;
			image[i][j + 1].W = aux[i][j].G;
			image[i][j + 2].W = aux[i][j].B;
		}

	for (int i = 0; i < width; i++)
		free(aux[i]);
	free(aux);
	printf("APPLY GAUSSIAN_BLUR done\n");
}

void BLUR(char file_type[], int width, int height, int x1, int y1, int x2, int y2, int *loaded, matrix_rgb **image)
{
	if (loaded == 0)
	{
		printf("No image loaded\n");
		return;
	}
	if (strcmp(file_type, "P2") == 0 || strcmp(file_type, "P5") == 0)
	{
		printf("Easy, Charlie Chaplin\n");
		return;
	}

	matrix_rgb **aux = malloc(height * sizeof(matrix_rgb));
	for (int i = 0; i < width; i++)
		aux[i] = malloc(3 * width * sizeof(matrix_rgb));
	for (int i = 0; i < height; i++)
		for (int j = 0; j < 3 * width; j += 3)
		{
			aux[i][j].R = image[i][j].W;
			aux[i][j].G = image[i][j + 1].W;
			aux[i][j].B = image[i][j + 2].W;
		}

	for (int i = y1; i < y2; i++)
	{
		for (int j = 3 * x1; j < 3 * x2; j += 3)
		{
			if (i <= 0 || j < 3 || j >= 3 * width - 3 || i >= height - 1)
			{
				continue;
			}

			int newR =
				(image[i - 1][j - 3].W * 1 +
				 image[i - 1][j].W * 1 +
				 image[i - 1][j + 3].W * 1 +
				 image[i][j - 3].W * 1 +
				 image[i][j].W * 1 +
				 image[i][j + 3].W * 1 +
				 image[i + 1][j - 3].W * 1 +
				 image[i + 1][j].W * 1 +
				 image[i + 1][j + 3].W * 1) /
				9;

			int newG =
				(image[i - 1][j - 2].W * 1 +
				 image[i - 1][j + 1].W * 1 +
				 image[i - 1][j + 4].W * 1 +
				 image[i][j - 2].W * 1 +
				 image[i][j + 1].W * 1 +
				 image[i][j + 4].W * 1 +
				 image[i + 1][j - 2].W * 1 +
				 image[i + 1][j + 1].W * 1 +
				 image[i + 1][j + 4].W * 1) /
				9;

			int newB =
				(image[i - 1][j - 1].W * 1 +
				 image[i - 1][j + 2].W * 1 +
				 image[i - 1][j + 5].W * 1 +
				 image[i][j - 1].W * 1 +
				 image[i][j + 2].W * 1 +
				 image[i][j + 5].W * 1 +
				 image[i + 1][j - 1].W * 1 +
				 image[i + 1][j + 2].W * 1 +
				 image[i + 1][j + 5].W * 1) /
				9;

			if (newR > 255)
			{
				newR = 255;
			}
			else if (newR < 0)
			{
				newR = 0;
			}
			else if (newR == 0)
			{
				newR = 0;
			}

			if (newG > 255)
			{
				newG = 255;
			}
			else if (newG < 0)
			{
				newG = 0;
			}
			else if (newG == 0)
			{
				newG = 0;
			}

			if (newB > 255)
			{
				newB = 255;
			}
			else if (newB < 0)
			{
				newB = 0;
			}
			else if (newB == 0)
			{
				newB = 0;
			}

			aux[i][j].R = newR;
			aux[i][j].G = newG;
			aux[i][j].B = newB;
		}
	}

	for (int i = y1; i < y2; i++)
		for (int j = 3 * x1; j < 3 * x2; j += 3)
		{
			image[i][j].W = aux[i][j].R;
			image[i][j + 1].W = aux[i][j].G;
			image[i][j + 2].W = aux[i][j].B;
		}

	for (int i = 0; i < width; i++)
		free(aux[i]);
	free(aux);
	printf("APPLY BLUR done\n");
}

void EQUALIZE(char file_type[], int width, int height, int x1, int y1, int x2, int y2, int *loaded, matrix_rgb **image)
{

	if (strcmp(file_type, "P3") == 0 || strcmp(file_type, "P6") == 0)
	{
		printf("Black and white image needed\n");
		return;
	}

	// Calculăm HISTOGRAM
	int histogram[256] = {0};
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			histogram[image[i][j].W]++;
		}
	}

	double v_histogram[256] = {0};
	v_histogram[0] = histogram[0];
	for (int i = 1; i < 256; i++)
	{
		v_histogram[i] = v_histogram[i - 1] + histogram[i];
	}

	int area = height * width;
	int lut[256];
	for (int i = 0; i < 256; i++)
	{
		double new_value = ROUND((255.0 * v_histogram[i]) / area);
		if (new_value < 0)
		{
			lut[i] = 0;
		}
		else if (new_value > 255)
		{
			lut[i] = 255;
		}
		else
		{
			lut[i] = new_value;
		}
	}
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			image[i][j].W = lut[image[i][j].W];
		}
	}

	printf("Equalize done\n");
}

void HISTOGRAM(char file_type[], int width, int height, int x1, int y1, int x2, int y2, int *loaded, matrix_rgb **image, int X, int Y)
{
	if (strcmp(file_type, "P3") == 0 || strcmp(file_type, "P6") == 0)
	{

		printf("Black and white image needed\n");
		return;
	}

	int frec_val[256] = {0};
	int max_frec = 0;

	for (int i = 0; i < height; i++)
		for (int j = 0; j < width; j++)
			frec_val[image[i][j].W]++;

	for (int i = 0; i < 256; i++)
		if (frec_val[i] > max_frec)
			max_frec = frec_val[i];

	for (int i = 0; i < Y; i++)
	{

		int numar_stelute = (int)((double)frec_val[i] / max_frec * X);
		printf("%d\t|\t", frec_val[i]);

		for (int j = 0; j < numar_stelute; j++)
		{
			printf("*");
		}
		printf("\n");
	}
}

int main(void)
{
	matrix_rgb **image = NULL, **b = NULL;
	char command[10], filename[100], max_val[4], file_type[3];
	char save_name[100], params[10], buffer[10], next_c[30];
	int width, height = 0, x1 = 0, x2, y1 = 0, y2, loaded = 0, v[4], angle, test = 0;

	scanf("%s", command);

	while (strcmp(command, "EXIT") != 0)
	{

		if (strcmp(command, "LOAD") == 0)
		{
			scanf("%s", filename);
			if (image)
			{
				FREE(image, height, loaded);
			}
			image = LOAD(filename, file_type, max_val, &width, &height, &loaded);
			if (loaded == 1)
			{
				x1 = 0;
				y1 = 0;
				x2 = width;
				y2 = height;
			}

			scanf("%s", command);
		}
		else if (strcmp(command, "ROTATE") == 0)
		{
			scanf("%d", &angle);
			if (!loaded)
			{
				printf("%s\n", "No image loaded");
				scanf("%s", command);
				continue;
			}
			if (angle == 0 || angle == 360 || angle == -360)
			{
				printf("Rotated %d\n", angle);
				scanf("%s", command);
			}
			else
			{
				scanf("%s", command);
			}
		}
		else if (strcmp(command, "CROP") == 0)
		{
			image = CROP(image, &x1, &y1, &x2, &y2, file_type, &width, &height, loaded);
			scanf("%s", command);
		}
		else if (strcmp(command, "EQUALIZE") == 0)
		{
			if (loaded == 0)
			{
				printf("%s\n", "No image loaded");
				scanf("%s", command);
			}
			else
			{
				EQUALIZE(file_type, width, height, x1, y1, x2, y2, loaded, image);
				scanf("%s", command);
			}
		}
		else if (strcmp(command, "HISTOGRAM") == 0)
		{
			if (loaded == 0)
			{

				printf("No image loaded\n");
				while (getchar() != '\n')
					;
				scanf("%s", command);
			}
			else
			{
				char test1 = getchar();

				if (test1 == '\n')
				{
					printf("Invalid command\n");
					scanf("%s", command);
				}
				else
				{

					int X = -123, Y = -123;
					int test = scanf("%d %d", &X, &Y);

					int test2 = 0;
					while (getchar() != '\n')
						test2++;

					if (test != 2 || test2 > 0)
					{

						printf("Invalid command\n");
						scanf("%s", command);
					}
					else
					{

						HISTOGRAM(file_type, width, height, x1, y1, x2, y2, loaded, image, X, Y);
						scanf("%s", command);
					}
				}
			}
		}
		else if (strcmp(command, "APPLY") == 0)
		{
			char apply[30];
			fgets(next_c, 30, stdin);

			char *param = strtok(next_c, " \n");

			if (loaded == 0)
			{
				printf("%s\n", "No image loaded");
				scanf("%s", command);
			}
			else if (param == NULL)
			{
				printf("Invalid command\n");
				scanf("%s", command);
			}
			else
			{
				if (strcmp(param, "EDGE") == 0)
				{
					EDGE(file_type, width, height, x1, y1, x2, y2, loaded, image);
				}
				else if (strcmp(param, "SHARPEN") == 0)
				{
					SHARPEN(file_type, width, height, x1, y1, x2, y2, loaded, image);
				}
				else if (strcmp(param, "BLUR") == 0)
				{
					BLUR(file_type, width, height, x1, y1, x2, y2, loaded, image);
				}
				else if (strcmp(param, "GAUSSIAN_BLUR") == 0)
				{
					GAUSSIAN_BLUR(file_type, width, height, x1, y1, x2, y2, loaded, image);
				}
				else
				{
					printf("APPLY parameter invalid\n");
				}
				scanf("%s", command);
			}
		}
		else if (strcmp(command, "SELECT") == 0)
		{
			fgets(next_c, 30, stdin);
			int count = 0;
			int test1 = 0;

			char *condition = strtok(next_c, " ");

			if (strcmp(condition, "ALL") == 0 || strcmp(condition, "ALL\n") == 0)
			{
				if (loaded == 0)
				{
					scanf("%s", command);
					printf("No image loaded\n");
					continue;
				}
				printf("Selected ALL\n");
				x1 = 0;
				x2 = width;
				y1 = 0;
				y2 = height;

				scanf("%s", command);
			}
			else
			{
				int x1_s, y1_s, x2_s, y2_s;
				while (condition != NULL && count < 4)
				{
					if (count == 0 && sscanf(condition, "%d", &x1_s) != 1)
					{
						printf("%s\n", "Invalid command");
						test1 = 1;
						scanf("%s", command);
						break;
					}
					else if (count == 1 && sscanf(condition, "%d", &y1_s) != 1)
					{
						printf("%s\n", "Invalid command");
						test1 = 1;
						scanf("%s", command);
						break;
					}
					else if (count == 2 && sscanf(condition, "%d", &x2_s) != 1)
					{
						printf("%s\n", "Invalid command");
						test1 = 1;
						scanf("%s", command);
						break;
					}
					else if (count == 3 && sscanf(condition, "%d", &y2_s) != 1)
					{
						printf("%s\n", "Invalid command");
						test1 = 1;
						scanf("%s", command);
						break;
					}
					condition = strtok(NULL, " ");
					count++;
				}
				if (test1 == 1)
					continue;
				else if (count == 4 && condition == NULL)
				{
					int selected = 0;
					selected = SELECT(&x1_s, &y1_s, &x2_s, &y2_s, width, height, loaded);
					if (selected)
					{
						x1 = x1_s;
						y1 = y1_s;
						x2 = x2_s;
						y2 = y2_s;
					}
				}
				else
				{
					printf("%s\n", "Invalid command");
				}
				scanf("%s", command);
			}
		}
		else if (strcmp(command, "SAVE") == 0)
		{
			scanf("%s %s", save_name, params);
			SAVE(image, save_name, file_type, max_val, &width, &height, loaded);
			if (strcmp(params, "ascii") == 0)
			{
				scanf("%s", command);
			}
			else
			{
				strcpy(command, params);
			}
		}
		else if (strcmp(command, "EXIT") != 0)
		{
			while (getchar() != '\n')
				;
			printf("%s\n", "Invalid command");
			scanf("%s", command);
		}
	}
	FREE(image, height, loaded);
	return 0;
}