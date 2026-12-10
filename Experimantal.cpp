#include<iostream>
#include<ctime>
#include<Windows.h>
using namespace std;

int original_image[35][70][3];

int fullscreen();
int image_initialization(int image[35][70][3]);
int display_image(int image[35][70][3]);
int welcome();
int main_menu();
int blur();
int color_tone();
int directional_blur();
int brightness();
int human_image();
int hello_kitty_image();
int random_image();



int main(){
	fullscreen();
	image_initialization(original_image);
	int main_menu_choice = 0;
	do{
		system("cls");
		welcome();

		main_menu_choice = main_menu();
		if (main_menu_choice == 1) {
			display_image(original_image);
		}
		else if (main_menu_choice == 2) {
			//blur();
		}
		else if (main_menu_choice == 3) {
			//color_tone();
		}
		else if (main_menu_choice == 4) {
			//directional_blur();
		}
		else if (main_menu_choice == 5) {
			//brightness();
		}
		else if (main_menu_choice == 6) {
			cout << "Exiting the program. Goodbye!" << endl;
			break;
		}
		else {
			cout << "Invalid choice. Please try again." << endl;
		}
	} while(main_menu_choice != 6 );

	if (main_menu_choice == 6) {
		cout << "Exiting the program. Goodbye!" << endl;
	}
	return 0;
}

int welcome()
{
	cout << R"(

			 ___    __  __       _       ____     _____ 
			|_ _|  |  \/  |     / \     / ___|   | ____|
			 | |   | |\/| |    / _ \   | |  _    |  _|  
			 | |   | |  | |   / ___ \  | |_| |   | |___ 
			|___|  |_|  |_|  /_/   \_\  \____|   |_____|

 ____     ____      ___      ____     _____     ____     ____     ___     _   _      ____ 
|  _ \   |  _ \    / _ \    / ___|   | ____|   / ___|   / ___|   |_ _|   | \ | |    / ___|
| |_) |  | |_) |  | | | |  | |       |  _|     \___ \   \___ \    | |    |  \| |   | |  _ 
|  __/   |  _ <   | |_| |  | |___    | |___     ___) |   ___) |   | |    | |\  |   | |_| |
|_|      |_| \_\   \___/    \____|   |_____|   |____/   |____/   |___|   |_| \_|    \____|

--------------------------------------------------------------------------------------------)" << endl;

	return 0;
}

int main_menu() {
	int  main_menu_choice = 0;
	cout << R"(
		Choose an option from the menu below:
		1. Display Image
		2. Blur
		3. Color Tone
		4. Directional Blur
		5. Brightness
		6. Exit
		Enter your choice: )";
	cin >> main_menu_choice;
	return main_menu_choice;
}

int image_initialization(int image[35][70][3]) {
	int  choice = 0;
	do {
		system("cls");
		cout << R"(
				 ___    __  __       _       ____     _____ 
				|_ _|  |  \/  |     / \     / ___|   | ____|
				 | |   | |\/| |    / _ \   | |  _    |  _|  
				 | |   | |  | |   / ___ \  | |_| |   | |___ 
				|___|  |_|  |_|  /_/   \_\  \____|   |_____|

 ___    _   _    ___    _____    ___       _       _       ___    _____       _      _____    ___     ___     _   _ 
|_ _|  | \ | |  |_ _|  |_   _|  |_ _|     / \     | |     |_ _|  |__  /      / \    |_   _|  |_ _|   / _ \   | \ | |
 | |   |  \| |   | |     | |     | |     / _ \    | |      | |     / /      / _ \     | |     | |   | | | |  |  \| |
 | |   | |\  |   | |     | |     | |    / ___ \   | |___   | |    / /_     / ___ \    | |     | |   | |_| |  | |\  |
|___|  |_| \_|  |___|    |_|    |___|  /_/   \_\  |_____| |___|  /____|   /_/   \_\   |_|    |___|   \___/   |_| \_|

---------------------------------------------------------------------------------------------------------------------
	
	Do you want to display the image in grayscale? (y/n): )";
				char grayscale_choice;
		cin >> grayscale_choice;
		if (grayscale_choice == 'y' || grayscale_choice == 'Y') {
			for (int i = 0; i < 35; i++) {
				for (int j = 0; j < 70; j++) {
					image[i][j][0] = image[i][j][1] = image[i][j][2] = rand() % 356; // Set all channels to the same random value for grayscale
				}
			}
		}
		if (grayscale_choice == 'n' || grayscale_choice == 'N') {
			cout << R"(
		Please pick an option to initialize the image:
		1. Human
		2. Random Pixels
		Enter your choice: )";
			cin >> choice;
			if (choice != 1 && choice != 2) {
				cout << "Invalid choice. Please try again." << endl;
			}
		}
	} while (false);
	if (choice == 1) {
		human_image();
	}
	else if (choice == 2) {

		random_image();
	}
	display_image(image);
	return 0;
}

