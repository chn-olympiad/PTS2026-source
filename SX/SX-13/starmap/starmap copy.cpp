#ifndef STARMAP_H
#define STARMAP_H

#include <vector>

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
            // invert(vt);
        }
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    std::vector<int> vt(n+100);
    for(int i=0;i<m;i++) {
        map[u][v]=map[v][u]=true;
    }
    for(int i=1;i<=n;i++) {
        vt.clear();
        int p=0;
        for(int j=i+1;j<=n;j++) {
            if(!map[i][j]) {
                vt[p]==j;
                ++p;
            }
            if(p==k) {
                modify(vt);
                p=0;
            }
        }
    }
    int sum=0;
    for(int i=1;i<=n;i++) {
        for(int j=i+1;j<=n;j++) sum+=map[i][j];
    }
    report(sum);

}
void report(int c);
void invert(std::vector<int> s);

#endif // STARMAP_H
