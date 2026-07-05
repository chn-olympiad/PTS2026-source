#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define MOD 998244353

ll n,k;
char s[250],t[250];

bool comp(ll l,ll r){
    for(int i=0;i<=min(r-l,n-1);i++){
        if(s[1+i]>t[l+i]) return true;//zi chuan xiao yu S
        if(s[1+i]<t[l+i]) return false;
    }
    if(r-l<n-1) return true;
    else return false;
}

bool check(ll l){
    bool ques1=false;
    for(int i=0;i<=l-n;i++){
        for(int j=1;j<=n;j++){
            if(s[j]!=t[i+j]) break;
            if(j==n) ques1=true;
        }
    }
    if(ques1==false) return false;
    ll cnt=0;
    for(int i=1;i<=l;i++){
        for(int j=i;j<=l;j++){
            if(comp(i,j)) cnt++;
        }
    }
    return (cnt==k);
}

bool dfs(ll pos,ll l){
    if(pos>l) return check(l);
    t[pos]='0';
    if(dfs(pos+1,l)) return true;
    t[pos]='1';
    if(dfs(pos+1,l)) return true;
    return false;
}

void solve(){
    cin>>n>>k;
    for(int i=1;i<=n;i++) cin>>s[i];
    for(int i=n;i<=15;i++){
        if(dfs(1,i)){
            for(int j=1;j<=i;j++) cout<<t[j];
            cout<<endl;
            return;
        }
    }
    cout<<"Impossible"<<endl;
    return;
}

int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ll c,T;
    cin>>c>>T;
    while(T--){
        solve();
    }
    fclose(stdin);
    fclose(stdout);
    return 0;
}
