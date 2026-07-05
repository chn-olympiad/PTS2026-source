#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    long long sm = 0;
    for (int n = 1; n <= 15; ++n){
        for (int s = 0; n + s <= 15; ++s){
            for (int a = 0; a <= s; ++a){
                int b = s - a;
                sm += (n + s) * n << (a + b);
            }
        }
    }
    cout << sm * 5 << endl;
    return 0;
}