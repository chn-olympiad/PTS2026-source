#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
ll c,T,n,k,lst;
string s,t;
vector<ll> e;
ll calc(ll t){
    if(t<n) return t*(t+1)/2;
    return (n-1)*(t-n+1)+(n-1)*(n)/2;
}
bool tt;
bool chk(string &a,string &b){
    for(int i=0;i<a.size()&&i<b.size();i++)
        if(a[i]!=b[i]) return a[i]<b[i];
    return a.size()<b.size();
}
ll solve(string a){
    ll ans=0;
    for(int i=0;i<a.size();i++){
        string p="";
        for(int j=i;j<a.size();j++){
            p+=a[j];
            if(chk(p,s)) ans++;
            else break;
        }
    }
    return ans;
}
bool OK(string a){
    for(int i=0;i+s.size()-1<a.size();i++)
        if(s==a.substr(i,s.size())) return 1;
    return 0;
}
string ans;
void dfs(ll x){
    // if(tt) return;
    if(x>ans.size()) return;
    if(x>0&&OK(t.substr(0,x))&&solve(t.substr(0,x))==k){
        // cout<<t.substr(0,x)<<"\n";
        // tt=1;return;
        if(x<ans.size()) ans=t.substr(0,x);
        return;
    }
    if(x>0&&solve(t.substr(0,x))>k) return;
    t[x]='0',dfs(x+1),t[x]='1',dfs(x+1);
}
int main(){
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    cin>>c>>T;for(int i=0;i<=15;i++) t+=" ";
    while(T--){
        cin>>n>>k>>s;e.clear();
        bool ok=1;ll mx=0;lst=3000;
        if(1<=c&&c<=3){
            ans=t;
            tt=0;dfs(0);
            if(ans.size()<=15) cout<<ans<<"\n";
            else cout<<"Impossible\n";
        }else if(4<=c&&c<=6){
            while(k){
                ll t=sqrt(k*2);bool flag=0;
                for(ll i=lst;i;i--){
                    ll p=calc(i);
                    if(k>=p){
                        k-=p;flag=1;
                        e.pb(i);mx=max(mx,i);lst=i;
                        break;
                    }
                }
                if(!flag||mx<n){ok=0;break;}
            }
            if(!ok) cout<<"Impossible\n";
            else{
                for(int i=0;i<e.size();i++){
                    for(int j=1;j<=e[i];j++) cout<<"0";
                    if(i+1!=e.size()) cout<<"1";
                }
                cout<<"\n";
            }
        }
    }
    return 0;
}
/*
g++ string.cpp -o t -O2 -fsanitize=undefined
g++ string.cpp -o t -std=gnu++14 -O2 -static
./t
*/