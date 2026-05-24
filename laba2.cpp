#include <iostream>
#include <vector>
#include <thread>
#include <random>
#include <fstream>
#include <chrono>

using namespace std;

struct Worker
{
    long long points;
    long long nins;

    Worker(long long p) : points(p), nins(0) {}

    void operator()()
    {
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<double> dist(0.0, 1.0);

        long long local = 0;

        for (long long i = 0; i < points; i++)
        {
            double x = dist(gen);
            double y = dist(gen);

            if (x * x + y * y <= 1.0)
                local++;
        }

        nins = local;
    }
};

int main()
{
    vector<long long> nValues = {
        1000000LL,
        10000000LL,
        100000000LL,
        1000000000LL,
        10000000000LL,
        100000000000LL
    };

    vector<int> mValues = { 1, 2, 4, 8, 16, 32, 64, 128 };

    system("mkdir results");

    ofstream file("results/pi_monte_carlo_parallel_results.csv");

    file << "N\\M";
    for (int m : mValues)
        file << "," << m;
    file << "\n";

    for (auto n : nValues)
    {
        cout << "N = " << n << endl;
        file << n;

        for (auto m : mValues)
        {
            auto start = chrono::high_resolution_clock::now();

            long long batch = n / m;
            long long rem = n % m;

            vector<thread> threads;
            vector<Worker> workers;

            for (int i = 0; i < m; i++)
            {
                long long pts = batch + (i == m - 1 ? rem : 0);
                workers.emplace_back(pts);
            }

            for (int i = 0; i < m; i++)
                threads.emplace_back(ref(workers[i]));

            for (auto& t : threads)
                t.join();

            long long total = 0;
            for (auto& w : workers)
                total += w.nins;

            double pi = 4.0 * total / n;

            auto end = chrono::high_resolution_clock::now();
            double time_sec = chrono::duration<double>(end - start).count();

            file << "," << time_sec;
            cout << "  M = " << m << " | time = " << time_sec << endl;
        }

        file << "\n";
        file.flush();
    }

    cout << "done" << endl;

    return 0;
}
