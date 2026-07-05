#include "perm.h"
#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define dep(i,r,l) for(int i=r;i>=l;i--)
constexpr int N=3e4+5;
template<class T1,class T2>void cmax(T1&x,T2 y){
    x=x>y?x:y;
}
template<class T1,class T2>void cmin(T1&x,T2 y){
    x=x<y?x:y;
}
template<class T>T cabs(T x){
    return x>-x?x:-x;
}
using namespace std;
using pii=pair<int,int>;
int sub,tt;
bool vis[N];
int R[N],L[N];
int rk[N];
void init(int c,int t){
    sub=c,tt=t;
}
int check0(int l,int r){
    int ans;
    while(l<=r){
        int mid=l+1>>1;
        if(query(l,mid)!=0)r=mid-1,ans=mid;
        else l=mid+1;
    }
    return ans;
}
priority_queue<pii,vector<pii>,greater<pii> >pq;
vector<pii>modify[N];
namespace spA{
    vector<int> solve(int n){
        vector<int> cur(n);
        rep(i,0,n-1)vis[i]=0,cur[i]=-1,R[i]=0,rk[i]=i;
        cur[0]=0;
        int pre=1;
        vis[0]=1;
        rep(i,1,n-1){
            int k=query(0,i);
            if(k!=pre){
                cur[i]=pre,vis[pre]=1;
                rep(j,pre+1,k-1){
                    R[j]=i-1;
                }
                pre=k;
            }
        }
        sort(rk,rk+n,[&](int x,int y){
            return vis[x]!=vis[y]?vis[x]<vis[y]:R[x]<R[y];
        });
        int pos=0;
        rep(i,0,n-1)if(cur[i]==-1)cur[i]=rk[pos++];
        return cur;
    }
}
namespace spB{
    vector<int> solve(int n){
        vector<int>cur(n);
        rep(i,0,n-1)cur[i]=-1;
        int k0;
        rep(i,0,n-1){
            if(query(i,i)==1){
                cur[i]=0,k0=i;
            }
        }
        int l=k0,r=k0,pos=0,preq=1;
        while(0<l||r<n-1){
            if(l<=0)cur[++r]=++pos;
            else if(r>=n-1)cur[--l]=++pos;
            else{
                int ql=query(l-1,r);
                int qr=query(l,r+1);
                if(ql==preq+1){
                    preq=ql;
                    cur[--l]=++pos;
                }
                else{
                    preq=qr;
                    cur[++r]=++pos;
                }
            }
        }
        return cur;
    }
}
namespace spbl{
    int ques(int l,int r){
        if(l<=r)return query(l,r);
        return query(r,l);
    }
    vector<int> solve(int n){
        vector<int>cur(n);
        rep(i,0,n-1)cur[i]=-1,vis[i]=0,L[i]=R[i]=0;
        int k0;
        rep(i,0,n-1)if(ques(i,i)==1)k0=i,cur[i]=0,vis[0]=1;
        int pl=k0,pr=k0,pre=1;
        while(0<pl||pr<n-1){
            if(pl==0||query(0,pr)==pre){
                int l=pr+1,r=n-1,ans;
                while(l<=r){
                    int mid=l+r>>1;
                    if(query(pl,mid)!=pre)ans=mid,r=mid-1;
                    else l=mid+1;
                }
                int kp=query(pl,ans);
                cur[ans]=pre,vis[pre]=1;
                rep(i,pre+1,kp-1){
                    L[i]=pl+1,R[i]=ans-1;
                }
                pr=ans,pre=kp;
            }
            else{
                int l=0,r=pl-1,ans;
                while(l<=r){
                    int mid=l+r>>1;
                    if(query(mid,pr)!=pre)ans=mid,l=mid+1;
                    else r=mid-1;
                }
                int kp=query(ans,pr);
                cur[ans]=pre,vis[pre]=1;
                rep(i,pre+1,kp-1){
                    L[i]=ans+1,R[i]=pr-1;
                }
                pl=ans,pre=kp;
            }
        }
        while(!pq.empty())pq.pop();
        rep(i,0,n-1)if(!modify[i].empty())modify[i].clear();
        rep(i,0,n-1){
            if(vis[i])continue;
            modify[L[i]].emplace_back(R[i],i);
        }
        rep(i,0,n-1){
            for(auto it:modify[i]){
                pq.push(it);
            }
            if(cur[i]!=-1||pq.empty())continue;
            cur[i]=pq.top().second;
            pq.pop();
        }
        return cur;
    }
}
vector<int> perm(int n){
    if(sub<=8)return spbl::solve(n);
    if(9<=sub&&sub<=10)return spA::solve(n);
    if(11<=sub&&sub<=12)return spB::solve(n);
    return spbl::solve(n);
}