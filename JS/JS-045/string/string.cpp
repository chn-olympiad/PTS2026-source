#include<bits/stdc++.h>
using namespace std;
const int N = 1e6 + 5;
const int M = 60;
int n,k;
string s;
int calc(string ss){
    int ans = 0,m = ss.size();
    if(m*(m+1)<k*2) return 0;
    for(int i=0;i<m;++i){
        for(int j=0,t=i;j<n && t<m;++j,++t){
            if(ss[t]>s[j]) break;
            if(ss[t]<s[j]){
                ans += m - t;
                break;
            }
            if(j!=n-1) ans++;
        }
        if(ans>k) return ans;
    }
    return ans;
}
int cc(int len){
    int ans = 0;
    for(int i=1;i<=len;++i) ans += min(n-1,len-i+1);
    return ans;
}
void sol(){
    for(int i=n;;++i){
        int cur = cc(i);
        if(cur==k){
            for(int j=0;j<i;++j) cout<<0;
            cout<<'\n';
            return;
        }
        if(cur>k){
            cout<<"Impossible\n";
            return;
        }
    }
}
int C;
void solve(){
    cin>>n>>k>>s;
    bool ok = 1;
    for(int i=0;i<n;++i){
        ok &= (s[i]=='0');
    }
    if(ok){
        sol();
        return;
    }
    string ans;
    int cnt = 1e9;
    int mx = 10;
    if(C>=16) mx = 9;
    if(C>=19) mx = 8;
    for(int ll=0;ll<=mx;++ll){
        if(ll+s.size()>=cnt) break;
        for(int i=0;i<(1<<ll);++i){
            for(int j=0;j<=ll;++j){
                string l,r;
                for(int x=0;x<=min(j,ll-1);++x){
                    if(i&(1<<x)) l += '1';
                    else l += '0';
                }
                for(int x=j+1;x<ll;++x){
                    if(i&(1<<x)) r += '1';
                    else r += '0';
                }
                string t = l + s + r;
                for(int x=0;x<M;++x){
                    if(calc(t)>k || t.size()>=cnt) break;
                    string cur = t;
                    for(int y=0;y<M;++y){
                        if(cur.size()>=cnt) break;
                        int tt = calc(cur);
                        if(tt==k){
                            cnt = cur.size();
                            ans = cur;
                            break;
                        }
                        if(tt>k) break;
                        while(tt+cur.size()+1<=k && y+1<M && cur.size()<cnt){
                            cur += "0";
                            tt += cur.size() + 1;
                            y++;
                        }
                    }
                    t = "0" + t;
                }
            }
        }
    }
    if(cnt<1e8) cout<<ans<<'\n';
    else cout<<"Impossible\n";
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int t;
    cin>>C>>t;
    while(t--) solve();
    return 0;
}
