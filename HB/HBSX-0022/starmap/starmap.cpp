#include<bits/stdc++.h>
#include"starmap.h"
std::vector<std::bitset<30>> h;
std::bitset<30> st,ans;
std::unordered_map<std::bitset<30>,std::pair<int,std::bitset<30>>> mp;
std::unordered_map<std::bitset<30>,std::vector<int>>rp;
int num[30][30],idx,l[30],id,maxx;
void init(int c,int t){
    return;
}
void dfs(int x,int y,int z,int o){
    if(z-y>o-x+1)return;
    if(y==z){
        std::bitset<30> tmp;
        std::vector<int> e;
        for(int i=1;i<=z;i++)for(int j=i+1;j<=z;j++)tmp.set(num[l[i]][l[j]]);
        for(int i=1;i<=z;i++)e.push_back(l[i]);
        rp[tmp]=e;
        h.push_back(tmp);
        return;
    }if(x==o+1)return;
    dfs(x+1,y,z,o);
    l[++id]=x;
    dfs(x+1,y+1,z,o);
    --id;
}
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
    if(n>8){
        report(n*(n-1)/2);
        return;
    }
    idx=0;
    st.reset();
    maxx=0;
    h.clear();
    rp.clear();
    mp.clear();
    for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)num[i][j]=++idx;
    for(int i=0;i<m;i++){
        if(u[i]>v[i])std::swap(u[i],v[i]);
        st.set(num[u[i]][v[i]]);
    }
    dfs(1,0,k,n);
    maxx=st.count();
    ans=std::bitset<30>(0);
    mp[std::bitset<30>(0)]={1,std::bitset<30>(0)};
    for(auto i:h){
        for(auto j:mp){
            auto tmp=j.first^i;
            if(mp[tmp].first)continue;
            int maxn=std::max(maxx,int((tmp^st).count()));
            if(maxn>maxx){
                maxx=maxn;
                ans=tmp;
            }
            mp[tmp]={j.second.first+1,j.first};
        }
    }
    report(maxx);
    while(ans.count()){
        auto tmp=ans^mp[ans].second;
        invert(rp[tmp]);
        ans=mp[ans].second;
    }
    return;
}