#include "starmap.h"
#include<bits/stdc++.h>
bool a[555][555];
int cc;
void init(int c, int t) {
    cc=c;
    return;
}
std::set<int> g[555];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    memset(a,0,sizeof(a));
    if(cc<=4){
        std::vector<int> vec;
        for(int msk=0;msk<(1<<n);msk++){
            if(__builtin_popcount(msk)==k){
                vec.push_back(msk);
            }
        }
        for(int i=0;i<m;i++){
            a[u[i]][v[i]]=1;
        }
        std::vector<std::vector<int>> out;
        int ans=m;
        while(1){
            int mx=0;
            for(int i=0;i<(int)vec.size();i++){
                int sum=0;
                std::vector<int> pt;
                for(int j=1;j<=n;j++){
                    if((vec[i]>>(j-1)&1)){
                        pt.push_back(j);
                        for(int l=j+1;l<=n;l++){
                            if(vec[i]>>(l-1)&1){
                                if(a[j][l])sum--;
                                else sum++;
                            }
                        }
                    }
                }
                mx=std::max(mx,sum);
            }
            if(mx==0)break;
            for(int i=0;i<(int)vec.size();i++){
                int sum=0;
                std::vector<int> pt;
                for(int j=1;j<=n;j++){
                    if((vec[i]>>(j-1)&1)){
                        pt.push_back(j);
                        for(int l=j+1;l<=n;l++){
                            if(vec[i]>>(l-1)&1){
                                if(a[j][l])sum--;
                                else sum++;
                            }
                        }
                    }
                }
                if(sum==mx){
                    ans+=sum;
                    for(int j=1;j<=n;j++){
                        if((vec[i]>>(j-1)&1)){
                            for(int l=j+1;l<=n;l++){
                                if(vec[i]>>(l-1)&1){
                                    a[j][l]^=1;
                                }
                            }
                        }
                    }
                    out.push_back(pt);
                    break;
                }
            }
        }
        report(ans);
        for(int i=0;i<(int)out.size();i++){
            invert(out[i]);
        }
    }else{
        for(int i=1;i<=n;i++){
            g[i].clear();
            for(int j=1;j<=n;j++){
                if(i!=j)g[i].insert(j);
            }
        }
        for(int i=0;i<m;i++){
            g[u[i]].erase(v[i]);
            g[v[i]].erase(u[i]);
            a[u[i]][v[i]]=a[v[i]][u[i]]=1;
        }
        int ans=m;
        std::vector<std::vector<int>> out;
        while(1){
            bool ok=0;
            for(int i=1;i<=n;i++){
                if((int)g[i].size()>=2){
                    ok=1;
                    int x=*g[i].begin();
                    g[i].erase(x);
                    int y=*g[i].begin();
                    g[i].erase(y);
                    if(a[x][y]==1)ans++;
                    else ans+=3;
                    if(a[x][y]){
                        g[x].insert(y);
                        g[y].insert(x);
                    }else{
                        g[x].erase(y);
                        g[y].erase(x);
                    }
                    g[x].erase(i);
                    g[y].erase(i);
                    a[x][y]^=1; a[x][i]^=1; a[y][i]^=1;
                    a[y][x]^=1; a[i][x]^=1; a[i][y]^=1;
                    std::vector<int> tmp; tmp.push_back(i); tmp.push_back(x); tmp.push_back(y);
                    out.push_back(tmp);
                }
            }
            if(!ok)break;
        }
        report(ans);
        for(int i=0;i<(int)out.size();i++){
            invert(out[i]);
        }
    }
}