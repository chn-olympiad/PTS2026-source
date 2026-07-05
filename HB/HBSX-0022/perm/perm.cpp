#include"perm.h"
#include<bits/stdc++.h>
int pre[30005],nxt[30005];
void init(int c,int t){
    return;
}
std::vector<int> perm(int n){
    std::vector<int> p(n);
    int pos=0;
    for(int i=n-1;i;i--){
        nxt[i]=query(0,i-1);
        if(!nxt[i]){pos=i;break;}
    }
    for(int i=0;i<pos;i++)pre[i]=query(i+1,n-1);
    std::priority_queue<std::pair<int,int>>q;
    std::map<int,int> mp;
    for(int i=n-1;i>=pos;i--){
        int tt=nxt[i];
        mp[tt]++;
        p[i]=tt;
        while(i-1>=pos&&tt==nxt[i-1])i--,q.push({tt,i});
    }
    for(int i=0;i<pos;i++){
        int tt=pre[i];
        mp[tt]++;
        p[i]=tt;
        while(i+1<pos&&tt==pre[i+1])i++,q.push({tt,i});
    }
    int tt=n-1;
    while(!q.empty()){
        auto u=q.top();
        q.pop();
        while(mp[tt])tt--;
        p[u.second]=tt;
        tt--;
    }
    return p;
}