#include"perm.h"
#include<bits/stdc++.h>
namespace JZQ{
    using namespace std;
    typedef long long ll;
    typedef pair<int,int> pii;
    typedef pair<int,ll> pil;
    typedef pair<ll,int> pli;
    typedef pair<ll,ll> pll;
    template<typename T>
    void chkmin(T &x,const T &y){x=min(x,y);}
    template<typename T>
    void chkmax(T &x,const T &y){x=max(x,y);}
    const int inf=0x3f3f3f3f;
    const ll infll=0x3f3f3f3f3f3f3f3f;
    const int N=30005;
    int pre[N],suf[N],L[N],R[N],vis[N];
    void init(int c,int t){}
    vector<int> perm(int n){
        vector<int> ans(n);
        for(int i=0;i<n;i++) vis[i]=0,L[i]=0,R[i]=n-1;
        int pos=0;
        for(int i=n-1;i>0;i--){
            suf[i]=query(0,i-1);
            if(!suf[i]){
                pos=i;
                break;
            }
        }
        for(int i=0;i<=pos;i++) suf[i]=0;
        for(int i=pos;i<n;i++) pre[i]=0;
        for(int i=0;i<pos;i++) pre[i]=query(i+1,n-1);
        for(int i=1;i<n;i++){
            vis[suf[i]]=1;
            for(int j=suf[i-1];j<suf[i];j++) R[j]=i-1;
        }
        for(int i=n-2;i>=0;i--){
            vis[pre[i]]=1;
            for(int j=pre[i+1];j<pre[i];j++) L[j]=i+1;
        }
        for(int i=0;i<n;i++) L[suf[i]]=R[suf[i]]=i;
        for(int i=n-1;i>=0;i--) L[pre[i]]=R[pre[i]]=i;
        set<int> st;
        for(int i=0;i<n;i++) st.insert(i);
        for(int i=0;i<n;i++){
            if(vis[i]) ans[L[i]]=i,st.erase(L[i]);
            else{
                auto it=st.lower_bound(L[i]);
                ans[*it]=i;
                st.erase(it);
            }
        }
        return ans;
    }
}
void init(int c,int t){JZQ::init(c,t);}
std::vector<int> perm(int n){return JZQ::perm(n);}