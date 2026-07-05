#include <bits/stdc++.h>

using namespace std;

using ll = long long;

const int N = 255;

int n,m,a[N],b[N];

vector<int> cur,ans,vc;
void dfs(int len){
    if (len==m){
        bool fl=1;
        for (int i=1; i<=m; i++){
            fl&=(vc[i-1]==b[i]);
        }
        if (fl){
            ans=cur;
        }
        return;
    }
    vector<int> tmp=vc;
    vector<int> w;
    cur.push_back(1);
    for (int i=2; i<len; i++){
        w.push_back(vc[i]);
    }
    w.push_back(vc[0]^vc[1]);
    vc=w;
    dfs(len-1);
    cur.pop_back();
    cur.push_back(2);
    vc=tmp,w.clear();
    w.push_back(vc[len-1]^vc[len-2]);
    for (int i=0; i<len-2; i++){
        w.push_back(vc[i]);
    }
    vc=w;
    dfs(len-1);
    vc=tmp;
    cur.pop_back();
}
void brt(){
    cur.clear(),ans.clear();
    vc.clear();
    for (int i=1; i<=n; i++){
        vc.push_back(a[i]);
    }
    dfs(n);
    if (ans.size()!=n-m){
        cout<<"No\n";
    }
    else{
        cout<<"Yes\n";
        for (auto u : ans) cout<<u<<" ";
        cout<<"\n";
    }
}

vector<vector<int> > hs;

void solve(){
    cin>>n>>m;
    for (int i=1; i<=n; i++){
        cin>>a[i];
    }
    for (int i=1; i<=m; i++){
        cin>>b[i];
    }
    if (n<=16 && m<=16){
        brt();
        return;
    }
    if (m==1){
        int xr=0;
        for (int i=1; i<=n; i++){
            xr^=a[i];
        }
        if (xr==b[1]){
            cout<<"Yes\n";
            for (int i=1; i<=n-m; i++) cout<<1<<" ";
            cout<<"\n";
        }
        else{
            cout<<"No\n";
        }
        return;
    }
    // m=2
    hs.clear(); // cong gao dao di
    for (int i=1; i<n; i++){
        if (i%3==0 && n%3==0) continue;
        vector<int> ad(n+1,0);
        int fr=n-(3-n%3)+1;
        for (int _=1; _<=i; _++){
            ad[fr]=1;
            fr++;
            if (fr==n+1) fr=1;
        }
        fr=n-(3-n%3)+1-3;
        hs.push_back(ad);
        ad=vector<int>(n+1,0);
        for (int _=1; _<=i; _++){
            ad[fr]=1;
            fr++;
            if (fr==n+1) fr=1;
        }
        hs.push_back(ad);
    }
    int alxr=0;
    for (int i=1; i<=n; i++){
        alxr^=a[i];
    }
    bool fl=0;
    for (auto u : hs){
        int xr=0;
        for (int i=1; i<=n; i++){
            if (u[i]) xr^=a[n-i+1];
        }
        if (xr==b[1] && (alxr^xr)==b[2]){
            fl=1;
            break;
        }
    }
    if (fl){
        cout<<"Yes\n";
        for (int i=1; i<=n-m; i++){
            cout<<1<<" ";
        }
        cout<<"\n";
    }
    else{
        cout<<"No\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin>>c>>t;
    while (t--){
        solve();
    }
    return 0;
}

// wo bu de bu shuo wo zhi hui 12 fen ono

// cheng ren ruo xiao de cun zai, bing bu zu yi rang li xiang wa jie.

/*
- n,m,x,y
- open warnings
- memory limit and array bounds
*/