#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll c,T,n,k,mina;
string str,ans;
unordered_map<string,bool> mp,re;
bool check(string a,string b){
    if(a==b) return false;
    ll maxn=min(a.size(),b.size());
    for(ll i=0;i<min(a.size(),b.size());i++) if(a[i]!=b[i]) return a[i]<b[i];
    return a.size()<b.size();
}
ll Getnum(string s){
    ll len=s.size(),sum=0;
    for(ll i=0;i<len;i++){
        string cur="";
        for(ll l=1;i+l-1<len;l++){
            cur.push_back(s[i+l-1]);
            sum+=check(cur,str);
        }
    }
    return sum;
}
void dfs(ll dep,string cur){
    if(dep>15) return;
    if(mp[cur]) return;
    mp[cur]=true;
    ll sumk=Getnum(cur);
    if(sumk>k) return;
    if(sumk==k){
        if(dep<mina) mina=dep,ans=cur;
        return;
    }
    dfs(dep+1,cur+"0");
    dfs(dep+1,cur+"1");
    dfs(dep+1,"0"+cur);
    dfs(dep+1,"1"+cur);
}
ll v[105],w[105],dp[5005],pre[5005];
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
    cin >> c >> T;
    if(c<=3){
        for(;T--;){
            cin >> n >> k >> str;
            mina=INT_MAX;
            ans="Impossible";
            mp=re;
            dfs(n,str);
            cout << ans << '\n';
        }
        return 0;
    }
    if(c<=6){
        for(;T--;){
            cin >> n >> k >> str;
            k-=n*(n+1)/2-1;
            if(k<0){
                cout << "Impossible\n";
                continue;
            }
            cout << str;
            v[1]=1,w[1]=n-1;
            memset(pre,0,sizeof pre);
            memset(dp,0x3f,sizeof dp);dp[0]=0;
            for(ll i=2,tmp=1;i<=n;i++) w[i]=tmp,v[i]=i,tmp+=i;
            for(ll i=1;i<=n;i++)
                for(ll j=w[i];j<=k;j++)
                    if(dp[j-w[i]]+v[i]<dp[j]){
                        dp[j]=dp[j-w[i]]+v[i];
                        pre[j]=j-w[i];
                    }
            ll las=k,del=1;
            vector<ll> deal;
            do{
                del=dp[las]-dp[pre[las]];
                if(!del) break;
                if(del==1) cout << '0';
                else deal.push_back(del);
                las=pre[las];
            }while(del);
            for(auto&&i:deal){
                cout << '1';
                for(ll j=1;j<i;j++) cout << '0';
            }
            cout << '\n';
        }
        return 0;
    }
    return 0;
}
