#include <bits/stdc++.h>
using namespace std;
int main(){
    freopen("recollector.in", "w", stdout);
    ios::sync_with_stdio(0), cin.tie(0), cout.tie(0);
    int t = 5;
    cout << 8 << " " << t << endl;
    while (t--){
        int n = 500;
        cout << n << endl;
        for (int i = 1; i < n; ++i)cout << 1 << " " << i + 1 << "\n";
    }

    return 0;
}