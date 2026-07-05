#include<bits/stdc++.h>
#define LL long long
#define rep(i,X,Y) for(int i=(X);i<=(Y);i++)
#define Rep(i,X,Y) for(int i=(X);i<(Y);i++)
#define per(i,X,Y) for(int i=(X);i>=(Y);i--)
using namespace std;
int n,k;
int calc(int x) {
    int ans=0;
    rep(i,1,min(x,n-1)) {
        ans+=x-i+1;
    }
    return ans;
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int c,T=0; cin>>c>>T;
    while(T--) {
        string s;
        cin>>n>>k>>s;
        if(calc(n)>k) {
            cout<<"Impossible\n";
        } else {
            while(k>0) {
                int res=1;
                rep(i,1,k) {
                    if(calc(i)>k) break;
                    else res=i;
                }
                k-=calc(res);
                rep(i,1,res) cout<<0;
                cout<<1;
            }
            cout<<'\n';
        }
    }
    return 0;
}