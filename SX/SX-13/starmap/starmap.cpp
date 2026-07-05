#include "starmap.h"
#include <bits/stdc++.h>

const int N = 550;

int C,T;
void init(int c, int t) {
    C=c;
    T=t;
}

bool map[N][N];
int c[N];


void modify(std::vector<int> vt,int k) {
    for(int i=0;i<k;i++)
        for(int j=i+1;j<k;j++) {
            int x=vt[i],y=vt[j];
            map[x][y]^=1;
            map[y][x]^=1;
        }
    // printf("inverted:\n");
    // for(int i=0;i<k;i++) printf("%d ",vt[i]);
    // printf("\n");
}
void starmap(int n, int m, int k, int P, std::vector<int> u,std::vector<int> v) {
    std::vector<int> vt(k);
    std::vector<std::vector<int> > f(P+1000);
    int t=0;
    for(int i=1;i<=n;i++)
        for(int j=1;j<=n;j++) map[i][j]=0;
    for(int i=0;i<m;i++) {
        int x=u[i],y=v[i];
        map[x][y]=map[y][x]=true;
    }
    for(int i=1;i<=n;i++) {
        int p=1;
        vt[0]=i;
        for(int j=i+1;j<=n;j++) {
            if(t>=P) break;
            if(!map[i][j]) {
                vt[p]=j;
                // printf("vt[%d]=%d\n",p,j);
                ++p;
            }
            if(p==k) {
                f[++t]=vt;
                modify(vt,k);

                // for(int x=1;x<=n;x++) {
                //     for(int y=x+1;y<=n;y++) {
                //         if(map[x][y]) printf("%d-%d\n",x,y);
                //     }
                // }
                // printf("\n");
                
                p=1;
            }
        }
        if((k-1)-(p-1)<(p-1)) {
            if(t>=P) break;
            bool vis[N];
            for(int i=1;i<=n;i++) vis[i]=0;
            for(int i=0;i<=p;i++) vis[vt[i]]=true;
            for(int j=n;p<k;j--) {
                if(vis[j]) continue;
                vt[p]=j;
                ++p;
            }
            f[++t]=vt;
            modify(vt,k);
        }
    }
    int sum=0;
    for(int i=1;i<=n;i++) {
        for(int j=i+1;j<=n;j++) sum+=map[i][j];
    }

    // for(int i=1;i<=k;i++) f[t+1].push_back(n-k+i);
    // modify(f[t+1],k);

    // int sumt=0;
    // for(int i=1;i<=n;i++) {
    //     for(int j=i+1;j<=n;j++) sumt+=map[i][j];
    // }

    // if(sumt>sum) {
    //     ++t;
    //     sum=sumt;
    // }

    report(sum);

    for(int i=1;i<=t;i++) invert(f[i]);

}