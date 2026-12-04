#include <iostream>
#include <string>

using namespace std;

enum Genre { SciFi, Drama, Comedy, Animation };

struct Session {
    string title;
    Genre genre;
    int duration;
    int freeSeats;
};


void normalizeTitle(string& title) {
    while (title.size() > 0 && title[0] == ' ') {
        title.erase(0, 1);
    }
    while (title.size() > 0 && title[title.size() - 1] == ' ') {
        title.erase(title.size() - 1, 1);
    }
    if (title.size() > 0 && title[0] >= 'a' && title[0] <= 'z') {
        title[0] = title[0] - 32;
    }
}


int findBestSession(Session* arr, int n, Genre g) {
    int maxSeats = -1;
    int bestIndex = -1;

    for (int i = 0; i < n; i++) {
        if (arr[i].genre == g && arr[i].freeSeats > maxSeats) {
            maxSeats = arr[i].freeSeats;
            bestIndex = i;
        }
    }
    return bestIndex;
}


void calcStats(Session* arr, int n, int& sumSeats, double& avgTime) {
    sumSeats = 0;
    double totalTime = 0;

    for (int i = 0; i < n; i++) {
        sumSeats += arr[i].freeSeats;
        totalTime += arr[i].duration;
    }
    avgTime = totalTime / n;
}

int main() {
    int n = 3;
    Session* arr = new Session[n];

    arr[0] = { "  terminator  ", Drama, 160, 40 };
    arr[1] = { " avatar ", SciFi, 190, 55 };
    arr[2] = { "shrek   ", Animation, 90, 25 };

   
    for (int i = 0; i < n; i++) {
        normalizeTitle(arr[i].title);
        cout << arr[i].title << endl;
    }

    int idx = findBestSession(arr, n, SciFi);
    if (idx != -1) {
        cout << "Best SciFi: " << arr[idx].title << " (" << arr[idx].freeSeats << ")" << endl;
    }

   
    int totalSeats;
    double averageTime;
    calcStats(arr, n, totalSeats, averageTime);
    cout << "Total seats: " << totalSeats << endl;
    cout << "Average duration: " << averageTime << endl;

    delete[] arr;
    return 0;
}
