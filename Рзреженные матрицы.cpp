/*Дана разреженная матрица (CCS) и число b.
Матрица просматривается слева на право, и сверху вниз.
На места ненулевых элементов матрицы вначале поместить все
её ненулевые элементы большие b, а затем ненулевые элементы меньшие b. 
Элементы не сортировать.*/

#include <iostream>
#include <fstream>
using namespace std;
    
void CCS(int** matrix, int n,int*&A,int*&LI,int*&LJ, int&onnz) {
    LJ = new int[n + 1];
    LJ[0] = 0;
    for (int j = 0; j < n; ++j) {
        int nnz = 0;
        for (int i = 0; i < n; ++i) {
            if (matrix[i][j] != 0) {
                nnz++;
            }
           
        }
        LJ[j + 1] = LJ[j] + nnz;
        onnz =onnz+nnz;
        
    }

    LI = new int[onnz];
    A = new int[onnz];
    int k = 0;
    for (int j = 0; j < n; j++) {
        for (int i = 0; i < n; i++) {
            if (matrix[i][j] != 0) {
                A[k] = matrix[i][j];
                LI[k] = i;
                k++;
            }
        }
    }
}
void inpMatrix(int**& matrix, int& n) {
    cout << "Print size matrix: " << endl;
    cin >> n;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number: ";
        cin >> n;
    }
    if (n == 0) {
        cout << "couldn't build a matrix of size 0!" << endl;
        return;
    }
    matrix = new int* [n];
    for (int i = 0; i < n; i++) {
            matrix[i] = new int[n];
    }
    cout << "enter the matrix elements line by line:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> matrix[i][j];
            while (cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input. Please enter a number: ";
                cin >> matrix[i][j];
            }
        }
    }
}
void printMatrix(int**& matrix, int& n) {
    cout << "your matrix:" << endl;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << matrix[i][j]<<"     ";
        }
        cout << endl;
    }
}
void printCCS(int*& A, int*& LI, int*& LJ,int onnz,int n) {
    cout << "non-null elements: ";
    for (int i = 0; i < onnz;i++) {
        cout << A[i] << " ,";
    }
    cout << endl;
    cout << "the row number where the non-zero element is located: ";
    for (int i = 0; i < onnz; i++) {
        cout << LI[i] << " ,";
    }
    cout << endl;
    cout << "the location of the first non-zero element in the column: ";
    for (int i = 0; i < n+1; i++) {
        cout << LJ[i] << " ,";
    }
    cout << endl;
}

void conversion(int b, int*& A, int onnz) {
    int min = 0,index=0;
    for (int i = 0; i < onnz; i++) {
        if (A[i] < b) {
            min = A[i];
            index = i;
        }
        if (min != 0 && A[i] > b) {
            A[index] = A[i];
            A[i] = min;
            min = 0;
            i = 0;
            index = 0;
            
        }
    }
}
void Matrix(int**& matrix,int*& A,int*& LI,int*& LJ,int n){
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            matrix[i][j] = 0;
        }
    }
    
    for (int i = 0; i < n; i++) {
        for (int j = LJ[i]; j < LJ[i + 1]; j++) {
            matrix[LI[j]][i] = A[j];
        }
    }
}

int main() {
    int onnz=0,n=0, b=0;
    int** matrix = nullptr;
    int* A = nullptr, * LI = nullptr, * LJ = nullptr;
 cout << "Print 'b': ";
    cin >> b;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Please enter a number: ";
        cin >> b;
    }
    cout << "Choose input mode:" << endl;
    cout << "1 - console " << endl;
    cout << "2 - file " << endl;

    int mode = 0;
    while (mode < 1 || mode>2) {
        cout << "Your choice: ";
        cin >> mode;
        while (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Please enter a number: ";
            cin >> mode;
        }
        if (mode == 1) {


            inpMatrix(matrix, n);
            if (n == 0) { return 0; }
        }

        else if (mode == 2) {
            ifstream in("nput.txt");
            if (!in.is_open()) {
                return 0;
            }
            in >> n;
            matrix = new int* [n];
            for (int i = 0; i < n; i++) {
                matrix[i] = new int[n];
            }
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    in >> matrix[i][j];
                }
            }
            in.close();

        }
        
        printMatrix(matrix, n);
        CCS(matrix, n, A, LI, LJ, onnz);
        printCCS(A, LI, LJ, onnz, n);
        conversion(b, A, onnz);
        printCCS(A, LI, LJ, onnz, n);
        Matrix(matrix, A, LI, LJ, n);
        printMatrix(matrix, n);
        if (mode == 2) {
            cout << "the result is also written to the 'output.txt' file" << endl;
            ofstream out("output.txt");
            if (!out.is_open()) return 0;
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    out << matrix[i][j] << "     ";
                }
                out << endl;
            }
            out.close();
        }
    }
}

