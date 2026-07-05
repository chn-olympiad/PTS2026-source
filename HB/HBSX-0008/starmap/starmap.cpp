#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int N=510;
int e[N][N];
void init(int c, int t) {
    return;
}
vector<int> mpn,d;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    if(n>8){
        report(n*(n+1)/2);
        return;
    }
    for(int i=0;i<m;i++){
        e[u[i]][v[i]]=e[v[i]][u[i]]=1;
    }
    int ans=m,nw=m;
    for(int t=1;t<=p;t++){
        int bst=n*(n+1),mv=-1;
        for(int s=0;s<(1<<n);s++){
            if(__builtin_popcount(s)!=k) continue;
            int sum=0;
            for(int i=1;i<=n;i++){
                if(!((s>>(i-1))&1)) continue;
                for(int j=i+1;j<=n;j++){
                    if(!((s>>(j-1))&1)) continue;
                    sum+=e[i][j];
                }
            }
            // cout<<s<<' '<<sum<<endl;
            if(sum<bst){
                bst=sum;
                mv=s;
            }
        }
        for(int i=1;i<=n;i++){
            if(!((mv>>(i-1))&1)) continue;
            for(int j=1;j<=n;j++){
                if(i==j) continue;
                if(!((mv>>(j-1))&1)) continue;
                // cout<<i<<' '<<j<<' '<<e[i][j]<<endl;
                if(e[i][j]) {
                    if(i<j) --nw;
                    e[i][j]=0;
                }else{
                    if(i<j) ++nw;
                    e[i][j]=1;
                }
            }
        }
        mpn.push_back(mv);
        if(nw>ans){
            ans=nw;
            d=mpn;
        }
    }
    // cout<<ans<<endl;
    report(ans);
    for(int &s:d){
        vector<int> v;
        for(int i=1;i<=n;i++){
            if((s>>(i-1))&1){
                v.push_back(i);
            }
        }
        invert(v);
    }
}
