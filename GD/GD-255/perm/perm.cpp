#include "perm.h"
namespace MySelf{
    const int N=30005;
    int n;
    int pre[N],suf[N];
    int ask(int l,int r){
        if(l==0&&r==n-1) return 0;
        if(l==0) return query(r+1,n-1);
        if(r==n-1) return query(0,l-1);
        return 0;
    }
    int l[N],r[N],pl[N],pr[N];
    int fa[N];
    void clear(){
        for(int i=0;i<n;i++) fa[i]=i;
    }
    int Find(int x){
        return x==fa[x]?x:(fa[x]=Find(fa[x]));
    }
    void merge(int x,int y){
        fa[Find(x)]=Find(y);
    }
    std::vector<int> solve(int nn){
        n=nn;
        for(int i=0;i<n;i++){
            pre[i]=ask(0,i);
            if(pre[i]==0){
                for(int j=0;j<=i;j++) suf[j]=0;
                for(int j=i+1;j<n;j++){
                    pre[j]=0;
                    suf[j]=ask(j,n-1);
                }
                break;
            }
        }
        for(int i=0;i<n;i++){
            l[i]=0,r[i]=n-1,pl[i]=0,pr[i]=n-1;
        }
        for(int i=0;i<n;i++){
            int x=pre[i];
            r[x]=std::min(r[x],i);
            if(x) pl[x-1]=std::max(pl[x-1],i+1);
        }
        for(int i=0;i<n;i++){
            int x=suf[i];
            l[x]=std::max(l[x],i);
            if(x) pr[x-1]=std::min(pr[x-1],i-1);
        }
        for(int i=n-2;i>=0;i--)
            pl[i]=std::max(pl[i],pl[i+1]),pr[i]=std::min(pr[i],pr[i+1]);
        std::vector<int>res;
        res.resize(n);
        clear();
        for(int i=0;i<n;i++){
            l[i]=std::max(l[i],pl[i]),r[i]=std::min(r[i],pr[i]);
            int cur=Find(l[i]);
            res[cur]=i;
            if(cur<n) merge(cur,cur+1);
        }
        return res;
    }
}
void init(int c,int t){
}
std::vector<int> perm(int n){
    return MySelf::solve(n);
}
