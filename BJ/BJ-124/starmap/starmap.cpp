#include "starmap.h"
#include <vector>
using namespace std;
const int N = 505;
int d[N];
void init(int c , int t){
    return;
}
void starmap(int n , int m  , int k , int p , vector <int> u , vector <int> v){
    for (int i = 0;i < n;i++) d[i] = 0;
    for (int i = 0;i < m;i++){
        ++d[u[i]] , ++d[v[i]];
    }
    if (k % 4 == 2){
        report(n * (n - 1) / 2);
    }
    else if (k % 4 == 0){
        if (m % 2 == (n * (n - 1) / 2) % 2) report(n * (n - 1) / 2);
        else report(n * (n - 1) / 2 - 1);
    }
    else{
        int sum = 0;
        for (int i = 0;i < n;i++){
            if (d[i] % 2 == (n - 1) % 2) sum += n - 1;
            else sum += n - 2;
        }
        sum /= 2;
        if (k % 4 == 3) report(sum);
        else{
            if (sum % 2 == m % 2) report(sum);
            else report(sum - 1);
        }
    }
}