#include "starmap.h"
#include<bits/stdc++.h>
#define ll long long
#define N 505
#define pii pair<int,int>
#define x first
#define y second
using namespace std;
struct xxj{
    string a[155];
    bool cmp(string a,string b){
        for(int i=0;i<min(a.size(),b.size());i++){
            if(a[i]<b[i])return 1;
            if(a[i]>b[i])return 0;
        }
        return a.size()<b.size();
    }
    string xr(string a,string b){
        string c;
        c.resize(a.size());
        for(int i=0;i<c.size();i++){
            if(a[i]==b[i])c[i]='0';
            else c[i]='1';
        }
        return c;
    }
    int find(string s){
        int res=0;
        for(auto c:s){
            if(c=='1')res++;
        }
        return res;
    }
    void ins(string s){
        for(int i=0;i<155;i++){
            if(s[i]=='0')continue;
            if(a[i].size()){
                s=xr(a[i],s);
                continue;
            }
            a[i]=s;
            return;
        }
    }
    int qry(string tmp){
        string res=tmp;
        cerr<<res<<'\n';
        for(int i=154;~i;i--){
            if(!a[i].size())continue;
            if(cmp(res,xr(res,a[i]))){
                res=xr(res,a[i]);
            }
        }
        cerr<<res<<'\n';
        return find(res);
    }
}xxj;
int pct[1050000];
void init(int c,int t){
    for(int i=1;i<=1048576;i++){
        pct[i]=pct[i>>1]+(i&1);
    }
    return;
}
bool g[N][N];
int id[N][N];
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    if(n>18){
        report(n*(n-1)/2);
        return;
    }
    memset(g,0,sizeof g);
    for(int i=0;i<m;i++){
        g[u[i]][v[i]]=1;
        g[v[i]][u[i]]=1;
    }
    vector<int>res;
    while(1){
        int mx=0,pos=0;
        for(int i=0;i<1<<n;i++){
            if(pct[i]!=k)continue;
            int t1=0,t2=k*(k-1)/2;
            for(int x=0;x<n;x++){
                if(!(i>>x&1))continue;
                for(int y=x+1;y<n;y++){
                    if(!(i>>y&1))continue;
                    if(g[x+1][y+1]){
                        t1++;t2--;
                    }
                }
            }
            if(t2-t1>mx){
                mx=t2-t1;
                pos=i;
            }
        }
        if(pos){
            res.push_back(pos);
            for(int x=0;x<n;x++){
                if(!(pos>>x&1))continue;
                for(int y=x+1;y<n;y++){
                    if(!(pos>>y&1))continue;
                    g[x+1][y+1]^=1;
                    g[y+1][x+1]^=1;
                }
            }
        }
        else break;
    }
    int sum=0;
    for(int i=1;i<=n;i++){
        for(int j=i+1;j<=n;j++){
            sum+=g[i][j];
        }
    }
    report(sum);
    if(res.size()>p)return;
    for(auto it:res){
        vector<int>v;
        for(int i=0;i<n;i++){
            if(it>>i&1){
                v.push_back(i+1);
            }
        }
        invert(v);
    }
}
// int Tc=1;
// void solve(int cs){
//     if(!cs)return;
//     int a,b;
//     cin>>a>>b;
//     cout<<a+b<<'\n';
// }
// signed main(){
//     ios::sync_with_stdio(0);
//     cin.tie(0);cout.tie(0);
//     // cin>>Tc;
//     for(int cs=1;cs<=Tc;cs++){
//         solve(cs);
//     }
//     // cerr<<clock()*1.0/CLOCKS_PER_SEC<<'\n';
//     return 0;
// }