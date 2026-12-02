#include <iostream>
#include <cstring>
#include <cmath>

using namespace std;

double A[300][300];
double P[300][300];
double L[300][300];
double U[300][300];
double b[300];

double temp[300];

int main(){
    int n;
    cin >> n;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> A[i][j];
        }
    }

    for(int i = 0; i < n; i++){
        cin >> b[i];
        P[i][i] = 1;
    }

    for(int offset = 0; offset < n; offset++){
        double max = A[offset][offset];
        int max_pos = offset;
        for(int i = offset + 1; i < n; i++){
            if(fabs(max) < fabs(A[i][offset])){
                max = A[i][offset];
                max_pos = i;
            }
        }
        if(offset != max_pos){
            memcpy(temp, P[offset], sizeof(double) * n);
            memcpy(P[offset], P[max_pos], sizeof(double) * n);
            memcpy(P[max_pos], temp, sizeof(double) * n);
            memcpy(temp, A[offset], sizeof(double) * n);
            memcpy(A[offset], A[max_pos], sizeof(double) * n);
            memcpy(A[max_pos], temp, sizeof(double) * n);
            memcpy(temp, L[offset], sizeof(double) * n);
            memcpy(L[offset], L[max_pos], sizeof(double) * n);
            memcpy(L[max_pos], temp, sizeof(double) * n);
        }
        
        double pivot = A[offset][offset]; // max
        
        for(int i = offset; i < n; i++){
            L[i][offset] = A[i][offset] / pivot;
            U[offset][i] = A[offset][i];
        }

        for(int i = offset; i < n; i++){
            for(int j = offset; j < n; j++){
                A[i][j] -= L[i][offset] * U[offset][j];
            }
        }
    }

    cout << "L:\n";
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << L[i][j] << " ";
        }
        cout << endl;
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << U[i][j] << " ";
        }
        cout << endl;
    }
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cout << P[i][j] << " ";
        }
        cout << endl;
    }
}

