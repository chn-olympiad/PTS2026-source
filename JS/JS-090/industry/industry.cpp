#include <bits/stdc++.h>

#define pii pair<int,int>
#define fi first
#define se second
#define mp(x,y) make_pair(x,y)
#define rep(i,l,r) for(int i=(l);i<=(r);i++)
#define pb(x) push_back(x)
#define all(s) s.begin(),s.end()

using namespace std;

void inline solve(int C);

signed main(){

    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);

    //freopen("","r",stdin);
    //freopen("","w",stdout);
    
    srand(time(0));
    int C=0,T=1;
    
    cin >> C;
    cin >> T;

    cout << C << " " << T << endl;

    while(T--) solve(C);

    return 0;
}

const int N=3e4+10;

deque<int> dq;
int p[N];

void inline solve(int C){
    int n=100;
    cout << n << endl;
    rep(i,0,n-1) p[i]=i;
    random_shuffle(p,p+n);
    rep(i,0,n-1) cout << p[i] << " ";
    cout << endl;
    return;
    /*rep(i,0,n-1){
        if(i%2) dq.pb(i);
        else dq.push_front(i);
    }
    while(!dq.empty()){
        cout << dq.front() << " ";
        dq.pop_front();
    }*/
}