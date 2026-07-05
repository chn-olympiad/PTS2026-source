#include <bits/stdc++.h>
using namespace std;
mt19937 mt(time(0));
int main(){
    freopen("perm7.in", "w", stdout);
    int c = 13, t = 10;
    cout << c << " " << t << endl;
    while (t--){
        int n = 300;
        cout << n << endl;
        vector<int> v(n);
        iota(v.begin(), v.end(), 0);
        shuffle(v.begin(), v.end(), mt);
        for (int i = 0; i < n; ++i)cout << v[i] << " ";
        cout << endl;
    }
    return 0;
}