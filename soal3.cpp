#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <string>
#include <iomanip>

using namespace std;

struct Process {
    string name;
    int at = 0;
    int bt = 0;
    int remaining = 0;
    int qlevel = 2;   // 1 = RR, 2 = FCFS
    int ct = 0, tat = 0, wt = 0;
    int rt = -1;      // response time (initialized)
    bool started = false;
};

int main() {
    int n;
    cout << "Masukkan jumlah proses: ";
    if (!(cin >> n) || n <= 0) {
        cout << "Input jumlah proses tidak valid.\n";
        return 0;
    }

    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        cout << "\nProses " << i + 1 << endl;
        cout << "Nama proses: ";
        cin >> p[i].name;
        cout << "Arrival Time: ";
        cin >> p[i].at;
        cout << "Burst Time: ";
        cin >> p[i].bt;
        cout << "Queue (1 = RR, 2 = FCFS): ";
        cin >> p[i].qlevel;
        if (p[i].qlevel != 1 && p[i].qlevel != 2) p[i].qlevel = 2;
        p[i].remaining = p[i].bt;
        p[i].rt = -1;
        p[i].started = false;
    }

    // sort by arrival time
    sort(p.begin(), p.end(), [](const Process &a, const Process &b) {
        if (a.at != b.at) return a.at < b.at;
        // jika at sama, biarkan queue 1 lebih dulu masuk
        return a.qlevel < b.qlevel;
    });

    queue<int> Q1, Q2;
    vector<bool> added(n, false);

    int time = 0, completed = 0;
    const int quantum = 2;
    vector<string> gantt;   // nama proses per satuan waktu
    vector<int> ganttQ;     // level queue per satuan waktu (0 idle)

    // mulai simulasi
    while (completed < n) {
        // masukkan proses yg AT <= time ke antrian (yang belum ditambahkan)
        for (int i = 0; i < n; ++i) {
            if (!added[i] && p[i].at <= time) {
                if (p[i].qlevel == 1) Q1.push(i);
                else Q2.push(i);
                added[i] = true;
            }
        }

        int idx = -1;
        int qLev = 0;

        // pilih queue 1 dulu
        if (!Q1.empty()) {
            idx = Q1.front(); Q1.pop();
            qLev = 1;
        } else if (!Q2.empty()) {
            idx = Q2.front(); Q2.pop();
            qLev = 2;
        } else {
            // tidak ada proses siap → idle
            gantt.push_back("idle");
            ganttQ.push_back(0);
            time++;
            continue;
        }

        // jika pertama kali dijalankan -> hitung RT
        if (!p[idx].started) {
            p[idx].rt = time - p[idx].at;
            p[idx].started = true;
        }

        // lama eksekusi: quantum untuk RR, seluruh remaining untuk FCFS
        int slice = (qLev == 1) ? min(quantum, p[idx].remaining) : p[idx].remaining;

        for (int t = 0; t < slice; ++t) {
            // jalankan satu satuan waktu
            gantt.push_back(p[idx].name);
            ganttQ.push_back(qLev);

            time++;
            p[idx].remaining--;

            // cek proses baru datang pada waktu sekarang -> masukkan ke queue
            for (int j = 0; j < n; ++j) {
                if (!added[j] && p[j].at <= time) {
                    if (p[j].qlevel == 1) Q1.push(j);
                    else Q2.push(j);
                    added[j] = true;
                }
            }

            // jika selesai lebih awal, hentikan slice
            if (p[idx].remaining == 0) break;
        }

        // jika selesai, isi CT/TAT/WT
        if (p[idx].remaining == 0) {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt  = p[idx].tat - p[idx].bt;
            completed++;
        } else {
            // belum selesai -> masukkan kembali di akhir queue yang sama
            if (p[idx].qlevel == 1) Q1.push(idx);
            else Q2.push(idx);
        }
    }

    // OUTPUT GANTT
    cout << "\n=== GANTT CHART (time slots) ===\n";
    for (size_t i = 0; i < gantt.size(); ++i) {
        cout << setw(6) << left << gantt[i] << "(Q" << ganttQ[i] << ") ";
    }
    cout << "\n\n";

    // OUTPUT TABEL PROSES
    cout << left << setw(8) << "Name" << setw(6) << "AT" << setw(6) << "BT"
         << setw(6) << "Q" << setw(6) << "CT" << setw(6) << "TAT"
         << setw(6) << "WT" << setw(6) << "RT" << "\n";

    for (auto &pr : p) {
        cout << left << setw(8) << pr.name
             << setw(6) << pr.at
             << setw(6) << pr.bt
             << setw(6) << pr.qlevel
             << setw(6) << pr.ct
             << setw(6) << pr.tat
             << setw(6) << pr.wt
             << setw(6) << pr.rt
             << "\n";
    }

    return 0;
}