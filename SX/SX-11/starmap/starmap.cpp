#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
const ull mod=998244353;
unordered_map<ull,bool> mp;
int a[512],pi,ansp;
vector<int> ans,pe[128];
struct node{
    bool st[20][20];
};
int n1,k1;
ull com(node a){
    ull res=0;
    for(int i=1;i<=n1;i++){
        for(int j=1;j<i;j++) res=res*mod+a.st[i][j];
    }
    return res;
}
bool fi[512];
void fik(int u,int lt){
    if(u==k1+1||pi>50){
        pi++;
        for(int i=1;i<=k1;i++) pe[pi].push_back(a[i]);
        return ;
    }
    for(int i=lt+1;i<=n1;i++){
        if(fi[i]) continue;
        a[u]=i;
        fi[i]=1;
        fik(u+1,i);
        fi[i]=0;
    }
}
void print(node a){
    for(int i=1;i<=n1;i++){
        for(int j=1;j<=n1;j++) cout<<a.st[i][j]<<" ";
        cout<<"\n";
    }
}
void print2(int t){
    for(int i=0;i<k1;i++) cout<<pe[t][i]<<" ";
    cout<<"\n";
}
void dfs(int u,int t,node nw,vector<int> now){
    if(u>12) return ;
    int k=pe[t].size();
    
    now.push_back(t);
    /*printf("before:\n");
    print(nw);
    cout<<t<<"\n";
    print2(t);*/
    //cout<<k<<"\n";
    for(int i=0;i<k;i++){
        for(int j=0;j<k;j++){
            if(nw.st[pe[t][i]][pe[t][j]]) nw.st[pe[t][i]][pe[t][j]]=0;
            else nw.st[pe[t][i]][pe[t][j]]=1;
        }
    }
    //print(nw);
    int sum=0;
    for(int i=1;i<=n1;i++) for(int j=1;j<i;j++) sum+=nw.st[i][j];
    if(sum>ansp) ans=now,ansp=sum;
    //printf("sum:%d ansp:%d\n",sum,ansp);
    ull cp=com(nw);
    if(mp[cp]) return ;
    mp[cp]=1;    
    for(int i=1;i<=pi;i++) dfs(u+1,i,nw,now);
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
        //cout<<n<<" "<<m<<" "<<k<<"\n";
        node a;
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a.st[i][j]=0;
        for(int i=1;i<=pi;i++) pe[i].clear();
        for(int i=0;i<m;i++){
            //cout<<u[i]<<" "<<v[i]<<"\n";
            a.st[u[i]][v[i]]=1;
            a.st[v[i]][u[i]]=1;
        }
        n1=n,k1=k;
        pi=0;ansp=m;
        ans.clear();mp.clear();
        for(int i=1;i<=n;i++) fi[i]=0;
        fik(1,0);
        vector<int> tmp;
        //cout<<ansp<<" "<<pi<<" "<<n1<<" "<<ans.size()<<"\n";
        for(int i=1;i<=pi;i++) dfs(1,i,a,tmp);
        //cout<<pi<<"\n";
        /*for(int i=1;i<=pi;i++){
            for(int j=0;j<k1;j++) cout<<pe[i][j]<<" ";
            cout<<"\n";
        }*/
        report(ansp);
        //cout<<ans.size()<<"\n";
        for(int i=0;i<ans.size();i++) invert(pe[ans[i]]);
        //cout<<"\n\n\n\n\n\n\n\n\n";
} 