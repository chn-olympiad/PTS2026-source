#include "perm.h"
#include <bits/stdc++.h>
using namespace std;
int ans[30005];
int vis[30005];
struct node{
    int max_pos;
    int pos[105],imp[105];
}s[105];
int flag;
void init(int c, int t) {
    return;
}
void solve(int now,int n){
    if(flag) return;
    if(now == n){
        flag = 1;
        return;
    }
    for(int i = 0;i < n;i++){
        if(vis[i] || s[i].imp[now] || s[i].pos[now] != s[i].max_pos || s[i].imp[now]) continue;
        vis[i] = 1;
        ans[now] = i;
        solve(now + 1,n);
        if(flag) return;
        vis[i] = 0;
    }
}
std::vector<int> perm(int n) {
    for(int i = 0;i < n;i++){
        vis[i] = 0;
        s[i].max_pos = 0;
        for(int j = 0;j < n;j++) s[i].pos[j] = s[i].imp[j] = 0;
    }
    for(int i = 0;i < n;i++){
        for(int j = i;j < n;j++){
            int u = query(i,j);
            for(int k = 0;k < u;k++){
                s[k].pos[i]++;
                s[k].pos[j + 1]--;
            }
            s[u].imp[i]++;
            s[u].imp[j + 1]--;
        }
    }
    for(int i = 0;i < n;i++){
        s[i].max_pos = s[i].pos[0];
        for(int j = 1;j < n;j++){
            s[i].pos[j] += s[i].pos[j - 1];
            s[i].imp[j] += s[i].imp[j - 1];
            s[i].max_pos = max(s[i].max_pos,s[i].pos[j]);
        }
    }
    flag = 0;
    solve(0,n);
    vector <int> ret;
    for(int i = 0;i < n;i++){
        ret.push_back(ans[i]);
        //cout << ans[i] << " ";
    }
    //cout << endl;
    return ret;
}
