#include "starmap.h"

int C;
void init(int c, int t) {
    C=c;
    C*=1;
    return;
}
const int N=510,V=71;
int cnt,dl[N*N][3],w[N];
bool f[N][N];
inline void solve(int x,int y,int z){
    ++cnt;
    dl[cnt][0]=x;
    dl[cnt][1]=y;
    dl[cnt][2]=z;
    f[x][y]=!f[x][y];
    f[y][x]=!f[y][x];
    f[x][z]=!f[x][z];
    f[z][x]=!f[z][x];
    f[y][z]=!f[y][z];
    f[z][y]=!f[z][y];
    return;
}
int a[V],fl[125010][V];
inline void solve2(int K){
    ++cnt;
    for(int i=1;i<=K;++i){
        fl[cnt][i-1]=a[i];
    }
    for(int i=1;i<=K;++i){
        for(int j=i+1;j<=K;++j){
            f[a[i]][a[j]]=!f[a[i]][a[j]];
            f[a[j]][a[i]]=!f[a[j]][a[i]];
        }
    }
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
    cnt=0;
    for(int i=1;i<=n;++i){
        for(int j=1;j<=n;++j){
            f[i][j]=false;
        }
    }
    for(int i=0;i<=m-1;++i){
        f[u[i]][v[i]]=f[v[i]][u[i]]=true;
    }
    int tot,sum;
    if((5<=C)&&(C<=7)){
        for(int i=1;i<=n;++i){
            tot=0;
            for(int j=1;j<=n;++j){
                if((i!=j)&&(!f[i][j])){
                    w[++tot]=j;
                }
            }
            for(int j=1;j<=tot/2;++j){
                solve(i,w[j*2-1],w[j*2]);
            }
        }
        sum=0;
        for(int i=1;i<=n;++i){
            for(int j=i+1;j<=n;++j){
                if(f[i][j])++sum;
            }
        }
        report(sum);
        cnt=std::min(cnt,p);
        for(int i=1;i<=cnt;++i){
            invert(std::vector<int>{dl[i][0],dl[i][1],dl[i][2]});
        }
        return;
    }
    //luan gao qi dong
    for(int i=1;i<=n;++i){
        tot=0;
        for(int j=1;j<=n;++j){
            if((i!=j)&&(!f[i][j])){
                w[++tot]=j;
            }
        }
        for(int j=1;j<=tot/(k-1);++j){
            for(int tw=1;tw<=k-1;++tw){
                a[tw]=w[(j-1)*(k-1)+tw];
            }
            a[k]=i;
            solve2(k);
        }
    }
    sum=0;
    for(int i=1;i<=n;++i){
        for(int j=i+1;j<=n;++j){
            if(f[i][j])++sum;
        }
    }
    report(sum);
    cnt=std::min(cnt,p);
    std::vector<int>ans;
    for(int i=1;i<=cnt;++i){
        ans.clear();
        for(int j=0;j<=k-1;++j){
            ans.push_back(fl[i][j]);
        }
        invert(ans);
    }
    return;
}
