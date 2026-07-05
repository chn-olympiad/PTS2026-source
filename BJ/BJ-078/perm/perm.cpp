#include<bits/stdc++.h>
#include"perm.h"
#define pb push_back
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define per(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
typedef vector<int> arr;
int Case,T;
constexpr int N=3e4+5;
void init(int c,int t){
    Case=c,T=t;
}
namespace A{
    int mex[N];
    bool used[N];
    arr mian(int n){
        rep(i,1,n-1)mex[i]=query(0,i);
        arr ans(n);
        mex[0]=1;
        memset(used,0,sizeof(used));
        rep(i,1,n-1){
            if(mex[i]==mex[i-1])continue;
            int x=mex[i-1];
            ans[i]=x;
            used[x]=1;
        }
        for(int i=1,j=1;i<=n-1;i++){
            if(used[i])continue;
            while(j<n-1&&ans[j]!=0)j++;
            ans[j]=i;
        }
        return ans;
    }
}
namespace B{
    arr mian(int n){
        arr ans(n);
        int l=0,r=n-1;
        while(l<r){
            int mid=l+r>>1;
            int res=query(l,mid);
            if(res==0)l=mid+1;
            else r=mid;
        }
        ans[l]=0;
        int L=l,R=r;
        rep(i,1,n-1){
            int dir=-1;
            if(L==0)dir=1;
            if(R==n-1)dir=0;
            if(dir==-1){
                int res=query(L-1,R);
                if(res==i)dir=1;
                else dir=0;
            }
            if(dir==0)ans[--L]=i;
            else ans[++R]=i;
        }
        return ans;
    }
}
namespace ord{
    arr mian(int n){
        arr ans(n);
        int l=0,r=n-1;
        while(l<r){
            int mid=l+r>>1;
            int res=query(l,mid);
            if(res==0)l=mid+1;
            else r=mid;
        }
        ans[l]=0;
        int L=l,R=r;
        set<int> s;
        rep(i,1,n-1){
            bool res1,res2=(query(L,n-1)!=i);
            if(!res2){
                l=0,r=L-1;
                while(l<r){
                    int mid=l+r+1>>1;
                    int tmp=query(mid,R);
                    if(tmp==i)r=mid-1;
                    else l=mid;
                }
                // if(ans[l])cout<<l<<" !\n";
                ans[l]=i;
                per(j,L-1,l+1)s.insert(j);
                L=l;
            }
            else{
                res1=(query(0,R)!=i);
                if(!res1){
                    l=R+1,r=n-1;
                    while(l<r){
                        int mid=l+r>>1;
                        int tmp=query(L,mid);
                        if(tmp==i)l=mid+1;
                        else r=mid;
                    }
                    // if(ans[l])cout<<l<<" @\n";
                    ans[l]=i;
                    rep(j,R+1,l-1)s.insert(j);
                    R=l;
                }
                else{
                    int pos=*s.begin();
                    s.erase(pos);
                    // if(ans[pos])cout<<pos<<' '<<i<<" #\n";
                    ans[pos]=i;
                }
            }
            // if(i==63)cout<<res1<<" "<<res2<<" %\n";
            // if(i==62){rep(j,0,n-1)cout<<ans[j]<<" ";cout<<"\n";}
        }
        return ans;
    }
}
arr perm(int n){
    if(Case==9||Case==10)return A::mian(n);
    if(Case==11||Case==12)return B::mian(n);
    return ord::mian(n);
}