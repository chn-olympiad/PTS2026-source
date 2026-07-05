#include<bits/stdc++.h>
using namespace std;
int n,m,op,x,y,z,a[100010];
struct node{int l,r,pre,add,len;}t[400010];
int build(int p,int l,int r){
    t[p].l=l,t[p].r=r,t[p].len=r-l+1;
    if(l==r){t[p].pre=a[l];return 0;}
    build(p*2,l,(l+r)/2);
    build(p*2+1,(l+r)/2+1,r);
    t[p].pre=t[p*2].pre+t[p*2+1].pre;
    return 0;
}
int add(int p,int l,int r,int val){
    if(l<=t[p].l&&t[p].r<=r){t[p].pre+=val*t[p].len,t[p].add+=val;return 0;}
    t[p*2].add+=t[p].add,t[p*2+1].add+=t[p].add;
    t[p*2].pre+=t[p].add*t[p*2].len,t[p*2+1].pre+=t[p].add*t[p*2+1].len;
    t[p].add=0;
    if(t[p*2].r>=l)add(p*2,l,r,val);
    if(t[p*2+1].l<=r)add(p*2+1,l,r,val);
    t[p].pre=t[p*2].pre+t[p*2+1].pre;
    return 0;
}
int ans(int p,int l,int r){
    if(l<=t[p].l&&t[p].r<=r) return t[p].pre;
    t[p*2].add+=t[p].add,t[p*2+1].add+=t[p].add;
    t[p*2].pre+=t[p].add*t[p*2].len,t[p*2+1].pre+=t[p].add*t[p*2+1].len;
    t[p].add=0;
    int sum=0;
    if(t[p*2].r>=l)sum+=ans(p*2,l,r);
    if(t[p*2+1].l<=r)sum+=ans(p*2+1,l,r);
    return sum;
}
int main(){
    scanf("%d%d",&n,&m);
    for(int i=1;i<=n;i++) scanf("%d",a+i);
    build(1,1,n);
    for(int i=1;i<=m;i++){
        scanf("%d%d%d",&op,&x,&y);
        if(op==1){scanf("%d",&z),add(1,x,y,z);}
        if(op==2)printf("%d\n",ans(1,x,y));
    }
    return 0;
}
