#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
int b[510][510],d[510],sumd,sumb;
vector<int>a;
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    for(int i=1;i<=n;i++)d[i]=n-1;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++)
            b[i][j]=(i!=j);
    sumd=0,sumb=n*(n-1)/2-m;
    for(int i=0;i<m;i++){
        b[u[i]][v[i]]=0;
        b[v[i]][u[i]]=0;
        d[u[i]]--,
        d[v[i]]--;
    }
    for(int i=1;i<=n;i++)
        if(d[i]&1)
            sumd++;
    a.resize(k);
    report(n*(n-1)/2-sumd/2);
    //cerr<<n*(n-1)/2-sumd/2<<'\n';
    while(1){
        int w=0;
        for(int i=1;i<=n;i++)
            if(d[i]>=2){
                w=i;
                break;
            }
        if(!w)break;
        a[0]=w;
        int flg=0;
        for(int i=1;i<=n;i++)if(b[w][i]){
            if(flg)break;
            for(int j=i+1;j<=n;j++)
                if(b[w][j]){
                    //cerr<<"* "<<w<<' '<<i<<' '<<j<<'\n';
                    b[w][i]=b[w][j]=0;
                    b[i][w]=b[j][w]=0;
                    b[i][j]^=1,b[j][i]^=1;
                    d[w]-=2,d[i]--,d[j]--;
                    if(b[i][j])
                        d[i]++,d[j]++;
                    else
                        d[i]--,d[j]--;
                    a[1]=i,
                    a[2]=j;
                    flg=1;
                    break;
                }
        }
        //cerr<<"start\n";
        invert(a);
        //cerr<<"ed\n";
    }
    //cerr<<"* "<<'\n';
}
