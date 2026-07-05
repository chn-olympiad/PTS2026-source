#include "perm.h"
#include<algorithm>
using namespace std;
int c;
void init(int c, int t) {return;}
int const N=30004;
int premin[N],sufmin[N],leftmost[N],rightmost[N];
int pos[N];
vector<int> ans;
struct Query {
    int l,r,id;
} q[N];
struct Node {
    int l,r,v,minpos;
} ST[N<<2];
void build(int l,int r,int id) {
    ST[id].l=l,ST[id].r=r,ST[id].v=r-l+1,ST[id].minpos=l;
    if(l==r) return;
    int mid=l+r>>1;
    build(l,mid,id<<1);
    build(mid+1,r,id<<1|1);
}
void insertST(int x,int id) {
    if(ST[id].l==ST[id].r) {
        ST[id].v=0;
        return;
    }
    int mid=ST[id].l+ST[id].r>>1;
    if(x<=mid) insertST(x,id<<1);
    if(x>mid) insertST(x,id<<1|1);
    ST[id].v=ST[id<<1].v+ST[id<<1|1].v;
    if(ST[id<<1].v) ST[id].minpos=ST[id<<1].minpos;
    else ST[id].minpos=ST[id<<1|1].minpos;
}
int findST(int l,int r,int id) {
    if(l<=ST[id].l&&ST[id].r<=r) {
        if(ST[id].v) return ST[id].minpos;
        return -1;
    }
    int mid=ST[id].l+ST[id].r>>1,res;
    if(l<=mid) {
        res=findST(l,r,id<<1);
        if(res>=0) return res;
    }
    if(r>mid) {
        res=findST(l,r,id<<1|1);
        if(res>=0) return res;
    }
    return -1;
}
vector<int> perm(int n) {
    ans.resize(n);
    for(int i=0;i<n;i++) ans[i]=-1,pos[i]=-1,sufmin[i]=premin[i]=0;
    int zero=0;
    for(int i=n-1;i>0;i--) {
        sufmin[i]=query(0,i-1);
        if(sufmin[i]==0) {
            zero=i;
            break;
        }
    }
    for(int i=0;i<zero;i++) premin[i]=query(i+1,n-1);
    ans[n-1]=sufmin[n-1],pos[ans[n-1]]=n-1;
    for(int i=n-1;i>0;i--) if(sufmin[i]>sufmin[i-1]) ans[i-1]=sufmin[i-1],pos[ans[i-1]]=i-1;
    ans[0]=premin[0],pos[ans[0]]=0;
    for(int i=0;i<n-1;i++) if(premin[i]>premin[i+1]) ans[i+1]=premin[i+1],pos[ans[i+1]]=i+1;
    for(int i=0;i<n;i++) leftmost[i]=n-1,rightmost[i]=0;
    for(int i=1;i<n;i++) if(pos[i-1]>=0) {
        leftmost[i]=min(leftmost[i-1],pos[i-1]);
        rightmost[i]=max(rightmost[i-1],pos[i-1]);
    } else {
        leftmost[i]=leftmost[i-1];
        rightmost[i]=rightmost[i-1];
    }
    int cnt=0;
    for(int i=n-1;i>=0;i--) if(pos[i]==-1) q[++cnt].l=leftmost[i],q[cnt].r=rightmost[i],q[cnt].id=i;
    sort(q+1,q+cnt+1,[](Query a,Query b){if(a.r!=b.r) return a.r<b.r; else return a.l>b.l;});
    build(0,n-1,1);
    for(int i=0;i<n;i++) if(pos[i]>=0) insertST(pos[i],1);
    for(int i=1;i<=cnt;i++) {
        int p=findST(q[i].l,q[i].r,1);
        ans[p]=q[i].id,pos[q[i].id]=p,insertST(p,1);
    }
    return ans;
}
