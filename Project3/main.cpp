#include <iostream>
#include <string>
#include <windows.h> // для української мови в консолі

using namespace std;

enum Genre { SciFi, Drama, Comedy, Animation };

struct Session {
    string title;
    Genre genre;
    int time;
    int freeSeats;
};

// а) Видалення зайвих пробілів на початку/кінці і перша велика літера
void normalizeTitle(string& title) {
    // Видаляємо пробіли на початку
    while (title.size() > 0 && title[0] == ' ') {
        title.erase(0, 1);
    }
    // Видаляємо пробіли в кінці
    while (title.size() > 0 && title[title.size() - 1] == ' ') {
        title.erase(title.size() - 1, 1);
    }
    // Робимо першу літеру великою
    if (title.size() > 0) {
        title[0] = toupper(title[0]);
    }
}

// б) Пошук сеансу потрібного жанру з найбільшою кількістю місць
void findBestSession(Session* arr, int n, Genre g) {
    int maxSeats = -1;
    int index = -1;

    for (int i = 0; i < n; i++) {
        if (arr[i].genre == g && arr[i].freeSeats > maxSeats) {
            maxSeats = arr[i].freeSeats;
            index = i;
        }
    }

    if (index != -1) {
        cout << "Найкращий сеанс: " << arr[index].title << " (" << maxSeats << " місць)" << endl;
    }
    else {
        cout << "Такого жанру немає" << endl;
    }
}


void calcStats(Session* arr, int n) {
    int sumSeats = 0;
    double sumTime = 0;

    for (int i = 0; i < n; i++) {
        sumSeats += arr[i].freeSeats;
        sumTime += arr[i].time;
    }

    cout << "Всього місць: " << sumSeats << endl;
    cout << "Середня тривалість: " << sumTime / n << " хв" << endl;
}

int main() {
    
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n = 3;
    Session* arr = new Session[n];

    arr[0] = { "  terminator  ", Drama, 160, 40 };
    arr[1] = { " avatar ", SciFi, 190, 55 };
    arr[2] = { "shrek   ", Animation, 90, 25 };

    
    cout << "Список фільмів:" << endl;
    for (int i = 0; i < n; i++) {
        normalizeTitle(arr[i].title);
        cout << "- " << arr[i].title << endl;
    }

    
    cout << endl;
    findBestSession(arr, n, SciFi);

  
    cout << endl;
    calcStats(arr, n);

    delete[] arr;
    return 0;
}