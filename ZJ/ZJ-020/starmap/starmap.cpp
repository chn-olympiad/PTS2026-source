#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
typedef vector<int> vi;
int de[505],a[505][505],pp,kk,nn,id[505];
int po[505][505][3];
void init(int c,int t){}
inline void rv(int x,int y){if(x>y)swap(x,y);a[x][y]^=1,de[x]^=1,de[y]^=1;}
void sol(vi vc){
    if(!pp)return;--pp;
    invert(vc);
    for(auto i:vc)for(auto j:vc)if(i<j)rv(i,j);
}
void gg(int a,int b,int c,int d){
    if(pp<4)return;pp-=4;
    vi vc={};
    for(int i=1;i<=nn&&vc.size()<kk-2;++i)if(i!=a&&i!=b&&i!=c&&i!=d)
    vc.push_back(i);
    vc.push_back(a);vc.push_back(b);invert(vc);
    vc.back()=d;invert(vc);
    vc[vc.size()-2]=c;invert(vc);
    vc.back()=b;invert(vc);
}
void g2(int a,int b,int c,int d){
    rv(a,b);rv(b,id[c]);rv(id[c],d),rv(d,a);
    if(po[b][d][nn-c])gg(a,b,po[b][d][nn-c],d),po[b][d][nn-c]=0;
    else po[b][d][nn-c]=a;
}
void g1(int a,int b){
    if(pp<2)return;pp-=2;
    vi vc={};
    for(int i=1;i<=nn&&vc.size()<kk-1;++i)if(i!=a&&i!=b)
    vc.push_back(i);
    for(auto i:vc)rv(a,i),rv(b,i);
    vc.push_back(a);invert(vc);
    vc.back()=b;invert(vc);
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
    memset(de,0,sizeof(de));memset(a,0,sizeof(a));pp=p;kk=k;nn=n;
    for(int i=0;i<m;++i)rv(u[i],v[i]);
    for(int i=1;i<=n;++i)for(int j=i+1;j<=n;++j)rv(i,j);
    int sm=0;
    if(k&1){
        for(int i=1;i<=n;++i)sm+=de[i]&1;sm/=2;
        if(k%4==1&&sm%2!=(n*(n-1)/2-m)%2)
        {++sm;if(sm==1)sm+=2;}
    }else if(k%4==0)sm=(n*(n-1)/2-m)%2;
    report(n*(n-1)/2-sm);
    for(int i=1;i<=n;++i)id[i]=i;
    if(k%4>=2&&sm%2!=(n*(n-1)/2-m)%2){
        vi vc={};for(int i=1;i<=k;++i)vc.push_back(i);
        sol(vc);
    }
    if(k%2==0){
        vi vo={};
        for(int i=1;i<=n;++i)if(de[i]&1)vo.push_back(i);
        for(int i=0;i<((int)vo.size())-1;i+=2)g1(vo[i],vo[i+1]);
        if(k%4==0&&sm%2==1)g1(n-1,n);
    }else{
        vi vo={};
        for(int i=1;i<=n;++i)if(de[i]&1)vo.push_back(i);
        if(k%4==1&&sm%2!=(vo.size()/2)%2){
            if(vo.size()){
                for(int i=0;i<((int)vo.size())-3;i+=2)rv(vo[i],vo[i+1]);
                int cn=0;for(int i=1;i<=n;++i)
                if(i!=vo.back()&&i!=vo[vo.size()-2])id[++cn]=i;
                id[n-1]=vo[vo.size()-2];id[n]=vo.back();
            }else{
                rv(n-1,n);
            }
        }else for(int i=0;i<((int)vo.size())-1;i+=2)rv(vo[i],vo[i+1]);
    }
    for(int i=1;i<=n-3;++i){
        vi ve={};
        for(int j=i+1;j<=n;++j)if(a[min(id[i],id[j])][max(id[i],id[j])])ve.push_back(id[j]);
        for(int j=0;j<((int)ve.size())-1;j+=2){
            int u=ve[j],v=ve[j+1],w=n;
            while(id[w]==u||id[w]==v)--w;
            g2(id[i],u,w,v);
        }
    }
    for(int i=1;i<=n;++i)for(int j=1;j<=n;++j)for(int k=0;k<3;++k)
    if(po[i][j][k])gg(po[i][j][k],i,id[n-k],j),po[i][j][k]=0;
}//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static