int display_image(int image[35][70][3]) {
	cout << "Displaying the image:" << endl;
	for (int i = 0; i < 35; i++) {
		for (int j = 0; j < 70; j++) {
			cout << "\033[48;2;"<< image[i][j][0] << ";" << image[i][j][1] << ";" << image[i][j][2] << "m  \033[0m";
		}
		cout << endl;
	}
	system("pause");
	return 0;
}

int fullscreen() {


	HWND hwnd = GetConsoleWindow();// Get the handle to the console window

	ShowWindow(hwnd, SW_MAXIMIZE); // Maximize the console window


	keybd_event(VK_MENU, 0, 0, 0);        // Press Alt
	keybd_event(VK_RETURN, 0, 0, 0);      // Press Enter

	keybd_event(VK_RETURN, 0, KEYEVENTF_KEYUP, 0); // Release Enter
	keybd_event(VK_MENU, 0, KEYEVENTF_KEYUP, 0);   // Release Alt

	return 0;

}

int random_image() {
	srand(time(0));
	for (int i = 0; i < 35; i++) {
		for (int j = 0; j < 70; j++) {
			original_image[i][j][0] = rand() % 356; // Red channel
			original_image[i][j][1] = rand() % 356; // Green channel
			original_image[i][j][2] = rand() % 356; // Blue channel
		}
	}
	return 0;
}

int human_image() {
	// Build a complete sunset scene on the 70x35 RGB canvas.
	const int width = 70, height = 35;
	auto pixel = [](int x, int y, int r, int g, int b) {
		if (x < 0 || x >= 70 || y < 0 || y >= 35) return;
		original_image[y][x][0] = r;
		original_image[y][x][1] = g;
		original_image[y][x][2] = b;
	};
	auto oval = [&pixel](int cx, int cy, int rx, int ry, int r, int g, int b) {
		for (int y = cy - ry; y <= cy + ry; ++y)
			for (int x = cx - rx; x <= cx + rx; ++x) {
				const float dx = static_cast<float>(x - cx) / rx;
				const float dy = static_cast<float>(y - cy) / ry;
				if (dx * dx + dy * dy <= 1.0f) pixel(x, y, r, g, b);
			}
	};

	// Peach-to-violet sky, sun, and distant mountain silhouettes.
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			const int fade = y * 3;
			pixel(x, y, 250 - fade, 166 - fade * 2, 167 - fade);
		}
	}
	oval(54, 10, 5, 4, 255, 224, 156);
	// Small V-shaped bird silhouettes cross the open sky behind the person.
	const int birdX[] = { 13, 22, 47 };
	const int birdY[] = { 8, 12, 6 };
	for (int i = 0; i < 3; ++i) {
		const int x = birdX[i], y = birdY[i];
		pixel(x, y, 91, 67, 83);
		pixel(x + 1, y + 1, 91, 67, 83);
		pixel(x + 2, y + 2, 91, 67, 83);
		pixel(x + 3, y + 1, 91, 67, 83);
		pixel(x + 4, y, 91, 67, 83);
	}
	for (int x = 0; x < width; ++x) {
		const int ridge = 17 + ((x * 13 / 7 + x / 5) % 5);
		for (int y = ridge; y < 23; ++y) pixel(x, y, 100, 91, 133);
	}
	// A calm lake catches the sunset beneath the hills.
	for (int y = 23; y < 31; ++y) {
		for (int x = 0; x < width; ++x) {
			const int shimmer = ((x + y * 3) % 13 < 3) ? 17 : 0;
			pixel(x, y, 88 + shimmer, 119 + shimmer, 154 + shimmer);
		}
	}
	for (int x = 0; x < width; ++x) pixel(x, 31, 54, 83, 77);
	// Grassy foreground, with a few tiny flowers at the edges.
	for (int y = 32; y < height; ++y)
		for (int x = 0; x < width; ++x) pixel(x, y, 43, 93 + (x % 3) * 5, 65);
	const int flowerPositions[] = { 5, 11, 59, 65 };
	for (int i = 0; i < 4; ++i) {
		const int x = flowerPositions[i];
		pixel(x, 31, 255, 222, 153);
		pixel(x, 32, 241, 148, 164);
	}

	// A standing person, drawn from legs upward so the silhouette stays clear.
	// Trousers and shoes.
	for (int y = 26; y <= 32; ++y) {
		for (int x = 31; x <= 34; ++x) pixel(x, y, 43, 53, 88);
		for (int x = 37; x <= 40; ++x) pixel(x, y, 43, 53, 88);
	}
	for (int x = 29; x <= 34; ++x) pixel(x, 33, 35, 34, 47);
	for (int x = 37; x <= 42; ++x) pixel(x, 33, 35, 34, 47);
	// Arms and a softly lit jacket torso.
	for (int y = 19; y <= 25; ++y) {
		pixel(28, y, 206, 151, 119); pixel(29, y, 206, 151, 119);
		pixel(42, y, 206, 151, 119); pixel(43, y, 206, 151, 119);
	}
	for (int y = 19; y <= 26; ++y) {
		const int halfWidth = y < 22 ? 6 : 5;
		for (int x = 35 - halfWidth; x <= 35 + halfWidth; ++x)
			pixel(x, y, x < 35 ? 57 : 70, x < 35 ? 94 : 108, x < 35 ? 137 : 151);
	}
	// Collar, neck, and face.
	for (int y = 17; y <= 19; ++y)
		for (int x = 33; x <= 37; ++x) pixel(x, y, 204, 145, 112);
	oval(35, 13, 5, 6, 226, 169, 132);
	// Hair and a few small facial marks make the figure read as a person.
	for (int y = 7; y <= 11; ++y)
		for (int x = 30; x <= 40; ++x) {
			const int dx = x - 35, dy = y - 10;
			if (dx * dx + dy * dy <= 29 && (y <= 9 || x < 32 || x > 38)) pixel(x, y, 48, 34, 35);
		}
	pixel(33, 13, 79, 55, 48); pixel(37, 13, 79, 55, 48);
	pixel(35, 14, 164, 76, 78); pixel(34, 15, 164, 76, 78); pixel(35, 15, 164, 76, 78); pixel(36, 15, 164, 76, 78);
	pixel(34, 22, 207, 210, 218); pixel(36, 22, 207, 210, 218);

	return 0;
}

