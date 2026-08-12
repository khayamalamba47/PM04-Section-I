#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>

struct Person {
    int id;
    std::string name;
    int age;
};

std::vector<Person> database;

// PA0901 Add people
void addPerson() {
    Person p;
    std::cout << "Enter Person ID: ";
    std::cin >> p.id;
    std::cin.ignore(); // Clear input buffer
    std::cout << "Enter Name: ";
    std::getline(std::cin, p.name);
    std::cout << "Enter Age: ";
    std::cin >> p.age;

    database.push_back(p);
    std::cout << "Person added successfully.\n";
}

// PA0902 Show added people
void showPeople() {
    if (database.empty()) {
        std::cout << "No people found in the database.\n";
        return;
    }
    std::cout << "\n People in Database \n";
    for (const auto& p : database) {
        std::cout << "ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age << "\n";
    }
}

// PA0903 Save people to file
void savePeopleToFile(const std::string& filename = "database.txt") {
    std::ofstream outFile(filename);
    if (!outFile) {
        std::cerr << "Error: Could not open file for writing.\n";
        return;
    }
    for (const auto& p : database) {
        outFile << p.id << "," << p.name << "," << p.age << "\n";
    }
    outFile.close();
    std::cout << "Database saved to '" << filename << "' successfully.\n";
}

// PA0904 Load people from file
void loadPeopleFromFile(const std::string& filename = "database.txt") {
    std::ifstream inFile(filename);
    if (!inFile) {
        std::cerr << "Error: Could not open file for reading.\n";
        return;
    }

    database.clear();
    std::string line;
    while (std::getline(inFile, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string idStr, name, ageStr;

        if (std::getline(ss, idStr, ',') &&
            std::getline(ss, name, ',') &&
            std::getline(ss, ageStr, ',')) {
            Person p;
            p.id = std::stoi(idStr);
            p.name = name;
            p.age = std::stoi(ageStr);
            database.push_back(p);
        }
    }
    inFile.close();
    std::cout << "Database loaded from '" << filename << "' successfully.\n";
}

// PA0905 Search database by typing a name
void searchByName() {
    std::cin.ignore();
    std::string searchName;
    std::cout << "Enter name to search: ";
    std::getline(std::cin, searchName);

    bool found = false;
    for (const auto& p : database) {
        // Case-insensitive/substring check
        if (p.name.find(searchName) != std::string::npos) {
            std::cout << "Found -> ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age << "\n";
            found = true;
        }
    }
    if (!found) {
        std::cout << "No matching person found for '" << searchName << "'.\n";
    }
}

// PA0906 Remove person by ID
void removeByID() {
    int targetID;
    std::cout << "Enter ID of person to remove: ";
    std::cin >> targetID;

    auto it = std::remove_if(database.begin(), database.end(), [targetID](const Person& p) {
        return p.id == targetID;
    });

    if (it != database.end()) {
        database.erase(it, database.end());
        std::cout << "Person with ID " << targetID << " removed successfully.\n";
    } else {
        std::cout << "Person with ID " << targetID << " not found.\n";
    }
}

int main() {
    int choice;
    do {
        std::cout << "\n \n";
        std::cout << "      MINI DATABASE SYSTEM       \n";
        std::cout << " \n";
        std::cout << "1. PA0901: Add Person\n";
        std::cout << "2. PA0902: Show Added People\n";
        std::cout << "3. PA0903: Save People to File\n";
        std::cout << "4. PA0904: Load People from File\n";
        std::cout << "5. PA0905: Search Database by Name\n";
        std::cout << "6. PA0906: Remove Person by ID\n";
        std::cout << "0. Exit\n";
        std::cout << "Select an option: ";
        std::cin >> choice;

        switch (choice) {
            case 1: addPerson(); break;
            case 2: showPeople(); break;
            case 3: savePeopleToFile(); break;
            case 4: loadPeopleFromFile(); break;
            case 5: searchByName(); break;
            case 6: removeByID(); break;
            case 0: std::cout << "Exiting application.\n"; break;
            default: std::cout << "Invalid selection. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}