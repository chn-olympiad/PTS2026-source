#include "perm.h"
#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define FRR(file) freopen(file,"r",stdin)
#define FRW(file) freopen(file,"w",stdout)
#define TIMESTAMP cerr<<fixed<<setprecision(3)<<(double)clock()/CLOCKS_PER_SEC<<"s"<<endl;
#define _rep(i,a,b) for (int i=(a);i<=(b);++i)
#define _rrep(i,a,b) for (int i=(a);i>=(b);--i)
#define _reps(i,a,b,c) for (int i=(a);i<=(b);c)
#define _rreps(i,a,b,c) for (int i=(a);i>=(b);c)
#define _graph(i,u) for (int i=h[u];~i;i=ne[i])
#define _iter(it,a) for (auto it=(a).begin();it!=(a).end();++it)
#define _riter(it,a) for (auto it=(a).rbegin();it!=(a).rend();++it)
#define i32 signed
#define u32 unsigned
#define i64 long long
#define u64 unsigned long long

typedef pair<int,int> pii;

const int N=30005;

int cc,T;
vector<int> ans;
queue<int> q;
int lt[N],rt[N];
bool flagl[N];

void init(int c,int t) {
    cc=c,T=t;
}

vector<int> perm(int n) {
    ans.clear();
    while (!q.empty()) q.pop();
    _rep(i,0,n-1) ans.emplace_back(-1),lt[i]=0,rt[i]=n-1,flagl[i]=0;
    int L=0,R=n-1;
    while (L<R) {
        int mid=L+R>>1;
        if (query(0,mid)) R=mid;
        else L=mid+1;
    }
    int pos0=R;
    ans[pos0]=0;
    if (cc==11 || cc==12) {
        int l=pos0,r=pos0,cur=0;
        while (cur<n-1) {
            cur++;
            if (r==n-1 || (l && query(l-1,r)==cur+1)) ans[--l]=cur;
            else ans[++r]=cur;
        }
        return ans;
    }
    int l=pos0,r=pos0,cur=0,las=1;
    while (cur<n-1) {
        cur++;
        if (las>cur) { // mid
            // cerr<<"pass: "<<cur<<endl;
            int p=q.front(); q.pop();
            ans[p]=cur;
        } else {
            int nex=las;
            int le;
            if (!flagl[cur]) {
                le=query(0,r);
                _rep(i,cur,le-1) flagl[i]=true;
            }
            // cerr<<"to search "<<cur<<": "<<lt[cur]<<" "<<rt[cur]<<", "<<le<<endl;
            if (flagl[cur]) { // left
                int L=0,R=l-1;
                L=max(L,lt[cur]);
                R=min(R,rt[cur]);
                // cerr<<"search "<<cur<<" in "<<L<<" "<<R<<endl;
                // cerr<<"test: "<<lt[cur]<<" "<<rt[cur]<<endl;
                while (L<R) {
                    int mid=(L+R>>1)+1;
                    int ret=query(mid,n-1);
                    _rep(i,cur+1,ret-1) lt[i]=max(lt[i],mid);
                    if (ret>cur) L=mid,nex=ret;
                    else R=mid-1;
                }
                ans[L]=cur;
                _rep(i,L+1,l-1) q.emplace(i);
                l=L;
            } else { // right
                int L=r+1,R=n-1;
                L=max(L,lt[cur]);
                R=min(R,rt[cur]);
                // cerr<<"search "<<cur<<" in "<<L<<" "<<R<<endl;
                // cerr<<"test: "<<lt[cur]<<" "<<rt[cur]<<endl;
                while (L<R) {
                    int mid=L+R>>1;
                    int ret=query(0,mid);
                    _rep(i,cur+1,ret-1) rt[i]=min(rt[i],mid);
                    if (ret>cur) R=mid,nex=ret;
                    else L=mid+1;
                }
                ans[R]=cur;
                _rep(i,r+1,R-1) q.emplace(i);
                r=R;
            }
            // cerr<<"nex: "<<nex<<endl;
            las=query(l,r);
            // cerr<<"new las: "<<las<<endl;
        }
    }
    // cout<<"test out: ";
    // _rep(i,0,n-1) cout<<ans[i]<<" ";
    // putchar(10);
    return ans;
}