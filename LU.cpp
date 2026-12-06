#include <iostream>
#include <cstring>
#include <cmath>
#include <iomanip>

using namespace std;

const double EPSILON = 1e-10;

bool isZero(double value) {
    return fabs(value) < EPSILON;
}

double A[300][300];
double original_A[300][300];
double P[300][300];
double L[300][300];
double U[300][300];
double b[300];
double original_b[300];
double x[300];

double temp[300];

int main(){
/**************************************************************************
    * 入力
**************************************************************************/
    int n;
    cin >> n;
    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            cin >> A[i][j];
            original_A[i][j] = A[i][j];
        }
    }

    for(int i = 0; i < n; i++){
        cin >> b[i];
        original_b[i] = b[i];
        P[i][i] = 1;
    }

/**************************************************************************
    * LU分解
**************************************************************************/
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
        
        if(isZero(pivot)){
            cerr << "Error: Pivot is too small at offset " << offset << endl;
            return 1;
        }
        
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

/**************************************************************************
    * L * y = P * b を解く
**************************************************************************/
    for(int i = 0; i < n; i++){
        double prod = 0.0;
        for(int j = 0; j < n; j++){
            prod += P[i][j] * b[j];
        }
        temp[i] = prod;
    } // temp <- P*b

    memcpy(b, temp, sizeof(double) * n); // b <- P * b

    for(int i = 0; i < n; i++){
        for(int j = 0; j < i; j++){
            b[i] -= L[i][j] * x[j];
        }
        x[i] = b[i];
    } // x <- U*x

    memcpy(b, x, sizeof(double) * n); // b <- U*x
    memset(x, 0, sizeof(double) * n);

/**************************************************************************
    * U * x = y を解く
**************************************************************************/
    for(int i = n - 1; i >= 0; i--){
        for(int j = n - 1; j > i; j--){
            b[i] -= U[i][j] * x[j];
        }

        if(isZero(U[i][i])){
            cerr << "Error: Diagonal element is too small at row " << i << endl;
            return 1;
        }
        x[i] = b[i] / U[i][i];
    }

/**************************************************************************
    * 解出力
**************************************************************************/

    for(int i = 0; i < n; i++){
        cout << setw(23) << setprecision(17) << defaultfloat << x[i];
    }
    cout << endl;

/**************************************************************************
    * 残差計算
**************************************************************************/
    double r = 0.0;

    for(int i = 0; i < n; i++){
        double prod = 0.0;
        for(int j = 0; j < n; j++){
            prod += original_A[i][j] * x[j]; // prod <- b(alter)
        }
        r += pow(prod - original_b[i], 2); // temp <- residual
    }

    r = sqrt(r);

/**************************************************************************
     * 残差出力
**************************************************************************/
    cout << scientific << setprecision(4) << setw(10) << r << endl;
}

