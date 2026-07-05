#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace __gnu_pbds;
using namespace std;
#define gc getchar_unlocked
#define pc putchar_unlocked
#define int long long
#define rep(i,b,e) for(int i=(b);i<=(e);i++)
#define all(x) x.begin(),x.end()
#define repi(x) for(auto it:x)
int tst;
int n,k;
string s;
string ans;
int mn;
bool sub(string&x,string&y){
    if(x.size()>y.size())return 0;
    rep(i,0,(int)y.size()-x.size())
        if(y.substr(i,x.size())==x)return 1;
    return 0;
}
bool check(string&x){
    if(!sub(s,x))return 0;
    int cnt=0;
    rep(i,0,(int)x.size()-1){
        rep(j,1,(int)x.size()-i){
            cnt+=(x.substr(i,j)<s);
        }
    }
    return cnt==k;
}
bool dfs(){
    if(ans.size()>15)return 0;
    if(ans.size()&&check(ans)){mn=ans.size();return 1;}
    ans+='0';if(dfs())return 1;ans.pop_back();
    ans+='1';if(dfs())return 1;ans.pop_back();
    return 0;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0);
    int T;cin>>tst>>T;
    while(T--){
        cin>>n>>k;
        cin>>s;
        if(tst<=3){
            mn=1e18,ans.clear();
            dfs();
            if(mn==1e18)cout<<"Impossible"<<'\n';
            else cout<<ans<<'\n';
        }
        else{
            if(tst<=6){
                int now=n*(n+1)/2-1;
                if(now>k){cout<<"Impossible"<<'\n';continue;}
                string ans=s;int pre=n;
                while(now<k){
                    if(now+min(pre+1,n-1)>k){pre=0;ans+='1';}
                    now+=min(pre+1,n-1);ans+='0';pre++;
                }
                cout<<ans<<'\n';
            }
            else{
                cout<<"Impossible"<<'\n';
            }
        }
    }

    return 0;
}
