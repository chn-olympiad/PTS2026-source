#include "starmap.h"
#include<bits/stdc++.h>
#define pb push_back
using namespace std;
void init(int c, int t) {
    return;
}
int ret[20][20],tmp[20][20];
mt19937 rng(4149);
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int j=1;j<=n;j++){
        for(int k=1;k<=n;k++){
            ret[j][k]=0;
            tmp[j][k]=0;
        }
    }
    for(int j=0;j<m;j++){
        ret[u[j]][v[j]]=1;
    }
    int lmt=(1<<n);
    vector<vector<int> > choices;
    for(int o=1;o<lmt;o++){
        if(__builtin_popcount(o)!=k) continue;
        vector<int> now;
        for(int k=1;k<=n;k++){
            if(o>>(k-1)&1) now.pb(k);
        }
        choices.pb(now);
        // for(auto ok:now) cout<<ok<<" ";
        // cout<<"\n";
    }
    int bst=0;
    vector<vector<int> > bstop,nowop;
    for(int _=1;_<=100;_++){
        int sta=0;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                tmp[i][j]=ret[i][j];
                sta+=tmp[i][j];
            }
        }
        bst=sta;
        nowop.clear();
        for(int j=1;j<=p;j++){
            while(1){
                int x=rand()%choices.size();
                int done=0,al=0;
                for(int j=0;j<choices[x].size();j++){
                    for(int k=j+1;k<choices[x].size();k++){
                        done+=(!tmp[choices[x][j]][choices[x][k]]?1:-1);
                        al++;
                    }
                }
                double prob=0.5+0.5*done/al;
                // cerr<<done<<" "<<prob<<"\n";
                if(rng()%10000<=prob*10000){
                    for(int j=0;j<choices[x].size();j++){
                        for(int k=j+1;k<choices[x].size();k++){
                            sta-=tmp[choices[x][j]][choices[x][k]];
                            tmp[choices[x][j]][choices[x][k]]^=1;
                            sta+=tmp[choices[x][j]][choices[x][k]];
                        }
                    }
                    nowop.pb(choices[x]);
                    if(sta>bst){
                        bst=sta;
                        bstop=nowop;
                    }
                    break;
                }
            }
        }
    }
    report(bst);
    for(auto v:bstop){
        // cout<<"--\n";
        // for(auto jb:v) cout<<jb<<" ";
        // cout<<"\n";
        invert(v);
    }
}
