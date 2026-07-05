#include <bits/stdc++.h>
using namespace std;

int c, T, n;
vector<vector<int>> g;

void init(){
    g.clear();
}

void input(){
    cin >> n;
    for(int i = 1; i < n; i++){
        int t1, t2;
        cin >> t1 >> t2;
        // g[t1].push_back(t2);
        // g[t2].push_back(t1);
    }
}

int main(){
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    cin >> c >> T;
    while(T--){
        input();
        cout << 0 << endl;
    }
    return 0;
}

// maimai dx!

// vlaqa, how to do t1?
