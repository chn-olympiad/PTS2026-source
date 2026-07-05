#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf=1e9;
const ll INF=1e18;

int count(string s,string t){
    int n=t.length(),cnt=0;
    for (int l=1; l<=n; l++){
        for (int r=l; r<=n; r++){
            string x=t.substr(l-1,r-l+1);
            if (x<s)cnt++;
        }
    }
    return cnt;
}

bool judge(string s,string t){
    int n=t.length(),n1=s.length();
    for (int l=1; l+n1-1<=n; l++){
        string x=t.substr(l-1,n1);
        if (x==s)return true;
    }
    return false;
}

void solve(){
    int n,K;
    string s;
    cin>>n>>K>>s;
    vector<vector<string>> v(16);
    string x="";
    function <void(int,int)>dfs=[&](int now,int cnt){
        if (now==cnt){
            v[now].push_back(x);
            return;
        }auto t=x;
        x+='0';
        dfs(now+1,cnt);
        x=t;
        x+='1';
        dfs(now+1,cnt);
        return;
    };
    for (int i=0; i<=15; i++){
        x="";
        dfs(0,i);
    }
    for (int i=n; i<=15; i++){
        auto k=v[i].size();
        for (int j=0; j<k; j++){
            if (judge(s,v[i][j])&&count(s,v[i][j])==K){
                cout<<v[i][j]<<"\n";
                return;
            }
        }
    }
    cout<<"Impossible\n";
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    int __,_;cin>>__>>_;
    while (_--)solve();
    return 0;
}