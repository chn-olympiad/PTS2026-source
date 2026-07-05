#include <bits/stdc++.h>

#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define rep_(i,l,r) for(int i=(l);i<(r);i++)
#define per(i,l,r) for(int i=(r);i>=(l);i--)
#define pb(x) push_back(x);
#define sz(s) ((int)s.size())
#define all(s) s.begin(),s.end()

using namespace std;

void inline solve(int C);

signed main(){

    ios::sync_with_stdio(false);
    cin.tie(0),cout.tie(0);

    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    int C=0,T=1;
    
    cin >> C;
    cin >> T;

    while(T--) solve(C);

    return 0;
}

int n,m;
vector<int> a,b,c;

void inline solve(int C){
    cin >> n >> m;
    a.clear(),b.clear();
    rep(i,1,n){
        int x;
        cin >> x;
        a.pb(x);
    }
    rep(i,1,m){
        int x;
        cin >> x;
        b.pb(x);
    }

    if(n==m){
        if(a==b) cout << "Yes" << endl << endl;
        else cout << "No" << endl;
        return;
    }

    rep_(mask,0,1<<(n-m)){
        c=a;
        rep_(i,0,n-m){
            if(mask>>i&1){
                int x=c[0]^c[1];
                c.erase(c.begin());
                c.erase(c.begin());
                c.pb(x);
            }else{
                int x=c[sz(c)-1]^c[sz(c)-2];
                c.pop_back();
                c.pop_back();
                c.insert(c.begin(),x);
            }
        }
        if(b==c){
            cout << "Yes" << endl;
            rep_(i,0,n-m){
                if(mask>>i&1){
                    cout << 1 << " ";
                }else{
                    cout << 2 << " ";
                }
            }
            cout << endl;
            return;
        }
    }
    cout << "No" << endl;
}