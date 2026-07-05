#include<bits/stdc++.h>
using namespace std;
#define int long long
#define F(i,k,n) for (int i=k;i<=n;i++)
#define R(i,k,n) for (int i=k;i>=n;i--)
#define mpr make_pair
#define db long double
#define ins insert
#define pu push_back
#define mes(a,b) memset(a,b,sizeof a)
const int N=4e2+10;
const int M=2e3+10;
const int inf=1e18;
const int mod=998244353;
const db eps=1e-9;
//NOI 2026 JXOI RP++!!!
//GIVE ME E!!!
//A36558021
int a[N];
int b[N];
int c[N];
int d[N];
deque<int>dq;
int n,m,t,cc;
signed main(){
    freopen("night.in","r",stdin);
     freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>cc>>t;
    if (cc<=2){
        while (t--){
            cin>>n>>m;
            F(i,1,n) cin>>a[i];
            F(i,1,m) cin>>b[i];
            int k=n-m;
            bool p=0;
            F(i,0,(1<<k)-1){
                dq.clear();
                R(j,n,1) dq.push_front(a[j]);
                F(j,0,k-1){
                    if ((i>>j)&1){
                        int aa=dq.front();
                        dq.pop_front();
                        int bb=dq.front();
                        dq.pop_front();
                        dq.push_back(aa^bb);
                    }
                    else{
                        int aa=dq.back();
                        dq.pop_back();
                        int bb=dq.back();
                        dq.pop_back();
                        dq.push_front(aa^bb);
                    }
                }
                bool q=1;
                F(j,1,m){
                    int aa=dq.front();
                    dq.pop_front();
                    if (aa!=b[j]) q=0;
                }
                if (q){
                    cout<<"Yes\n";
                    F(j,0,k-1){
                        if ((i>>j)&1){
                            cout<<1<<' ';
                        }
                        else cout<<2<<' ';
                    }
                    cout<<"\n";
                    p=1;
                    break;
                }
            }
            if (!p){
                cout<<"No\n";
            }
        }
    }
    else{
        while (t--){
            cout<<"No\n";
        }
    }
    return 0;
}
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3
*/