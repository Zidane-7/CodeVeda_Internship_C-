#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdio>
#include <limits>
using namespace std;

struct FileInfo {
    string name;
};

vector<FileInfo> directory;

bool validFileName(const string& name) {
    if (name.empty() || name == "." || name == "..")
        return false;

    if (name.find('/') != string::npos ||
        name.find('\\') != string::npos ||
        name.find(':') != string::npos)
        return false;

    return true;
}

bool fileExists(const string& name) {
    ifstream file(name);
    return file.good();
}

void createFile() {
    string name;

    cout << "Enter file name: ";
    getline(cin, name);

    if (!validFileName(name)) {
        cout << "Invalid file name!\n";
        return;
    }

    if (fileExists(name)) {
        cout << "File already exists!\n";
        return;
    }

    ofstream file(name);

    if (!file.is_open()) {
        cout << "Error creating file!\n";
        return;
    }

    string content;
    cout << "Enter file content: ";
    getline(cin, content);

    file << content;
    file.close();

    if (!file) {
        cout << "Error writing to file!\n";
        return;
    }

    directory.push_back({name});

    cout << "File created successfully!\n";
}

void readFile() {
    string name;

    cout << "Enter file name to read: ";
    getline(cin, name);

    if (!validFileName(name)) {
        cout << "Invalid file name!\n";
        return;
    }

    ifstream file(name);

    if (!file.is_open()) {
        cout << "File does not exist or cannot be opened!\n";
        return;
    }

    cout << "\n----- File Content -----\n";

    string line;
    while (getline(file, line)) {
        cout << line << '\n';
    }

    cout << "------------------------\n";

    file.close();
}

void deleteFile() {
    string name;

    cout << "Enter file name to delete: ";
    getline(cin, name);

    if (!validFileName(name)) {
        cout << "Invalid file name!\n";
        return;
    }

    if (!fileExists(name)) {
        cout << "File does not exist!\n";
        return;
    }

    if (remove(name.c_str()) == 0) {
        for (size_t i = 0; i < directory.size(); i++) {
            FileInfo* file = &directory[i];

            if (file->name == name) {
                directory.erase(directory.begin() + i);
                break;
            }
        }

        cout << "File deleted successfully!\n";
    } else {
        cout << "Error deleting file!\n";
    }
}

void listFiles() {
    if (directory.empty()) {
        cout << "No files created during this session.\n";
        return;
    }

    cout << "\nFiles created during this session:\n";

    for (const FileInfo* file = directory.data();
         file != directory.data() + directory.size();
         ++file) {
        cout << "- " << file->name << '\n';
    }
}

int main() {
    int choice;

    do {
        cout << "\n===== SIMPLE FILE SYSTEM =====\n";
        cout << "1. Create File\n";
        cout << "2. Read File\n";
        cout << "3. Delete File\n";
        cout << "4. List Session Files\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                createFile();
                break;

            case 2:
                readFile();
                break;

            case 3:
                deleteFile();
                break;

            case 4:
                listFiles();
                break;

            case 5:
                cout << "Exiting file system...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}