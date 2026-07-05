#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
int C,T;
const int N=600;
int e[N][N],d[N],ad[N],adn;
void init(int c, int t) {
    C=c;
    T=t;
    return;
}
vector<int> vec;
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    vec.clear();
    memset(e,0,sizeof(e));
    memset(d,0,sizeof(d));
    for(int i=1;i<=k;i++) {
        vec.push_back(0);
    }
    for(int i=0;i<m;i++) {
        e[u[i]][v[i]]=1;
        e[v[i]][u[i]]=1;
        d[u[i]]++;
        d[v[i]]++;
    }
    if(k==2) {
        report(n*(n-1)/2);
        for(int i=1;i<=n;i++) {
            for(int j=i+1;j<=n;j++) {
                if(e[i][j]==0) {
                    vec[0]=i;
                    vec[1]=j;
                    invert(vec);
                    e[i][j]^=1;
                    e[j][i]^=1;
                }
            }
        }
    }
    else if(k==3) {
        adn=0;
        for(int i=1;i<=n;i++) {
            if((n-1-d[i])%2==1) {
                adn++;
                ad[adn]=i;
            }
        }
        report(n*(n-1)/2-adn/2);
        for(int i=1;i<=adn;i+=2) {
            e[ad[i]][ad[i+1]]^=1;
            e[ad[i+1]][ad[1]]^=1;
        }
        for(int i=1;i<=n;i++) {
            vec[0]=i;
            adn=0;
            for(int j=i+1;j<=n;j++) {
                if(e[i][j]==0) {
                    adn++;
                    ad[adn]=j;
                }
            }
            for(int j=1;j<=adn;j+=2) {
                vec[1]=ad[j];
                vec[2]=ad[j+1];
                invert(vec);
                for(int i1=0;i1<=2;i1++) {
                    for(int i2=0;i2<=2;i2++) {
                        if(i1==i2) continue;
                        e[vec[i1]][vec[i2]]^=1;
                    }
                }
            }
        }
    }
    else {
        report(n*(n-1)/2);
    }
}