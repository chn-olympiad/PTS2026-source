#include <bits/stdc++.h>
using namespace std;
int main(){
    int n = 6;
    int a[10];
    iota(a, a + n, 0);
    map<vector<int>, vector<vector<int> > > Mp;
    do {
        auto mex = [&](vector<int> v){
            for (int i = 0; ; ++i)
                if (find(v.begin(), v.end(), i) == v.end())return i;
        };
        vector<int> tp;
        for (int l = 0; l < n; ++l)
            for (int r = l; r < n; ++r)
                tp.emplace_back(mex({a + l, a + r + 1}));
        Mp[tp].emplace_back(a, a + n);
    } while (next_permutation(a, a + n));
    for (auto [_, s] : Mp){
        for (auto a : s){
            for (int i : a)cout << i;
            cout << " ";
        } cout << endl;
    }
    return 0;
}