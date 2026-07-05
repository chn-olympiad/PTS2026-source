#include<iostream>
#include<cstdio>
#include<algorithm>
#include<vector>
#include<cstring>
#include<queue>
using namespace std;
typedef long long ll;

int c,t;
bool suc=false;


void dfs(vector<int> &now,vector<int> &B,int len,string step) {
    if (suc) return;

    int nlen=now.size();
    if (nlen<len) return;
    else if (nlen==len) {
        bool is_same=true;
        for (int i=0;i<nlen;++i) {
            if (now[i]!=B[i]) {
                is_same=false;
                break;
            }
        }
        if (is_same) {
            cout<<"Yes\n"<<step<<"\n";
            suc=true;
        }
    }
    else {
        vector<int> new1(now.begin(),now.end());
        new1.push_back(new1[0]^new1[1]);
        new1.erase(new1.begin(),new1.begin()+2);
        dfs(new1,B,len,step+"1 ");

        if (suc) return;

        vector<int> new2(now.begin(),now.end());
        new2.insert(new2.begin(),now[nlen-2]^now[nlen-1] );
        new2.erase(new2.end()-2,new2.end());
        dfs(new2,B,len,step+"2 ");
    }
}

void solve() {
    int n,m;
    cin>>n>>m;
    vector<int> a(n);
    vector<int> b(m);

    for (int i=0;i<n;++i) cin>>a[i];
    for (int i=0;i<m;++i) cin>>b[i];

    if (n==m) {
        bool is_same=true;
        for (int i=0;i<n;++i) {
            if (a[i]!=b[i]) {
                is_same=false;
                break;
            }
        }
        if (is_same=true) cout<<"Yes\n\n";
        else cout<<"No\n";
        return ;
    }
        suc=false;
        dfs(a,b,m,"");
        if (!suc) cout<<"No\n";
    
}

int main () {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);

    cin>>c>>t;
    while (t--) {
        solve();
    }

    return 0;
}

//it's a rude code LMAO
//thk for OI 
//thk for my coach
//thk for every OI_friend  
//thk to myself
//it's my honour

//---L_babe_B