#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <random>

using namespace std;

// ---------- Simulation Parameters ----------
const int N = 100;          // Grid size (100 x 100)
const double dx = 1.0;
const double dt = 0.05;

const int STEPS = 3000;
const int COOLING = 800;    // Friction applied for first 800 steps
const double eta0 = 1.0;

// ---------- Field Arrays ----------
vector<vector<double>> phi(N, vector<double>(N));
vector<vector<double>> vel(N, vector<double>(N));
vector<vector<double>> lap(N, vector<double>(N));

// ---------- Laplacian ----------
double laplacian(int i, int j)
{
    int ip = (i + 1) % N;
    int im = (i - 1 + N) % N;
    int jp = (j + 1) % N;
    int jm = (j - 1 + N) % N;

    return (phi[ip][j] + phi[im][j] +
            phi[i][jp] + phi[i][jm] -
            4.0 * phi[i][j]) / (dx * dx);
}

// ---------- Measure Domain Wall Length ----------
double domainWallLength()
{
    double length = 0.0;

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            int ip = (i + 1) % N;
            int jp = (j + 1) % N;

            if(phi[i][j] * phi[ip][j] < 0)
                length += dx;

            if(phi[i][j] * phi[i][jp] < 0)
                length += dx;
        }
    }

    return length;
}

// ---------- Main ----------
int main()
{
    // Random initial field
    mt19937 rng(42);
    uniform_real_distribution<double> dist(-0.2, 0.2);

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            phi[i][j] = dist(rng);
            vel[i][j] = 0.0;
        }
    }

    // Output file for wall length
    ofstream fout("wall_length.csv");
    fout << "time,length\n";

    // ---------- Time Evolution ----------
    for(int step = 0; step < STEPS; step++)
    {
        double eta = (step < COOLING) ? eta0 : 0.0;

        // Compute Laplacian
        for(int i = 0; i < N; i++)
        {
            for(int j = 0; j < N; j++)
            {
                lap[i][j] = laplacian(i, j);
            }
        }

        // Update field
        for(int i = 0; i < N; i++)
        {
            for(int j = 0; j < N; j++)
            {
                double force =
                    lap[i][j]
                    + phi[i][j]
                    - pow(phi[i][j], 3);

                vel[i][j] += dt * (force - eta * vel[i][j]);
                phi[i][j] += dt * vel[i][j];
            }
        }

        // Measure wall length
        double L = domainWallLength();

        // Save to CSV
        fout << step * dt << "," << L << "\n";

        // Display every 100 steps
        if(step % 100 == 0)
        {
            cout << "Step " << step
                 << "   Wall Length = "
                 << L << endl;
        }
    }

    // Close wall-length file
    fout.close();

    // ---------- Save Final Field ----------
    ofstream field("field.csv");

    for(int i = 0; i < N; i++)
    {
        for(int j = 0; j < N; j++)
        {
            field << phi[i][j];

            if(j != N - 1)
                field << ",";
        }
        field << "\n";
    }

    field.close();

    cout << "\nSimulation finished successfully!" << endl;
    cout << "Generated files:" << endl;
    cout << "  - wall_length.csv" << endl;
    cout << "  - field.csv" << endl;

    return 0;
}