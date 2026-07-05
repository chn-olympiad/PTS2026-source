#include "starmap.h"
#include<bits/stdc++.h>
const int N=501;
int g[N][N],a[N];
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    int ans=0,tmp=0;
    srand((unsigned)time(NULL));
    std::vector<int> q[N*N+5*N];
    for(int i=1;i<=n;i++)
       for(int j=1;j<=n;j++)
           g[i][j]=g[j][i]=1;
    for(int i=0;i<u.size();i++){
        g[u[i]][v[i]]=-1;
        g[v[i]][u[i]]=-1;
        ans++;
    }
    int ti=0;
    while(ti<=5*N){
        ti++;
        if(p==0) break;
        int cnt=0;//对当前k个数进行仪式的贡献
        for(int i=1;i<=n;i++) a[i]=0;
        for(int i=1;i<=k;i++) {
            int t=rand()%n+1;
            while(a[t]==1){
                t=rand()%n+1;
            }
            a[t]=1;
        }
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(i!=j&&a[i]==1&&a[j]==1) cnt+=g[i][j];
            }
        }
        cnt=cnt/2;
        for(int i=1;i<=n;i++){
            if(a[i]==0) continue;//找被选中的玩意
            //考虑这个被选中的玩意要不要踢出去i
            int cnt2=0;//i这个点和另外k-1个点连边的贡献
            for(int j=1;j<=n;j++){
                if(a[j]==1&&i!=j) cnt2+=g[i][j];//i这个点和另外k-1个点连边的贡献
            }
            int maxn=0,num=0;//maxn是k个点以外的点和k-1个点连边的贡献
            num=0;
            for(int j=1;j<=n;j++){
                if(a[j]==1) continue;//找不在这k个点当中的点
                int cnt3=0;//cnt3是k个点以外的点(j)和k-1个点连边的贡献
                for(int p=1;p<=n;p++){
                    if(a[p]==1&&p!=i){
                        cnt3+=g[p][j];
                    }
                }
                if(cnt3>maxn){
                    maxn=cnt3;
                    num=j;
                }
            }
            if(num==0) continue;
            if(maxn-cnt2>=0){//i要被踢出去,num加进来
                a[i]=0;a[num]=1;
                cnt=cnt-cnt2+maxn;
            }
        }
        //找到要进行仪式的k个
        if(cnt<=0) continue;
        ans+=cnt;p--;
        for(int i=1;i<=n;i++){
            for(int j=1;j<=n;j++){
                if(a[i]==1&&a[j]==1&&i!=j&&i>j){
                    g[i][j]=-g[i][j];
                    g[j][i]=-g[j][i];
                }
            }
        }
        tmp++;
        for(int i=1;i<=n;i++){
            if(a[i]==1) q[tmp].push_back(i);
        }
    }
    report(ans);
    for(int i=1;i<=tmp;i++) invert(q[i]);
}
/*
n个点,m条边,恰好选k个点,至多进行p次操作
选几个点，把合贡献最小的点给提出去
*/
