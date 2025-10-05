#include <iostream>
#include <fstream>
#include <string>
#include <limits> // Required for clearing input buffer

/**
 * @brief A simple XOR-based encryption/decryption function.
 * * This function applies a simple XOR cipher with a fixed key to a string.
 * Applying the same function twice will return the original string.
 * This is used to avoid storing passwords in plain text.
 * * @param data The string to be encrypted or decrypted.
 * @return The resulting string after applying the XOR cipher.
 */
std::string encryptDecrypt(const std::string& data) {
    char key = 'S'; // A simple secret key for XOR
    std::string result = data;
    for (size_t i = 0; i < data.size(); i++) {
        result[i] = data[i] ^ key;
    }
    return result;
}

/**
 * @brief Handles the user registration process.
 * * Prompts the user for a new username and password. It validates that the inputs
 * are not empty and checks if the username already exists. If the username is unique,
 * it encrypts the password and stores the credentials in a new file named
 * after the username within a 'users' directory.
 */
void registerUser() {
    std::string username, password;

    std::cout << "\n--- User Registration ---" << std::endl;
    std::cout << "Enter a username: ";
    std::cin >> username;

    std::cout << "Enter a password: ";
    std::cin >> password;

    // --- Input Validation ---
    if (username.empty() || password.empty()) {
        std::cout << "\n[Error] Username or password cannot be empty." << std::endl;
        return;
    }

    // --- Check for Duplicate Usernames ---
    std::ifstream userFile("users/" + username + ".txt");
    if (userFile.good()) {
        std::cout << "\n[Error] Username already exists. Please choose a different one." << std::endl;
        userFile.close();
        return;
    }
    userFile.close();

    // --- Store User Credentials ---
    std::ofstream newUserFile("users/" + username + ".txt");
    if (!newUserFile.is_open()) {
        std::cerr << "\n[Error] Could not open file for writing. Ensure the 'users' directory exists." << std::endl;
        return;
    }

    std::string encryptedPassword = encryptDecrypt(password);
    newUserFile << encryptedPassword;
    newUserFile.close();

    std::cout << "\n[Success] Registration completed successfully!" << std::endl;
}

/**
 * @brief Handles the user login process.
 * * Prompts the user for their username and password. It then tries to find the
 * corresponding user file. If found, it reads the encrypted password, decrypts it,
 * and compares it with the password provided by the user.
 */
void loginUser() {
    std::string username, password, storedEncryptedPassword;

    std::cout << "\n--- User Login ---" << std::endl;
    std::cout << "Enter your username: ";
    std::cin >> username;

    std::cout << "Enter your password: ";
    std::cin >> password;
    
    // --- Input Validation ---
    if (username.empty() || password.empty()) {
        std::cout << "\n[Error] Username or password cannot be empty." << std::endl;
        return;
    }

    // --- Verify User Identity ---
    std::ifstream userFile("users/" + username + ".txt");
    if (!userFile.is_open()) {
        std::cout << "\n[Error] Invalid username or password." << std::endl;
        return;
    }

    userFile >> storedEncryptedPassword;
    userFile.close();

    std::string decryptedPassword = encryptDecrypt(storedEncryptedPassword);

    if (password == decryptedPassword) {
        std::cout << "\n[Success] Login successful! Welcome, " << username << "!" << std::endl;
    } else {
        std::cout << "\n[Error] Invalid username or password." << std::endl;
    }
}

/**
 * @brief Displays the main menu to the user.
 */
void showMenu() {
    std::cout << "\n======================================" << std::endl;
    std::cout << "   Login and Registration System" << std::endl;
    std::cout << "======================================" << std::endl;
    std::cout << "1. Register" << std::endl;
    std::cout << "2. Login" << std::endl;
    std::cout << "3. Exit" << std::endl;
    std::cout << "--------------------------------------" << std::endl;
    std::cout << "Enter your choice: ";
}

/**
 * @brief The main function and entry point of the program.
 * * It runs a loop that displays a menu for the user to choose between
 * registering, logging in, or exiting the application.
 */
int main() {
    int choice;

    while (true) {
        showMenu();
        std::cin >> choice;

        // --- Input Validation for Menu Choice ---
        if (std::cin.fail()) {
            std::cout << "\n[Error] Invalid input. Please enter a number (1-3)." << std::endl;
            std::cin.clear(); // Clear the error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard bad input
            continue; // Skip the rest of the loop and show the menu again
        }

        switch (choice) {
            case 1:
                registerUser();
                break;
            case 2:
                loginUser();
                break;
            case 3:
                std::cout << "\nExiting the program. Goodbye!" << std::endl;
                return 0;
            default:
                std::cout << "\n[Error] Invalid choice. Please select a valid option (1-3)." << std::endl;
                break;
        }
    }

    return 0;
}
