#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Process {
    string name;
    int at, bt;
    int remaining;
    int ct, tat, wt, rt;
    bool started = false;
};

int main() {
    int n;
    cout << "Masukkan jumlah proses: ";
    cin >> n;

    vector<Process> p(n);

    for (int i = 0; i < n; i++) {
        cout << "\nProses " << i + 1 << endl;
        cout << "Nama proses: ";
        cin >> p[i].name;
        cout << "Arrival Time: ";
        cin >> p[i].at;
        cout << "Burst Time: ";
        cin >> p[i].bt;
        p[i].remaining = p[i].bt;
        p[i].rt = -1;
    }

    int completed = 0, time = 0;
    int preemption = 0;
    vector<string> gantt;

    while (completed < n) {
        int idx = -1;
        int mn = 1e9;

        // pilih proses dengan remaining time terkecil yang sudah datang
        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && p[i].remaining > 0) {
                if (p[i].remaining < mn) {
                    mn = p[i].remaining;
                    idx = i;
                }
            }
        }

        // jika tidak ada proses yang datang → idle
        if (idx == -1) {
            gantt.push_back("idle");
            time++;
            continue;
        }

        // jika proses baru masuk dengan waktu lebih kecil → preemption
        if (!gantt.empty() && gantt.back() != p[idx].name)
            preemption++;

        gantt.push_back(p[idx].name);

        if (!p[idx].started) {
            p[idx].rt = time - p[idx].at;
            p[idx].started = true;
        }

        // eksekusi 1 satuan waktu
        p[idx].remaining--;
        time++;

        // jika selesai
        if (p[idx].remaining == 0) {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            completed++;
        }
    }

    // ==== OUTPUT ====

    cout << "\n\n=== GANTT CHART (DINAMIS) ===\n";
    for (int i = 0; i < gantt.size(); i++)
        cout << gantt[i] << " | ";
    cout << "\n";

    cout << "\n=== HASIL PERHITUNGAN ===\n";
    cout << "Nama\tAT\tBT\tCT\tTAT\tWT\tRT\n";
    for (auto &x : p) {
        cout << x.name << "\t"
             << x.at << "\t"
             << x.bt << "\t"
             << x.ct << "\t"
             << x.tat << "\t"
             << x.wt << "\t"
             << x.rt << "\n";
    }

    cout << "\nJumlah preemption: " << preemption-1 << endl;

    return 0;
}