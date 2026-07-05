#include"perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t) {return;}
const int N=30005;
int pre[N],suf[N],pm[N],vis[N];
vector<int> perm(int n) {
    for(int i=0; i<n; i++) pre[i]=suf[i]=vis[i]=pm[i]=0;
    int pos=n;
    for(int i=1; i<n; i++) {
        pre[i-1]=query(i,n-1);
        if(!pre[i-1]) {pos=i-1;break;}
    }
    for(int i=n-2; i>=pos; i--) suf[i+1]=query(0,i);
    for(int i=0; i<n; i++) if(!i||pre[i]!=pre[i-1]) pm[i]=pre[i];
    for(int i=n-1; i>=0; i--) if(i==n-1||suf[i]!=suf[i+1]) pm[i]=suf[i];
    vector<pair<int,int>> ve;
    for(int i=0; i<n; i++) {
        if(pm[i]) vis[pm[i]]=true;
        else ve.emplace_back(max(pre[i],suf[i]),i);
    }
    sort(ve.begin(),ve.end());
    int now=0;
    for(auto [x,y]:ve) {
        while(vis[now]) now++;
        pm[y]=now,vis[now]=true;
    }
    vector<int> ans;
    for(int i=0; i<n; i++) ans.push_back(pm[i]);
    return ans;
}
