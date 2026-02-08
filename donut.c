#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef unsigned long long u64;

#define TWOPI 6.28318530718
#define MAX_DONUT_SIZE 100
#define MAX_STRING_LENGTH (MAX_DONUT_SIZE * (MAX_DONUT_SIZE + 1) + 1)

int donutHeight = 28;
int donutWidth = 56;
u64 periodMS = 4000;

// Get the current angle in the rotation period.
inline double angle() {
	struct timespec now;
	timespec_get(&now, TIME_UTC);
	u64 ms = ((u64)now.tv_sec * (u64)1000) + ((u64)now.tv_nsec / (u64)1000000);
	return ((double)(ms % periodMS) / (double)periodMS) * TWOPI;
}

double matrix[9] = {
	1.0, 0.0, 0.0,
	0.0, 1.0, 0.0,
	0.0, 0.0, 1.0,
};

// Return the square of the given point's distance from the circle.
inline double dDonut(double x, double y, double z) {

	// Get the distance from the z-axis.
	double d = sqrt(x * x + y * y);

	// Get the target location on the circle.
	double cx = x / d, cy = y / d, cz = 0.0;

	// Get the distance from the target location.
	double dx = x - cx, dy = y - cy, dz = z - cz;
	return dx * dx + dy * dy + dz * dz;
}

// Get the pixel representing the intersection between the given line and donut.
inline char getPixel(double x, double y, double z, double dx, double dy, double dz) {

	// Transform the line parametrization to a space relative to the circle using the angle, center, and change in angles based on angle.
	// This gives us x, y, z relative to the circle as functions of time.
	double xr = matrix[0] * x + matrix[1] * y + matrix[2] * z;
	double yr = matrix[3] * x + matrix[4] * y + matrix[5] * z;
	double zr = matrix[6] * x + matrix[7] * y + matrix[8] * z;
	double dxr = matrix[0] * dx + matrix[1] * dy + matrix[2] * dz;
	double dyr = matrix[3] * dx + matrix[4] * dy + matrix[5] * dz;
	double dzr = matrix[6] * dx + matrix[7] * dy + matrix[8] * dz;

	// Test a lot of points on this pixel's ray.
	for (double t = 0.0; t < 4.0; t += 0.05) {
		// Get the coordinates at this point.
		double X = xr + dxr * t, Y = yr + dyr * t, Z = zr + dzr * t;

		double d = dDonut(X, Y, Z);

		// If the distance to the circle squared is less than the donut thickness squared, shade the pixel.
		if (d <= 0.25) {
			if (t < 0.8) {
				return '@';
			}
			if (t < 1.1) {
				return '#';
			}
			if (t < 1.4) {
				return '%';
			}
			if (t < 1.7) {
				return '=';
			}
			if (t < 2.0) {
				return 'o';
			}
			if (t < 2.3) {
				return '*';
			}
			if (t < 2.6) {
				return '~';
			}
			return '.';
		}
	}

	// If the ray never gets close enough to the circle, do not shade the pixel.
	return ' ';
}

// Draw the donut at its current rotation.
inline void draw() {
	char s[MAX_STRING_LENGTH];

	// Set the transformation matrix based on the angle.
	double a = angle();
	matrix[0] = sin(a);
	matrix[1] = -cos(a);
	matrix[2] = 0.0;
	matrix[3] = 0.0;
	matrix[4] = 0.0;
	matrix[5] = -1.0;
	matrix[6] = cos(a);
	matrix[7] = sin(a);
	matrix[8] = 0.0;

	int nr = donutHeight, nc = donutWidth, area = nr * nc;

	// Set empty spaces as the background.
	for (int i = 0; i < area; i++) {
		s[i] = ' ';
	}

	// Draw the donut.
	for (int i = 0; i < nr; i++) {
		for (int j = 0; j < nc; j++) {

			// Get the parametrization of the line coming from this pixel.
			double x = -2.0, y = 3.2 * (((double)nc / 2.0) - (double)j) / (double)nc, z = 3.2 * (((double)nr / 2.0) - (double)i) / (double)nr;
			double dx = 1.0, dy = 0.0, dz = 0.0;

			// Draw this pixel of the donut.
			s[i * (nc + 1) + j] = getPixel(x, y, z, dx, dy, dz);
		}

		// Set newlines.
		s[i * (nc + 1) + nc] = '\n';
	}

	s[nr * (nc + 1)] = '\0';
	#ifdef _WIN32
		system("cls");
	#endif
	printf("%s", s);
}

int main() {
	while (1) {
		draw();
	}

	return 0;
}
