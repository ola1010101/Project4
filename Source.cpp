#include <iostream>
#include <fstream>
#include <vector>
#include <string>

const std::string FILENAME = "notes.txt";

std::vector<std::string> loadNotes() {
    std::vector<std::string> notes;
    std::ifstream file(FILENAME);

    if (file.is_open()) {
        std::string line;
        while (getline(file, line)) {
            if (!line.empty()) {
                notes.push_back(line);
            }
        }
        file.close();
    }
    return notes;
}

void saveNotes(const std::vector<std::string>& notes) {
    std::ofstream file(FILENAME);
    if (file.is_open()) {
        for (const std::string& note : notes) {
            file << note << "\n";
        }
        file.close();
    }
}

void showAllNotes(const std::vector<std::string>& notes) {
    if (notes.empty()) {
        std::cout << "Заметок нет.\n";
        return;
    }

    std::cout << "Список заметок:\n";
    for (int i = 0; i < notes.size(); i++) {
        std::cout << (i + 1) << ". " << notes[i] << "\n";
    }
}

void addNote(std::vector<std::string>& notes) {
    std::string newNote;
    std::cout << "Введите новую заметку: ";
    std::cin.ignore();
    getline(std::cin, newNote);

    if (!newNote.empty()) {
        notes.push_back(newNote);
        saveNotes(notes);
        std::cout << "Заметка добавлена!\n";
    }
    else {
        std::cout << "Заметка не может быть пустой.\n";
    }
}

void deleteNote(std::vector<std::string>& notes) {
    if (notes.empty()) {
        std::cout << "Заметок нет, удалять нечего.\n";
        return;
    }

    showAllNotes(notes);
    std::cout << "Введите номер заметки для удаления: ";

    int noteNumber;
    std::cin >> noteNumber;

    if (std::cin.fail()) {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Ошибка: введите число!\n";
        return;
    }

    if (noteNumber >= 1 && noteNumber <= notes.size()) {
        notes.erase(notes.begin() + (noteNumber - 1));
        saveNotes(notes);
        std::cout << "Заметка удалена!\n";
    }
    else {
        std::cout << "Неверный номер заметки.\n";
    }
}

void showMenu() {
    std::cout << "\n=== Менеджер заметок ===\n";
    std::cout << "1. Показать все заметки\n";
    std::cout << "2. Добавить заметку\n";
    std::cout << "3. Удалить заметку\n";
    std::cout << "4. Выход\n";
    std::cout << "Выберите действие: ";
}

int main() {

    setlocale(LC_ALL, "ru");
    std::vector<std::string> notes = loadNotes();
    int choice;

    std::cout << "Добро пожаловать в менеджер заметок!\n";

    while (true) {
        showMenu();
        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Ошибка: введите число от 1 до 4!\n";
            continue;
        }

        if (choice == 1) {
            showAllNotes(notes);
        }
        else if (choice == 2) {
            addNote(notes);
        }
        else if (choice == 3) {
            deleteNote(notes);
        }
        else if (choice == 4) {
            std::cout << "До свидания!\n";
            break;
        }
        else {
            std::cout << "Неверный выбор. Попробуйте снова.\n";
        }
    }

    return 0;
}