#include "perm.h"
using namespace std;
const int N=3e4+5;
int a[N];
bool vis[N];
struct node{
    int l,r,x;
}st[N];
bool cmp(node x,node y){
    return x.x>y.x;
}
void init(int c,int t){
    return ;
}
std::vector<int> perm(int n){
    std::vector<int> vt;
    int la=n,mi=n,flag,cnt=0;
    for(int i=0;i<n;i++) vis[i]=0;
    for(int i=n-2,x;i+1;i--){
        x=query(0,i);
        if(x!=la){
            a[i+1]=x;
            vis[x]=1;
            if(i+1!=mi-1){
                st[++cnt]={i+2,mi-1,a[mi]};
            }
            if(x==0){
                flag=i+1;
                break;
            }
            la=x;
            mi=i+1;
        }
    }
    mi=-1;
    for(int i=1,x;i<=flag;i++){
        x=query(i,n-1);
        if(x!=la){
            a[i-1]=x;
            vis[x]=1;
            if(i-1!=mi+1){
                st[++cnt]={mi+1,i-2,a[mi]};
            }
            la=x;
            mi=i-1;
        }
    }
    if(flag!=mi+1){
        st[++cnt]={mi+1,flag-1,a[mi]};
    }
    sort(st+1,st+cnt+1,cmp);
    for(int i=1,d=n-1;i<=cnt;i++){
        for(int j=st[i].l;j<=st[i].r;j++){
            while(vis[d]) d--;
            a[j]=d;
            vis[d]=1;
        }
    }
    for(int i=0;i<n;i++) vt.push_back(a[i]);
    return vt;
}
