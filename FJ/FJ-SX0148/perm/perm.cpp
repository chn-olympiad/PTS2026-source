#include<bits/stdc++.h>
#include"perm.h"
#define pb push_back
using namespace std;
void init(int c,int T){
    return;
}
const int N=3e4+10;
vector<int>p;int a[N],f[N],g[N],zz;
int ql(int i){return (~f[i])?f[i]:f[i]=query(0,i);}
int qr(int i){return (~g[i])?g[i]:g[i]=query(i,zz);}
vector<int> perm(int n){
    zz=n-1;p.resize(n);for(int i=0;i<n;i++) p[i]=a[i]=f[i]=g[i]=-1;int x,y,mid,l,r;
    x=qr(1),p[0]=x,a[x]=0,y=ql(n-2),p[n-1]=y,a[y]=n-1;if(n==2) return p;
    f[0]=(x==0),g[n-1]=(y==0),f[n-1]=g[0]=n;
    if(x==0){
        for(int i=1;i<n-1;i++) if(ql(i)>f[i-1]) p[i]=f[i-1],a[f[i-1]]=i;
        for(int i=1,j=0;i<n-1;i++) if(p[i]==-1){
            while(a[j]!=-1) j++;p[i]=j,a[j]=i;
        }return p;
    }
    if(y==0){
        for(int i=n-2;i;i--) if(qr(i)>g[i+1]) p[i]=g[i+1],a[g[i+1]]=i;
        for(int i=n-2,j=0;i;i--) if(p[i]==-1){
            while(a[j]!=-1) j++;p[i]=j,a[j]=i;
        }return p;
    }
    // if(ql(n>>1)>0){
    //     x=0,y=n>>1;while(x<y) mid=x+y+1>>1,qr(mid)>0?x=mid:y=mid-1;
    // }else{
    //     x=(n>>1)+1,y=n-1;while(x<y) mid=x+y>>1,ql(mid)>0?y=mid:x=mid+1;
    // }a[0]=x,p[x]=0,l=r=x;
    x=n-2;while(ql(x)>0) x--;x++;a[0]=x,p[x]=0,l=r=x;
    for(int i=x+1;i<n-1;i++) if(ql(i)>ql(i-1)) p[i]=f[i-1],a[f[i-1]]=i;
    for(int i=x-1;i;i--) if(qr(i)>qr(i+1)) p[i]=g[i+1],a[g[i+1]]=i;
    // for(int i=0;i<n;i++) cout<<p[i]<<" ";cout<<endl;
    // for(int i=0;i<n;i++) cout<<a[i]<<" ";cout<<endl;
    // for(int i=0;i<n;i++) cout<<f[i]<<" ";cout<<endl;
    // for(int i=0;i<n;i++) cout<<g[i]<<" ";cout<<endl;
    for(int i=1;i<n;i++) if(a[i]==-1){
        for(int j=l;j<=r;j++) if(p[j]==-1){p[j]=i,a[i]=j;break;}
    }else l=min(l,a[i]),r=max(r,a[i]);
    // for(int i=0;i<n;i++) cout<<p[i]<<" ";cout<<endl;
    return p;
}