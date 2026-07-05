#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c, int t){
    return;
}
set<int>g[505];
bool mp[505][505];
int sz[505];
vector<vector<int> >st;
void rev(int x,int y){
    mp[x][y]^=1;mp[y][x]^=1;
    if(g[x].find(y)!=g[x].end())g[x].erase(y),g[y].erase(x);
    else g[x].insert(y),g[y].insert(x);
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
std::vector<int> v){
    st.clear();
    for(int i=1;i<=n;i++){
        for(int j=1;j<=n;j++){
            if(i!=j)mp[i][j]=1;
            else mp[i][j]=0;
        }
    }
    for(int i=0;i<u.size();i++)mp[u[i]][v[i]]=mp[v[i]][u[i]]=0;
    for(int i=1;i<=n;i++){
        g[i].clear();
        for(int j=1;j<=n;j++){
            if(mp[i][j])g[i].insert(j);
        }
    }
    if(k==2){
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                if(mp[i][j]){
                    st.push_back({i,j});
                }
            }
        }
        report(n*(n-1)/2);
        for(int i=0;i<st.size();i++){
            invert(st[i]);
        }
    }
    else if(k==3){
        set<pair<int,int> >s;
        for(int i=1;i<=n;i++)s.insert({g[i].size(),i});
        while(1){
            set<pair<int,int> >::iterator iit=s.end();iit--;
            int x=(*iit).second;
            if(g[x].size()<2)break;
            set<int>::iterator it=g[x].begin();int y=*it;
            it++;int z=*it;
            s.erase({g[x].size(),x});s.erase({g[y].size(),y});s.erase({g[z].size(),z});
            rev(x,y);rev(x,z);rev(y,z);st.push_back({x,y,z});
            s.insert({g[x].size(),x});s.insert({g[y].size(),y});s.insert({g[z].size(),z});
        }
        int ans=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++)ans+=!mp[i][j];
        }
        report(ans);
        for(int i=0;i<st.size();i++){
            invert(st[i]);
        }
    }
    else{
        set<pair<int,int> >s;
        for(int i=1;i<=n;i++)s.insert({g[i].size(),i});
        while(1){
            set<pair<int,int> >::iterator iit=s.end();iit--;
            int x=(*iit).second;
            if(g[x].size()<2)break;
            set<int>::iterator it=g[x].begin();int y=*it;
            it++;int z=*it;
            vector<int>h;
            for(int i=1;i<=n;i++)if(i!=x&&i!=y&&i!=z&&h.size()+2<k)h.push_back(i);
            h.push_back(x);h.push_back(y);st.push_back(h);
            h.pop_back();h.push_back(z);st.push_back(h);
            h.pop_back();h.pop_back();h.push_back(y);h.push_back(z);st.push_back(h);
            s.erase({g[x].size(),x});s.erase({g[y].size(),y});s.erase({g[z].size(),z});
            rev(x,y);rev(x,z);rev(y,z);
            s.insert({g[x].size(),x});s.insert({g[y].size(),y});s.insert({g[z].size(),z});
        }
        int ans=0;
        for(int i=1;i<=n;i++){
            for(int j=i+1;j<=n;j++){
                ans+=!mp[i][j];
            }
        }
        report(ans);
        for(int i=0;i<min(p,(int)st.size());i++){
            invert(st[i]);
        }
    }
}
