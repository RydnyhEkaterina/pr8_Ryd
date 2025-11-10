#include <iostream>
#include <Windows.h>
#include <ctime>

using namespace std;

const int track_length = 50;
const int num_turtle = 3;

volatile bool winner_found = false;
volatile int winner_id = -1;
int turtle_positions[num_turtle] = { 0 };
bool turtle_finished[num_turtle] = { false };

DWORD WINAPI Turtle(LPVOID id_ptr)
{
    int id = (int)(intptr_t)id_ptr;

    srand(GetTickCount() + id * 1000 + GetCurrentThreadId());

    while (turtle_positions[id] < track_length)
    {
        int step = rand() % 3;
        turtle_positions[id] += step;

        if (turtle_positions[id] > track_length)
        {
            turtle_positions[id] = track_length;
        }

        if (turtle_positions[id] == track_length && !winner_found)
        {
            winner_found = true;
            winner_id = id;
            cout << "Черепашка " << (id + 1) << " победила!" << endl;
        }

        Sleep((rand() % 2 + 1) * 1000);
    }

    turtle_finished[id] = true;
    return 0;
}

int main()
{
    setlocale(0, "rus");
    srand(time(NULL));

    HANDLE hThreads[num_turtle];

    for (int i = 0; i < num_turtle; i++)
    {
        hThreads[i] = CreateThread(NULL, 0, Turtle, (void*)(intptr_t)(i), 0, NULL);
    }

    bool all_finished = false;
    while (!all_finished)
    {
        system("cls");
        all_finished = true;

        for (int i = 0; i < num_turtle; ++i) {
            cout << "Черепашка " << (i + 1) << ": ";
            for (int pos = 0; pos < turtle_positions[i]; ++pos) {
                cout << '_';
            }
            cout << '*';
            for (int pos = turtle_positions[i] + 1; pos <= track_length; ++pos) {
                cout << '_';
            }

            if (turtle_positions[i] == track_length) {
                if (i == winner_id) {
                    cout << " ПОБЕДИТЕЛЬ!";
                }
                else {
                    cout << " ФИНИШ!";
                }
            }
            cout << "\n" << endl;
        }

        for (int i = 0; i < num_turtle; i++) {
            if (turtle_positions[i] < track_length) {
                all_finished = false;
                break;
            }
        }

        Sleep(100);
    }

    WaitForMultipleObjects(num_turtle, hThreads, TRUE, INFINITE);

    for (int i = 0; i < num_turtle; i++)
    {
        CloseHandle(hThreads[i]);
    }

    cout << "Все черепашки финишировали!" << endl;
    return 0;
}