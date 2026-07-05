#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int C,n;
void init(int c, int t){
    C=c;
}
const int MAXN=30010;
int a[MAXN],b[MAXN];
map<pair<int,int>,int> mp;
int p0,qcnt=0;
map<int,int> mpR;
int ask(int l,int r,int fl=1){
    if(p0!=-1&&(r<p0||l>p0))return 0;
    if(mp.count({l,r}))return mp[{l,r}];
    // if(r==n-1){
    //     int L=1,R=n;
    //     auto it=mpR.lower_bound(l);
    //     if(it!=mpR.end())L=it->second;
    //     if(it!=mpR.begin())R=prev(it)->second;
    //     if(L==R)return L;
    // }
    qcnt+=fl;
    int res=query(l,r);
    // if(r==n-1)mpR[l]=res;
    return mp[{l,r}]=res;
}
void solve1(int l,int r,int L,int R){
    if(L==R){
        for(int i=l;i<=r;++i)a[i]=L;
        return;
    }
    int mid=l+r>>1;
    a[mid]=ask(0,mid);
    if(l<=mid-1)solve1(l,mid-1,L,a[mid]);
    if(mid+1<=r)solve1(mid+1,r,a[mid],R);
}
void solve2(int l,int r,int L,int R){
    if(L==R){
        for(int i=l;i<=r;++i)b[i]=L;
        return;
    }
    int mid=l+r>>1;
    b[mid]=ask(mid,n-1);
    if(l<=mid-1)solve2(l,mid-1,b[mid],R);
    if(mid+1<=r)solve2(mid+1,r,L,b[mid]);
}
vector<int> perm(int N){
    // printf("N %d\n",N);
    n=N;qcnt=0;
    mp.clear();mpR.clear();
    mp[{0,n-1}]=n;p0=-1;
    vector<int> ans(n);
    solve1(0,n-1,0,n);
    int L=0,R,V,nV;while(a[L]==0)++L;R=L;V=1;
    ans[L]=0;vector<int> pos;
    mp[{L,L}]=1;p0=L;
    // cerr<<"qcnt "<<p0<<" "<<L<<endl;
    // cerr<<"qcnt "<<qcnt<<endl;
    // solve2(0,n-1,1,n);
    while(L>0||R<n-1){
        if(a[R]!=V){
            int k;
            for(k=0;k<=19;++k)if((L-(1<<k)>=0)&&ask(L-(1<<k),R)==V){
                L-=1<<k;
                for(int j=0;j<1<<k;++j)pos.emplace_back(L+j);
            }else break;
            for(k-=1;k>=0;--k)if((L-(1<<k)>=0)&&ask(L-(1<<k),R)==V){
                L-=1<<k;
                for(int j=0;j<1<<k;++j)pos.emplace_back(L+j);
            }
            L-=1;
            ans[L]=V;
            nV=pos.size()?ask(L,R):V+1;
            for(int i=V+1;i<=nV-1;++i){
                ans[pos.back()]=i;
                pos.pop_back();
            }
            V=nV;
        }else{
            while(1){
                ++R;
                if(a[R]==V){
                    pos.emplace_back(R);
                }else{
                    ans[R]=V;      
                    nV=pos.size()?ask(L,R):V+1;
                    for(int i=V+1;i<=nV-1;++i){
                        ans[pos.back()]=i;
                        pos.pop_back();
                    }
                    V=nV;
                    break;
                }
            }

        }
    }
    // cerr<<"qcnt "<<qcnt<<endl;
    // printf("n %d\n",ans.size());
    // printf("a: ");for(int i=0;i<n;++i)printf("%d ",a[i]);puts("");
    // printf("b: ");for(int i=0;i<n;++i)printf("%d ",b[i]);puts("");
    // printf("ans: ");for(int i=0;i<n;++i)printf("%d ",ans[i]);puts("");
    return ans;   
}
