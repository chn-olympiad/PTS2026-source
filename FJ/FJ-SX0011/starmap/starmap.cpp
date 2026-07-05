#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c, int t) {
    return;
}
bitset<505> f[505];set<int> s[505];int d[505];
vector<vector<int> > opr;int Flag,K,N;
/*void report(int w){
    cout<<w<<'\n';}
void invert(vector<int> v){
    for(auto i:v) cout<<i<<' '; cout<<'\n';}*/
void flip(int x,int y){
    if(f[x][y]) d[x]--,d[y]--;
    else d[x]++,d[y]++;
    f[x][y]=f[x][y]^1;
    f[y][x]=f[y][x]^1;
}
void oprate(vector<int> v){
    if(Flag) opr.emplace_back(v);
    for(int i=0;i<v.size();i++){
        for(int j=i+1;j<v.size();j++){
            flip(v[i],v[j]);
        }
    }
}
/*void oparte(int B,int C,int D,int E,int F,int A,int G){
    oprate(vector<int>{A,B,C,D,E,F});
    oprate(vector<int>{B,C,D,E,F,G});
    oprate(vector<int>{A,B,C,D,E,G});
}
void oppart(int B,int C){
    oparte(A,B,C,D,);
    oparte(B,C,D,E,);
    oparte(A,B,C,E,);
}*/
void starmap(int n, int m, int k, int p, vector<int> u,vector<int> v) {
    for(int i=1;i<=n;i++){
        s[i].clear();d[i]=0;
        for(int j=1;j<=n;j++) f[i][j]=1;
    }for(int i=1;i<=n;i++) f[i][i]=0;
    for(int i=0;i<m;i++){
        int x=u[i],y=v[i];
        f[x][y]=f[y][x]=0;
    }
    for(int i=1;i<n;i++) for(int j=i+1;j<=n;j++){
        if(!f[i][j]) continue;
        d[i]++,d[j]++;
    }
    opr.clear();
    Flag=(k<=5);K=k;N=n;
    while(k>5) k-=4;

    int tot=n*(n-1)/2;

    if(k==2){
        report(tot);
        for(int i=1;i<n;i++) for(int j=i+1;j<=n;j++){
            if(f[i][j]) oprate(vector<int>{i,j});}
    }else if(k==3){
        for(int i=1;i<=n;i++){
            while(d[i]>1){
                int x=0,y=0;
                for(int j=1;j<=n;j++){
                    if(!f[i][j]) continue;
                    if(!x){x=j;}else{y=j;break;}
                }oprate(vector<int>{i,x,y});
            }
        }
        int cnt=0;
        for(int i=1;i<=n;i++)
            cnt+=d[i];
        report(tot-cnt/2);
    }else if(k==4){
        int cnt=0;
        for(int i=1;i<=n;i++)
            cnt+=d[i];
        cnt/=2;
        report(tot-(cnt%2));
    }else if(k==5){
        Flag=0;
        int cpt=0;
        for(int i=1;i<=n;i++){
            while(d[i]>1){
                int x=0,y=0;
                for(int j=1;j<=n;j++){
                    if(!f[i][j]) continue;
                    if(!x){x=j;}else{y=j;break;}
                }oprate(vector<int>{i,x,y});cpt^=1;
            }
        }
        int cnt=0;
        for(int i=1;i<=n;i++)
            cnt+=d[i];
        cnt/=2;if(!cnt) cpt*=3;
        report(tot-cnt-cpt);
    }
    if(opr.size()>p) return;
    for(auto i:opr) invert(i);
}
/*int main(){
    freopen("starmap0.in","r",stdin);
    freopen("starmap.out","w",stdout);
    int n,m,k,p;cin>>n>>m>>k>>p;
    vector<int> x,y;
    for(int i=1;i<=m;i++){
        int a,b;cin>>a>>b;
        x.emplace_back(a);
        y.emplace_back(b);
    }
    starmap(n,m,k,p,x,y);
}*/

