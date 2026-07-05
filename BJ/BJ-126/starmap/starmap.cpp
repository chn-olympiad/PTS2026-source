#include"starmap.h"
#include<vector>
using namespace std;
const int maxn=510;
int c,T,deg[maxn],eg[maxn][maxn];
vector<int> a[maxn*maxn];int cnt;
void init(int C,int t){
    c=C,T=t;
}
void solve(vector<int>v){
    ++cnt;a[cnt]=v;
    for(int i=0;i<v.size();i++)for(int j=i+1;j<v.size();j++){
        eg[v[i]][v[j]]=!eg[v[i]][v[j]],eg[v[j]][v[i]]=!eg[v[j]][v[i]];
        deg[v[i]]+=2*eg[v[i]][v[j]]-1,deg[v[j]]+=2*eg[v[i]][v[j]]-1;
    }
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    for(int i=1;i<=n;i++){
        deg[i]=0;
        for(int j=1;j<=n;j++)eg[i][j]=0;
    }
    cnt=0;
    for(int i=0;i<m;i++)++deg[u[i]],++deg[v[i]],eg[u[i]][v[i]]=eg[v[i]][u[i]]=1;
    if(k==3){
        while(1){
            bool flag=0;
            for(int i=1;i<=n;i++)if(deg[i]<=n-3){
                int m1=0,m2=0;
                for(int j=1;j<=n;j++)if(i!=j&&!eg[i][j]){
                    if(!m1)m1=j;else if(!m2){m2=j;break;}
                }
                solve((vector<int>){i,m1,m2});flag=1;break;
            }
            if(!flag)break;
        }
        int answ=0;
        for(int i=1;i<=n;i++)for(int j=i+1;j<=n;j++)if(eg[i][j])++answ;
        report(answ);
        for(int i=1;i<=cnt;i++)invert(a[i]);
    }
    else{

    }
}
//g++ grader.cpp starmap.cpp -o starmap.exe -std=gnu++14 -O2 -static