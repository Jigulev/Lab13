// Lab13.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>

using namespace std;

const float EPS = 1e-6f;


int toRowEchelon(float** A, int m, int n)
{
    int rank = 0;

    for (int i = 0; i < n && rank < m; i++)
    {
        // Выбор ведущего элемента
        int pivotRow = rank;
        for (int j = rank + 1; j < m; j++)
        {
            if ((fabs(A[j][i])) > fabs(A[pivotRow][i]))
            {
                pivotRow = j;
            }
        }

        if (fabs(A[pivotRow][i]) < EPS)
        {
            continue; // Пропуск столбца, если ведущий элемент близок к нулю
        }

        // Элементарное преобразование: перестановка строк
        if (pivotRow != rank)
        {
            for (int j = i; j <= n; j++)
            {
                float tmp = A[rank][j];
                A[rank][j] = A[pivotRow][j];
                A[pivotRow][j] = tmp;
            }
        }

        // Элементарное преобразование: вычитание строк
        for (int k = rank + 1; k < m; k++)
        {
            float coeff = A[k][i] / A[rank][i];
            for (int j = i; j <= n; j++)
            {
                A[k][j] -= coeff * A[rank][j];
            }
        }

        rank++;
    }

    return rank;
}

int solve(int n, float** A, float* X)
{
    float c, z;
    int i, j, k, v;

    for (i = 0; i < n - 1; i++)
    {
        v = i;
        for (j = i + 1; j < n; j++)
        {
            if (fabs(A[j][i]) > fabs(A[v][i])) v = j;
        }

        if (fabs(A[v][i]) < EPS) return 0;

        if (v != i)
        {
            for (j = i; j <= n; j++)
            {
                z = A[i][j];
                A[i][j] = A[v][j];
                A[v][j] = z;
            }
        }

        for (k = i + 1; k < n; k++)
        {
            c = A[k][i] / A[i][i];
            for (j = i; j <= n; j++)
            {
                A[k][j] -= c * A[i][j];
            }
        }
    }

    for (i = n - 1; i >= 0; i--)
    {
        if (fabs(A[i][i]) < EPS) return 0;
        for (k = 0; k < i; k++)
        {
            c = A[k][i] / A[i][i];
            A[k][n] -= c * A[i][n];
        }
    }

    for (i = 0; i < n; i++)
    {
        X[i] = A[i][n] / A[i][i];
    }

    return 1;
}

int main()
{
    setlocale(LC_ALL, "Rus");
    ifstream fin("input.txt");

    if (!fin)
    {
        cout << "Не удалось открыть файл input.txt\n";
        return 1;
    }

    ofstream fout1("output_step.txt");
    ofstream fout2("output_solution.txt");

    int m, n;
    fin >> m >> n;

    float** A = new float* [m];
    for (int i = 0; i < m; i++)
    {
        A[i] = new float[n + 1];
        for (int j = 0; j <= n; j++)
        {
            fin >> A[i][j];
        }
    }
    fin.close();

    float** A_copy = new float* [m];
    for (int i = 0; i < m; i++)
    {
        A_copy[i] = new float[n + 1];
        for (int j = 0; j <= n; j++)
        {
            A_copy[i][j] = A[i][j];
        }
    }

    fout1 << "Исходная расширенная матрица:\n";
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j <= n; j++)
        {
            fout1 << setw(10) << A_copy[i][j] << " ";
        }
        fout1 << "\n";
    }

    int rank = toRowEchelon(A_copy, m, n);
    
    fout1 << "\nСтупенчатый вид (прямой ход Гаусса-Жордана): \n";
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j <= n; j++)
        {
            if (fabs(A_copy[i][j]) < EPS) fout1 << setw(10) << "0";
            else fout1 << setw(10) << A_copy[i][j];
            fout1 << " ";
        }
        fout1 << "\n";
    }
    fout1 << "\nРанг матрицы = " << rank << endl;

    for (int i = 0; i < m; i++) delete[] A_copy[i];
    delete[] A_copy;

    fout1.close();

    if (m == n)
    {
        float** A_copy = new float* [n];
        for (int i = 0; i < n; i++)
        {
            A_copy[i] = new float[n + 1];
            for (int j = 0; j <= n; j++)
            {
                A_copy[i][j] = A[i][j];
            }
        }

        float* X = new float[n];

        if (solve(n, A_copy, X))
        {
            fout2 << "Система имеет единственное решения:\n";
            for (int i = 0; i < n; i++)
            {
                fout2 << "x" << i + 1 << " = " << fixed << setprecision(6) << X[i] << "\n";
            }
        }
        else
        {
            fout2 << "Система не имеет единственного решение\n";
        }
        delete[] X;
        for (int i = 0; i < n; i++) delete[] A_copy[i];
        delete[] A_copy;
    }

    else
    {
        fout2 << "Система не квадратная, единственного решения быть не может\n";
    }
    fout2.close();

    for (int i = 0; i < m; i++) delete[] A[i];
    delete[] A;

    cout << "Результаты записаны в output_step.txt и output_solution.txt\n";

    return 0;
}

