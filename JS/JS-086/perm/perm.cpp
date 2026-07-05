#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
using LL = long long;
const int N = 3e4 + 5;
int cc, tt;
void init(int c, int t) {
    cc = c, tt = t;
    return;
}
std::vector<int> perm(int n) {
    vector<int>p(n, -1), pos(n, -1);
    for(int i = 0, lst = n; i < n - 1; i++){
        int x = query(i + 1, n - 1);
        if(x < lst){
            p[i] = x;
            pos[x] = i;
        }
        lst = x;
        if(pos[0] != -1) break;
    }
    for(int i = n - 1, lst = n; i > pos[0]; i--){
        int x = query(0, i - 1);
        if(x < lst){
            p[i] = x;
            pos[x] = i;
        }
        lst = x;
    }
    queue<int>q;
    for(int i = 0, l = pos[0], r = pos[0]; i < n; i++){
        if(pos[i] != -1){
            if(pos[i] < l){
                for(int j = pos[i] + 1; j < l; j++) q.push(j);
                l = pos[i];
            }
            else{
                for(int j = r + 1; j < pos[i]; j++) q.push(j);
                r = pos[i];
            }
        }
        else{
            p[q.front()] = i;
            q.pop();
        }
    }
    //cout << "P : ";
    //for(auto x : p) cout << x << ' ';
    //cout << endl;

    return p;
}
