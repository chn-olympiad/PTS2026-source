#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
int C,T,N,mians,num,pos,flag[200001][2];
bool v[40001];
void init(int c,int t){
    C=c;
    T=t;
}
struct dd{
    int mi,mx,s,e;
    dd(){}
    dd(int S,int E){
        mi=0;
        mx=N-1;
        s=S;
        e=E;
    }
}f[200001];
void build(int x,int l,int r){
    f[x]=dd(l,r);
    flag[x][0]=0;
    flag[x][1]=N-1;
    if(l==r)
        return;
    int mid=(l+r)>>1;
    build(x*2,l,mid);
    build(x*2+1,mid+1,r);
}
void change(int x,int l,int r,int mi,int mx){
    if(f[x].s>=l && f[x].e<=r){
        flag[x][0]=max(flag[x][0],mi);
        flag[x][1]=min(flag[x][1],mx);
        return;
    }
    int mid=(f[x].s+f[x].e)>>1;
    if(l<=mid)
        change(x*2,l,r,mi,mx);
    if(r>mid)
        change(x*2+1,l,r,mi,mx);
}
dd getrange(int x,int pos){
    if(f[x].s==f[x].e)
        return f[x];
    if(flag[x][0]>0){
        f[x*2].mi=max(f[x*2].mi,flag[x][0]);
        f[x*2+1].mi=max(f[x*2+1].mi,flag[x][0]);
        flag[x*2][0]=max(flag[x*2][0],flag[x][0]);
        flag[x*2+1][0]=max(flag[x*2+1][0],flag[x][0]);
        flag[x][0]=0;
        f[x*2].mx=min(f[x*2].mx,flag[x][1]);
        f[x*2+1].mx=min(f[x*2+1].mx,flag[x][1]);
        flag[x*2][1]=min(flag[x*2][1],flag[x][1]);
        flag[x*2+1][1]=min(flag[x*2+1][1],flag[x][1]);
        flag[x][1]=N-1;
    }
    int mid=(f[x].s+f[x].e)>>1;
    if(pos<=mid)
        return getrange(x*2,pos);
    else
        return getrange(x*2,pos);
}
int requery(int l,int r){
    int res=query(l,r);
    if(res>1)
        change(1,1,res-1,l,r);
    return res;
}
int check(int x,int l,int r){
    int res=-1;
    while(l<=r){
        int mid=(l+r)>>1,t=requery(l,mid);
        if(t>=x+1){
            res=mid;
            r=mid-1;
        }
        else
            l=mid+1;
    }
    return res;
}
int checkl(int x,int rr,int l,int r){
    int res=-1;
    mians=N-1;
    while(l<=r){
        int mid=(l+r)>>1,t=requery(mid,rr);
        if(t>=x+1){
            res=mid;
            l=mid+1;
            mians=min(mians,t);
        }
        else
            r=mid-1;
    }
    return res;
}
int checkr(int x,int ll,int l,int r){
    int res=-1;
    mians=N-1;
    while(l<=r){
        int mid=(l+r)>>1,t=requery(ll,mid);
        if(t>=x+1){
            res=mid;
            r=mid-1;
            mians=min(mians,t);
        }
        else
            l=mid+1;
    }
    return res;
}
struct pp{
    int i,x,y;
}a[40001];
bool cmp(pp x,pp y){
    if(x.x!=y.x)
        return x.x<y.x;
    return x.y<y.y;
}
std::vector<int> perm(int n){
    N=n;
    memset(v,0,sizeof(v));
    num=0;
    std::vector<int> ans(n);
    build(1,1,n);
/*    if(C>=9 && C<=10){
        for(int i=1;i<n;i++)
            requery(0,i);
        for(int i=1;i<n;i++){
            dd t=getrange(1,i);
            a[++num].x=t.mi;
            a[num].y=t.mx;
            a[num].i=i;
        }
        sort(a+1,a+num+1,cmp);
        for(int i=0,t=1;i<n;i++)
            if(!ans[i])
                ans[i]=a[t++].i;
        return ans;
    }*/
    ans[pos=check(0,0,n-1)]=0;
    v[0]=1;
    for(int i=1,s=pos,e=pos;i<2;i++){
        if(requery(s,e)>i)
            i++;
        else if(requery(0,e)>i){
            int t=checkl(i,e,0,e);
            ans[t]=i;
            v[i]=1;
            s=min(s,t);
            i=mians-1;
        }
        else if(requery(s,n-1)){
            int t=checkr(i,s,s,n-1);
            ans[t]=i;
            v[i]=1;
            e=max(e,t);
            i=mians-1;
        }
    }
    for(int i=1;i<n;i++){
        if(!v[i]){
            dd t=getrange(1,i);
            a[++num].x=t.mi;
            a[num].y=t.mx;
            a[num].i=i;
        }
    }
    sort(a+1,a+num+1,cmp);
    for(int i=0,t=1;i<n;i++)
        if(!ans[i])
            ans[i]=a[t++].i;
    return ans;
}
