#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    string name;
    int at, bt;
    int rt;          // remaining time
    int pr;          // current priority
    int original_pr; // priority awal
    int ct, tat, wt, rt_time;
    bool started = false;
    int waitCounter = 0; // hitung aging
};

int main() {
    int n;
    cout << "Masukkan jumlah proses: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        cout << "Nama proses: ";
        cin >> p[i].name;
        cout << "Arrival Time: ";
        cin >> p[i].at;
        cout << "Burst Time: ";
        cin >> p[i].bt;
        cout << "Priority (semakin kecil semakin tinggi): ";
        cin >> p[i].pr;

        p[i].rt = p[i].bt;
        p[i].original_pr = p[i].pr;
        p[i].started = false;
        p[i].waitCounter = 0;
        p[i].rt_time = -1;
    }

    int time = 0, completed = 0;
    int prev = -1;
    int priorityChangeCount = 0;
    vector<string> gantt;

    while (completed < n) {
        int idx = -1;
        int bestPr = 1e9;

        // Pilih proses dengan prioritas tertinggi (angka terkecil)
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].rt > 0) {
                if (p[i].pr < bestPr) {
                    bestPr = p[i].pr;
                    idx = i;
                }
            }
        }

        // Jika ada proses yang berjalan
        if (idx != -1) {
            // response time
            if (!p[idx].started) {
                p[idx].rt_time = time - p[idx].at;
                p[idx].started = true;
            }

            // cek preemption
            if (prev != -1 && prev != idx)
                cout << "[Preemption] " << p[prev].name << " → " << p[idx].name << endl;

            gantt.push_back(p[idx].name);
            p[idx].rt--;
            prev = idx;

            // Jika selesai
            if (p[idx].rt == 0) {
                p[idx].ct = time + 1;
                completed++;
            }

            // Aging untuk proses lain
            for (int i = 0; i < n; i++) {
                if (i != idx && p[i].rt > 0 && p[i].at <= time) {
                    p[i].waitCounter++;

                    if (p[i].waitCounter > 5) {
                        p[i].pr--; // naik prioritas
                        p[i].waitCounter = 0;
                        priorityChangeCount++;
                        cout << "[Aging] " << p[i].name
                             << " priority menjadi " << p[i].pr << endl;
                    }
                }
            }

        } else {
            gantt.push_back("-");
        }

        time++;
    }

    // Hitung TAT & WT
    for (int i = 0; i < n; i++) {
        p[i].tat = p[i].ct - p[i].at;
        p[i].wt  = p[i].tat - p[i].bt;
    }

    // ================================
    //            OUTPUT
    // ================================

    cout << "\n===== GANTT CHART =====\n";
    for (auto &g : gantt) cout << g << " ";
    cout << "\n";

    cout << "\n===== TABEL HASIL =====\n";
    cout << "P\tAT\tBT\tPrAwal\tCT\tTAT\tWT\tRT\n";
    for (auto &x : p) {
        cout << x.name << "\t"
             << x.at << "\t"
             << x.bt << "\t"
             << x.original_pr << "\t"
             << x.ct << "\t"
             << x.tat << "\t"
             << x.wt << "\t"
             << x.rt_time << "\n";
    }

    cout << "\nJumlah perubahan priority karena aging: "
         << priorityChangeCount << endl;

    return 0;
}