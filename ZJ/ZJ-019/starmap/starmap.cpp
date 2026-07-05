#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
const int N=505;
bitset<N> pl[N];
int bl[N];
void insert(int lim,bitset<N> val,int id){
    for(int i=lim; i >= 0; i--){
        if(!val[i])continue;
        if(!bl[i]){
            bl[i]=id;
            pl[i]=val;break;
        }
        else val^=pl[i];
    }
}
#define popcnt __builtin_popcount
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    // int lim=n*(n-1)/2;
    static int pos[N][N];
    vector<pair<int,int>> sd;
    for(int i=1; i < n; i++){
        for(int j=i+1; j <= n; j++){
            pos[i][j]=sd.size();
            sd.push_back({i,j});
        }
    }
    int lim=sd.size();
    for(int i=0; i < lim; i++)bl[i]=0;
    for(int i=0; i < 1<<n; i++){
        if(popcnt(i)==k){
            bitset<N> now;
            for(int j=0; j < lim; j++){
                if((i>>sd[j].first-1&1)&&(i>>sd[j].second-1&1))now[j]=1;
                else now[j]=0;
            }
            // cerr << i << ": ";
            // for(int j=0; j < lim; j++)cerr << now[j];cerr<<'\n';
            insert(lim-1,now,i);
        }
    }
    bitset<N> ans;
    for(int i=0; i < lim; i++)ans[i]=1;
    for(int i=0; i < m; i++){
        if(u[i]>v[i])swap(u[i],v[i]);
        ans[pos[u[i]][v[i]]]=0;
    }
    vector<int> vv;
    int res=lim+1,poss=0;
    vector<int> tp;
    for(int i=0; i < lim; i++)if(bl[i])tp.push_back(i);
    for(int i=0; i < 1<<tp.size(); i++){
        bitset<N> tmp=ans;
        for(int j=0; j < tp.size(); j++){
            if(i>>j&1)tmp^=pl[tp[j]];
        }
        int sum=0;
        for(int j=0; j < lim; j++)sum+=tmp[j];
        if(sum<res)res=sum,poss=i;
    }
    for(int i=0; i < tp.size(); i++){
        if(poss>>i&1)ans^=pl[tp[i]],vv.push_back(bl[tp[i]]);
    }
    report(lim-res);
    for(auto y:vv){
        vector<int> tmp;
        for(int i=0; i < n; i++){
            if(y>>i&1)tmp.push_back(i+1);
        } 
        // for(auto z:tmp)cerr<<z<<" ";cerr<<'\n';
        invert(tmp);
    }
}