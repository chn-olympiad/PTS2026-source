#include"perm.h"
#include<bits/stdc++.h>
#define ll long long
#define INF 1e9
#define LLINF 1e18
#define inf 0x3f3f3f3f
#define ull unsigned ll
#define ld long double
#define FILE1(x) freopen(x".in","r",stdin),freopen(x".out","w",stdout)
#define FILE2(x) freopen(x".in","r",stdin),froepen(x".ans","w",stdout)
#define FILE3(x) freopen(x".in","r",stdin)
#define Mod 998244353
#define N 30005
int read(){
    int x=0,f=1,ch=getchar();
    for(;!isdigit(ch);ch=getchar()) f=(ch=='-')?-1:1;
    for(;isdigit(ch);ch=getchar()) x=(x<<3)+(x<<1)+(ch^48);
    return x*f;
}
int add(int x,int y){return x+y>=Mod?x+y-Mod:x+y;}
int del(int x,int y){return add(x,Mod-y);}
int mul(int x,int y){return ((ll)x*y)%Mod;}
void Add(int &x,int y){x=add(x,y);}
void Del(int &x,int y){x=del(x,y);}
void Mul(int &x,int y){x=mul(x,y);}
std::pair<int,int>a[N];
std::vector<int>ans;
void init(int c,int t){
    return;
}
std::vector<int>perm(int n){
    ans.clear(),ans.resize(n);
    for(int i=0;i<n;++i) a[i].second=i;
    for(int i=0;i<n;++i) ans[i]=-1;
    int p=n-1;
    for(int i=0,lst=INF;i<n-1;++i){
        int res=query(i+1,n-1);
        if(res!=lst) ans[i]=res,a[i].first=0;
        else a[i].first=lst+1;
        lst=res;
        if(!res){
            p=i;
            break;
        }
    }
    if(p==n-1) ans[n-1]=0;
    else{
        for(int i=n-1,lst=INF;i>p;--i){
            int res=query(0,i-1);
            if(res!=lst) ans[i]=res,a[i].first=0;
            // cout<<i<<' '<<res<<'\n';
            else a[i].first=lst+1;
            lst=res;
        }
    }
    std::vector<int>vis(n,0);
    int now=n-1,cnt=0,id=n-1;
    for(int i=0;i<n;++i) if(~ans[i]) vis[ans[i]]=true,++cnt;
    std::sort(a,a+n);
    while(cnt<n){
        while(vis[now]) --now;
        ans[a[id].second]=now,vis[now]=true;
        ++cnt,--id;
    }
    return ans;
}
// map<vector<vector<int>>,vector<vector<int>>>mp;
// int main(){
//     int n=6;
//     vector<int>p(n);
//     iota(p.begin(),p.end(),0);
//     do{
//         vector<vector<int>>mex(n,vector<int>(n,0));
//         for(int i=0;i<n;++i){
//             vector<bool>vis(n,false);
//             for(int j=i,now=0;j<n;++j){
//                 vis[p[j]]=true;
//                 while(now<n && vis[now]) ++now;
//                 mex[i][j]=now;
//             }
//         }
//         mp[mex].push_back(p);
//     }while(next_permutation(p.begin(),p.end()));
//     for(auto [x,s]:mp){
//         puts("========================");
//         for(auto v:s){
//             for(int i:v) printf("%d ",i);
//             puts("");
//         }
//     }
//     return 0;
// }