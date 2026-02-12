#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Movie{
    string title;
    int year;
    string genre;
};

void showMenu(){
    cout << "\nБиблиотека фильмов"<< endl;
    cout << "1-Добавить фильм"<< endl;
    cout << "2-Показать все фильмы"<< endl;
    cout << "3-Найти фильм по названию"<< endl;
    cout << "4-Удалить фильм"<< endl;
    cout << "5-Выйти из программы"<< endl;
    cout << "Выберите действие (1-5):";
}

void addMovie(vector<Movie>& library){
    Movie newMovie;
    string input;

    cout << "\nДобавление фильма"<< endl;

    cout << "Введите название фильма:";
    getline(cin, newMovie.title);

    while (true){
        cout << "Введите год выпуска:";
        getline(cin, input);

        try{
            newMovie.year = stoi(input);
            break;
        } catch (...){
            cout << "Неверно, введите число еще раз"<< endl;
        }
    }

    cout << "Введите жанр:";
    getline(cin, newMovie.genre);

    library.push_back(newMovie);

    cout << "\nДобавлен новый фильм"<< endl;
}

void showAllMovies(const vector<Movie>& library){
    cout << "\nСписок фильмов:"<< endl;

    if (library.empty()){
        cout << "В библиотеке нет фильмов, добавьте фильм" << endl;
        return;
    }

    for (int i = 0; i < library.size(); i++){
        cout << "\nФильм " << i + 1 << endl;
        cout << "Название: " << library[i].title << endl;
        cout << "Год: " << library[i].year << endl;
        cout << "Жанр: " << library[i].genre << endl;
    }
}

void findMovie(const vector<Movie>& library){
    string searchTitle;

    cout << "\nПоиск"<< endl;
    cout << "Введите название фильма для поиска:";
    getline(cin, searchTitle);

    bool found = false;

    for (int i = 0; i < library.size(); i++){
        if (library[i].title == searchTitle){
            cout << "\nФильм найден"<< endl;
            cout << "Название: " << library[i].title << endl;
            cout << "Год: " << library[i].year << endl;
            cout << "Жанр: " << library[i].genre << endl;
            found = true;
            break;
        }
    }

    if (!found){
        cout << "\nФильм c таким названием не найден"<< endl;
    }
}

void deleteMovie(vector<Movie>& library){
    if (library.empty()) {
        cout << "\nНечего удалять"<< endl;
        return;
    }

    cout << "\nУдаление фильма"<< endl;

    for (int i = 0; i < library.size(); i++) {
        cout << i+1 << ". " << library[i].title 
             << " (" << library[i].year << ")"<< endl;
    }

    string input;
    int choice;

    while (true){
        cout << "\nВведите номер фильма для удаления:";
        getline(cin, input);

        try{
            choice = stoi(input);
            break;
        } 
        catch (...){
            cout << "Неверно, введите число еще раз"<< endl;
        }
    }

    if (choice >= 1 && choice <= library.size()){
        cout << "Удаляем фильм " 
             << library[choice-1].title<< endl;

        library.erase(library.begin() + choice - 1);

        cout << "Фильм успешно удалён"<< endl;
    } 
    else{
        cout << "Неверный номер фильма"<< endl;
    }
}

int main() {
    vector<Movie> library;
    bool running = true;

    cout << "Добро пожаловать в Библиотеку Фильмов"<< endl;

    while (running){
        showMenu();

        string input;
        getline(cin, input);

        int choice;

        try{
            choice = stoi(input);
        } 
        catch (...){
            cout << "Неверно, введите цифру еще раз"<< endl;
            continue;
        }

        switch (choice){
            case 1:
                addMovie(library);
                break;
            case 2:
                showAllMovies(library);
                break;
            case 3:
                findMovie(library);
                break;
            case 4:
                deleteMovie(library);
                break;
            case 5:
                cout << "\nДо свидания"<< endl;
                running = false;
                break;
            default:
                cout << "\nВыберите число от 1 до 5"<< endl;
        }
    }

    return 0;
}