#include <iostream>
#include <string>
#include <filesystem>
#include <cctype>
#include <limits>

using namespace std;
namespace fs = std::filesystem;

void showMainMenu();
int  getMenuChoice();

void list_file();
void listAllFiles();
void listFilesByExtension();
void listFilesByPattern();
bool matchPattern(const string& filename, const string& pattern);

void directory();

void change_dir();
void moveToParent();
void moveToRoot();
void moveToSpecificPath();

void pauseScreen();

int main() {
    int choice;

    do {
        showMainMenu();
        choice = getMenuChoice();

        switch (choice) {
            case 1:
                list_file();
                break;
            case 2:
                directory();
                break;
            case 3:
                change_dir();
                break;
            case 4:
                cout << "\nExiting Program...\n";
                break;
            default:
                cout << "\nInvalid Number. Please Try Again.\n";
        }

        if (choice != 4) pauseScreen();

    } while (choice != 4);

    return 0;
}

void showMainMenu() {
    cout << "\n\t\tMAIN MENU\n";
    cout << "\t------------------------\n";
    cout << "1. To Display List of Files\n";
    cout << "2. To Create New Directory\n";
    cout << "3. To Change the Working Directory\n";
    cout << "4. Exit\n";
    cout << "Enter the Number: ";
}

int getMenuChoice() {
    int choice;
    cin >> choice;

    while (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Input. Please Enter a Number: ";
        cin >> choice;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

void list_file() {
    int choice;
    cout << "\n\t\tLIST FILE DETAIL\n";
    cout << "\t--------------------------------\n";
    cout << "1. List All Files\n";
    cout << "2. List of Extension Files\n";
    cout << "3. List of Name Wise\n";
    cout << "Enter the Number: ";
    choice = getMenuChoice();

    switch (choice) {
        case 1: listAllFiles();         break;
        case 2: listFilesByExtension(); break;
        case 3: listFilesByPattern();   break;
        default:
            cout << "Invalid Number.\n";
    }
}

void listAllFiles() {
    cout << "\nList of All(*.*) Files\n";

    int count = 0;
    try {
        for (const auto& entry : fs::directory_iterator(fs::current_path())) {
            cout << entry.path().filename().string() << "\n";
            count++;
        }
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << "\n";
    }

    cout << "\nTotal Files: " << count << "\n";
}

void listFilesByExtension() {
    string ext;
    cout << "\nEnter the Extension (e.g. .txt): ";
    getline(cin, ext);

    if (!ext.empty() && ext[0] != '.') ext = "." + ext;

    cout << "\nList of (" << ext << ") Files\n";

    int count = 0;
    try {
        for (const auto& entry : fs::directory_iterator(fs::current_path())) {
            if (entry.is_regular_file() &&
                entry.path().extension().string() == ext) {
                cout << entry.path().filename().string() << "\n";
                count++;
            }
        }
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << "\n";
    }

    cout << "\nTotal Files: " << count << "\n";
}

void listFilesByPattern() {
    string pattern;
    cout << "\nEnter the Pattern (e.g. moha*.*): ";
    getline(cin, pattern);

    cout << "\nList of (" << pattern << ") Files\n";

    int count = 0;
    try {
        for (const auto& entry : fs::directory_iterator(fs::current_path())) {
            string filename = entry.path().filename().string();
            if (matchPattern(filename, pattern)) {
                cout << filename << "\n";
                count++;
            }
        }
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << "\n";
    }

    cout << "\nTotal Files: " << count << "\n";
}

bool matchPattern(const string& filename, const string& pattern) {
    size_t f = 0, p = 0;
    size_t starIdx = string::npos, matchIdx = 0;

    while (f < filename.size()) {
        if (p < pattern.size() &&
            (pattern[p] == '?' || tolower((unsigned char)pattern[p]) == tolower((unsigned char)filename[f]))) {
            f++;
            p++;
        } else if (p < pattern.size() && pattern[p] == '*') {
            starIdx = p;
            matchIdx = f;
            p++;
        } else if (starIdx != string::npos) {
            p = starIdx + 1;
            f = ++matchIdx;
        } else {
            return false;
        }
    }

    while (p < pattern.size() && pattern[p] == '*') p++;

    return p == pattern.size();
}

void directory() {
    string dirName;
    cout << "\nEnter the Directory name: ";
    getline(cin, dirName);

    cout << "Current directory: " << fs::current_path().string() << "\n";

    if (dirName.empty()) {
        cout << "Error: Directory name cannot be empty.\n";
        return;
    }

    try {
        if (fs::exists(dirName)) {
            cout << dirName << " Directory Already Exists\n";
        } else if (fs::create_directory(dirName)) {
            cout << dirName << " Directory Successfully Created\n";
        } else {
            cout << "Error: Failed to create " << dirName << " Directory\n";
        }
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void change_dir() {
    int choice;
    cout << "\nCurrent Directory: " << fs::current_path().string() << "\n";
    cout << "\t\tChange Directory\n";
    cout << "\t-----------------\n";
    cout << "1. Step by Step Backward\n";
    cout << "2. Goto Root Directory\n";
    cout << "3. Forward Directory\n";
    cout << "Enter the Number: ";
    choice = getMenuChoice();

    switch (choice) {
        case 1: moveToParent();       break;
        case 2: moveToRoot();         break;
        case 3: moveToSpecificPath(); break;
        default:
            cout << "Invalid Number.\n";
    }
}

void moveToParent() {
    try {
        fs::path current = fs::current_path();
        fs::path parent  = current.parent_path();

        if (parent.empty() || parent == current) {
            cout << "\nAlready at the Root Directory.\n";
        } else {
            fs::current_path(parent);
            cout << "\nCurrent Directory: " << fs::current_path().string() << "\n";
        }
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void moveToRoot() {
    try {
        fs::path root = fs::current_path().root_path();
        fs::current_path(root);
        cout << "\nCurrent Directory: " << fs::current_path().string() << "\n";
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void moveToSpecificPath() {
    string path;
    cout << "\nPlease enter the Directory Name: ";
    getline(cin, path);

    try {
        if (!fs::exists(path)) {
            cout << "Error: \"" << path << "\" does not exist.\n";
            return;
        } else if (!fs::is_directory(path)) {
            cout << "Error: \"" << path << "\" is not a directory.\n";
            return;
        }
        fs::current_path(path);
    } catch (const fs::filesystem_error& e) {
        cout << "Error: " << e.what() << "\n";
        return;
    }

    cout << "Current Directory: " << fs::current_path().string() << "\n";
}

void pauseScreen() {
    cout << "Press any key to continue...";
    cin.get();
}