int color_tone() {
	system("cls");
	cout << R"(

)";
	return 0;
}

int hello_kitty_image() {
	// Draw Hello Kitty on the same 70x35 RGB canvas used by the other images.
	const int width = 70, height = 35;
	auto pixel = [](int x, int y, int r, int g, int b) {
		if (x < 0 || x >= 70 || y < 0 || y >= 35) return;
		original_image[y][x][0] = r;
		original_image[y][x][1] = g;
		original_image[y][x][2] = b;
	};
	auto oval = [&pixel](int cx, int cy, int rx, int ry, int r, int g, int b) {
		for (int y = cy - ry; y <= cy + ry; ++y)
			for (int x = cx - rx; x <= cx + rx; ++x) {
				const float dx = static_cast<float>(x - cx) / rx;
				const float dy = static_cast<float>(y - cy) / ry;
				if (dx * dx + dy * dy <= 1.0f) pixel(x, y, r, g, b);
			}
	};

	// Soft pink background with subtle vertical stripes.
	for (int y = 0; y < height; ++y)
		for (int x = 0; x < width; ++x)
			pixel(x, y, (x / 7) % 2 ? 255 : 250, (x / 7) % 2 ? 222 : 211, (x / 7) % 2 ? 235 : 226);

	// Head and ears, outlined in charcoal, then filled white.
	oval(35, 18, 18, 13, 70, 57, 65);
	for (int y = 5; y <= 15; ++y) {
		for (int x = 19; x <= 51; ++x) {
			const float dx = (x - 35) / 17.0f, dy = (y - 17) / 12.0f;
			if (dx * dx + dy * dy <= 1.0f) pixel(x, y, 255, 255, 250);
		}
	}
	// Triangular ears stand above the rounded head.
	for (int y = 3; y <= 10; ++y) {
		const int leftEdge = 22 + (y - 3), rightEdge = 48 - (y - 3);
		for (int x = leftEdge; x <= 28; ++x) pixel(x, y, 70, 57, 65);
		for (int x = 42; x <= rightEdge; ++x) pixel(x, y, 70, 57, 65);
	}
	for (int y = 4; y <= 9; ++y) {
		for (int x = 24 + (y - 4); x <= 27; ++x) pixel(x, y, 255, 255, 250);
		for (int x = 43; x <= 45 - (y - 4); ++x) pixel(x, y, 255, 255, 250);
	}
	oval(35, 18, 17, 12, 255, 255, 250);

	// Pink bow on the upper right, with a bright center knot.
	oval(49, 9, 5, 4, 225, 74, 130);
	oval(59, 9, 5, 4, 225, 74, 130);
	oval(54, 9, 2, 2, 255, 190, 207);
	pixel(48, 7, 255, 153, 180); pixel(58, 7, 255, 153, 180);

	// Face: oval eyes, a yellow nose, and three whiskers on each side.
	oval(30, 17, 1, 2, 48, 42, 47);
	oval(41, 17, 1, 2, 48, 42, 47);
	oval(35, 20, 2, 1, 255, 190, 54);
	pixel(20, 17, 80, 67, 73); pixel(17, 16, 80, 67, 73); pixel(17, 18, 80, 67, 73);
	pixel(50, 17, 80, 67, 73); pixel(53, 16, 80, 67, 73); pixel(53, 18, 80, 67, 73);
	// Tiny pink cheeks add a friendly expression.
	oval(25, 21, 2, 1, 255, 190, 207);
	oval(45, 21, 2, 1, 255, 190, 207);

	return 0;
}
