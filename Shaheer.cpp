#include<iostream>
#include<ctime>
#include<windows.h>
using namespace std;
const int height = 35;
const int width = 70;
int original_image[height][width];
int intermediate_image[height + 2][width + 2] = {0};
int result_image[height][width];
int kernel[3][3] = {0};
int filter_choice = 0;



int initialize_image(int array[height][width]);
int fullscreen();
int welcome();
int main_menu();
int display_original_image_pixels(int image[height][width]);
int display_original_image_matrix(int image[height][width]);
int display_original_image_choice(int image[height][width]);
int select_filter();
int averaging_filter(int image[height + 2][width + 2], int result[height][width]);
int creation_of_intermediate_image();
int resulting_image_display();
int apply_convolution(int image[height + 2][width + 2], int result_image[height][width], int kernel[3][3]);


int main_menu() {
	int  main_menu_choice = 0;
	cout << R"(
		Choose an option from the menu below:
		1. Generate Random Image
		2. Display Original Image
		3. Select Filter
		4. Apply Convolution
		5. Show Resulting Image
		6. Exit
		Enter your choice: )";
	cin >> main_menu_choice;
	return main_menu_choice;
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
int fullscreen() {


	HWND hwnd = GetConsoleWindow();// Get the handle to the console window

	ShowWindow(hwnd, SW_MAXIMIZE); // Maximize the console window


	keybd_event(VK_MENU, 0, 0, 0);        // Press Alt
	keybd_event(VK_RETURN, 0, 0, 0);      // Press Enter

	keybd_event(VK_RETURN, 0, KEYEVENTF_KEYUP, 0); // Release Enter
	keybd_event(VK_MENU, 0, KEYEVENTF_KEYUP, 0);   // Release Alt

	return 0;

}
int initialize_image(int array[height][width]) {
	srand(time(0));
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			array[i][j] = rand() % 256;
		}
	}

	cout << "Random image generated successfully." << endl;
	system("pause");
	return 0;
}
int display_original_image_pixels(int image[height][width]) {
	cout << "Displaying the image:" << endl;
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			cout << "\033[48;2;" << image[i][j] << ";" << image[i][j] << ";" << image[i][j] << "m  \033[0m";
		}
		cout << endl;
	}
	system("pause");
	return 0;
}
int display_original_image_matrix(int image[height][width]) {
	cout << "Displaying the image as a matrix of numbers:" << endl;
	for (int i = 0; i < height; i++) {
		if (i == 0)
			cout << "[";
		else if (i == height - 1)
			cout << "]";
		else
			cout << "|";
		for (int j = 0; j < width; j++) {
			cout << image[i][j] << ", ";
		}
		if (i == 0)
			cout << "]";
		else if (i == height - 1)
			cout << "[";
		else
			cout << "|";
		cout << endl;
	}
	system("pause");
	return 0;
}
int display_original_image_choice(int image[height][width]) {
	cout << "Would you like to display the original image in pixels or as a matrix of numbers?" << endl;
	cout << "1. Pixels" << endl;
	cout << "2. Matrix" << endl;
	cout << "Enter your choice: ";
	int choice;
	cin >> choice;
	if (choice == 1) {
		display_original_image_pixels(image);
	}
	else if (choice == 2) {
		display_original_image_matrix(image);
	}
	return 0;

}
int creation_of_intermediate_image(){
	for (int i = 0; i < height; i++) { // Loop to create an intermediate image with a border of same pixel values around the original image
		if (i == 0) {
			for (int j = 0; j < width; j++) {// Loop to copy the first row of the original image to the first row of the intermediate image
				intermediate_image[i][j + 1] = original_image[i][j];// Copy the first row of the original image to the first row of the intermediate image
			}
		}
		if (i == (height - 1)) {// Loop to copy the last row of the original image to the last row of the intermediate image
			for (int j = 0; j < width; j++) {// Loop to copy the last row of the original image to the last row of the intermediate image
				intermediate_image[i + 2][j + 1] = original_image[i][j];// Copy the last row of the original image to the last row of the intermediate image
			}
		}

		intermediate_image[i + 1][0] = original_image[i][0];// Copy the first column of the original image to the first column of the intermediate image
		intermediate_image[i + 1][width + 1] = original_image[i][width - 1];//Copy the last column of the original image to the last column of the intermediate image

		for (int j = 0; j < width; j++) {// Loop to copy the original image to the intermediate image
			intermediate_image[i + 1][j + 1] = original_image[i][j];// Copy the original image to the intermediate image
		}

	}

	// Display the intermediate image as pixels

	for (int i = 0; i < height + 2; i++) {
		for (int j = 0; j < width + 2; j++) {
			cout << "\033[48;2;" << intermediate_image[i][j] << ";" << intermediate_image[i][j] << ";" << intermediate_image[i][j] << "m  \033[0m";
		}
		cout << endl;
	}
	return 0;
}
int select_filter() {

	creation_of_intermediate_image();


	cout << R"(
		  ____    _____   _       _____    ____   _____ 
		 / ___|  | ____| | |     | ____|  / ___| |_   _|
		 \___ \  |  _|   | |     |  _|   | |       | |  
		  ___) | | |___  | |___  | |___  | |___    | |  
		 |____/  |_____| |_____| |_____|  \____|   |_|  

		  _____   ___   _       _____   _____   ____  
		 |  ___| |_ _| | |     |_   _| | ____| |  _ \ 
		 | |_     | |  | |       | |   |  _|   | |_) |
		 |  _|    | |  | |___    | |   | |___  |  _ < 
		 |_|     |___| |_____|   |_|   |_____| |_| \_\

		-------------------------------------------------

		Choose a filter to apply to the image:
		1. Averaging Filter
		2. Sharpening Filter
		3. Edge Detection Filter
		Enter your choice: 
)";
	cin >> filter_choice;

	if (filter_choice == 1) {
		averaging_filter(intermediate_image, result_image);
	}
	else if (filter_choice == 2) {
		// Code for sharpening filter
	}
	else if (filter_choice == 3) {
		// Code for edge detection filter
	}
	else {
		cout << "Invalid choice. Please try again." << endl;
	}
	return 0;
}
int averaging_filter(int image[height + 2][width + 2], int result_image[height][width]) {
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 3; j++) {
			kernel[i][j] = 1;
		}
	}

	cout << "Averaging filter selected." << endl;
	system("pause");

	return 0;
}
int resulting_image_display() {
	cout << "Displaying the resulting image:" << endl;
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			cout << "\033[48;2;" << result_image[i][j] << ";" << result_image[i][j] << ";" << result_image[i][j] << "m  \033[0m";
		}
		cout << endl;
	}
	system("pause");
	return 0;
}
int apply_convolution(int image[height + 2][width + 2], int result[height][width], int kernel[3][3]) {
	float sum = 0;
	float value = 0;
	for (int i = 0; i < height; i++) {
		for (int j = 0;j < width;j++) {
			sum = 0;
			value = 0;
			for (int ki = 0;ki < 3;ki++) {
				for (int kj = 0;kj < 3;kj++) {
					sum += intermediate_image[i + ki][j + kj] * kernel[ki][kj];
				}
			}
			if (filter_choice == 1) {
				value = (sum / 9.0);
			}
			else if (filter_choice == 2) {
				value = sum;
			}
			else if (filter_choice == 3) {
				value = sum;
			}
			if (value > 255) {
				value = 255;
			}
			else if (value < 0) {
				value = 0;
			}
			result[i][j] = (int)value;

		}
	}
	cout << "Convolution applied successfully." << endl;
	system("pause");
	return 0;
}


int  main() {
	fullscreen();
	int main_menu_choice = 0;
	do{
		system("cls");
		welcome();
		main_menu_choice = main_menu();

		if (main_menu_choice == 1) {
			initialize_image(original_image);
		}
		else if (main_menu_choice == 2) {
			display_original_image_choice(original_image);
		}
		else if (main_menu_choice == 3) {
			select_filter();
		}
		else if (main_menu_choice == 4) {
			apply_convolution(intermediate_image, result_image, kernel);
		}
		else if (main_menu_choice == 5) {
			resulting_image_display();
		}
	} while (main_menu_choice != 6);
	return 0;
}