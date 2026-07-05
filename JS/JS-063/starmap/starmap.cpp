#include<bits/stdc++.h>
#include "starmap.h"
#define N 3005
#define INF 1e18
using namespace std;
set<int>s[N];
map<vector<int>,int>mp;
int a[N],book[N],fnt;
void init(int c,int t){
    ;
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    for(int i=1;i<=n;i++) s[i].clear(); mp.clear();
    for(int i=1;i<=n;i++) a[i]=i; 
    for(int i=0;i<m;i++){
        s[u[i]].insert(v[i]);
        s[v[i]].insert(u[i]);
    }
    int mx=0,cnt=m,qwq=0,_=0; fnt=0; vector<int>tmp;
    while(p--){
        _++; tmp.clear();
        random_shuffle(a+1,a+n+1); //qwq
        for(int i=1;i<=k;i++) book[++fnt]=a[i],tmp.push_back(a[i]);
        for(int i=1;i<=k;i++){
            for(int j=i+1;j<=k;j++){
                int x=a[i],y=a[j];
                if(s[x].count(y)) s[x].erase(s[x].find(y)),s[y].erase(s[y].find(x)),cnt--;
                else s[x].insert(y),s[y].insert(x),cnt++;
            }
        }
        mp[tmp]^=1;
        if(cnt>mx) mx=cnt,qwq=_;
    }
    report(mx);  fnt=1;
    for(int i=1,tt;i<=qwq;i++){
        tmp.clear(),tt=k;
        while(tt--) tmp.push_back(book[fnt]),fnt++;
        invert(tmp);
    }
}