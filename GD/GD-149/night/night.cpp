#include <bits/stdc++.h>
using namespace std;
int c, T, n, m;
void solve(){
    cin >> n >> m;
    map<deque<int>, int> pre;
    deque<int> a, b;
    for(int i = 1; i <= n; ++i){
        int x; cin >> x;
        a.push_back(x);
    }
    for(int i = 1; i <= m; ++i){
        int x; cin >> x;
        b.push_back(x);
    }
    queue<deque<int> > q;
    q.push(a);
    while(!q.empty()){
        deque<int> u = q.front();
        q.pop();
        if(u.size() <= m) continue;
        int x = u[0], y = u[1], s = u.back(), t = u[u.size() - 2];
        u.pop_front(), u.pop_front(), u.push_back(x ^ y);
        deque<int> j = u;
        u.push_front(y), u.push_front(x), u.pop_back();
        u.pop_back(), u.pop_back(); u.push_front(s ^ t);
        deque<int> y = u;
        if(!pre.count(x)) pre[x] = 1;
    }
}
int main(){
    cin.tie(nullptr)->sync_with_stdio(0);
    cin >> c >> T;
    return 0;
}