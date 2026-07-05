#include<bits/stdc++.h>
using namespace std;
#define int long long
#define Max(a,b) (a>b?a:b)
#define mid ((l+r>>1)+1)
#define siz Max(0,mid-n+1)
string s,t,ans;
int T,n,k,flag;
void dfs(int now){
    if(now>15) return ;
    int num=0,f=0;
    for(int i=0;i<now-1;++i){
        if(t.substr(i,n)==s) f=1;
        for(int j=i;j<now-1;++j){
            if(t.substr(i,j-i+1)<s) ++num;
        }
    }
    // cout<<now<<' '<<t.substr(0,now-1)<<' ';
    // cout<<f<<' '<<num<<'\n';
    if(f && num==k && ans.size()>now) ans=t.substr(0,now-1),flag=1;
    t[now-1]='0';dfs(now+1);
    t[now-1]='1';dfs(now+1);
}
signed main(){
    ios::sync_with_stdio(false),cin.tie(0);
    freopen("string.in","r",stdin),freopen("string.out","w",stdout);
    cin>>T>>T;
    while(T--){
        cin>>n>>k>>s;
        if(n<=15 && k<=200){
            flag=0,t="000000000000000",ans="0000000000000000000000000000000000";
            dfs(1);
            if(!flag) cout<<"Impossible\n";
            else cout<<ans<<'\n';
        }
        else{
            int on=1,ze=1;
            for(int i=0;i<n;++i){
                if(s[i]!='0') ze=0;
                if(s[i]!='1') on=0;
            }
            if(ze){
                if(n*(n+1)/2>k) cout<<"Impossible\n";
                else{
                    while(k>0){
                        int l=1,r=100000;
                        while(l<r){
                            cerr<<l<<' '<<r<<' '<<mid<<' '<<1ll*mid*(mid+1)/2-1ll*siz*(siz+1)/2<<'\n';
                            if(1ll*mid*(mid+1)/2-1ll*siz*(siz+1)/2>k) r=mid-1;
                            else l=mid;
                        }
                        for(int i=1;i<=l;++i) cout<<'0';
                        l=r=l-1,k-=mid*(mid+1)/2-siz*(siz+1)/2;
                        // cout<<'\n'<<mid<<' '<<siz<<' '<<mid*(mid+1)/2-siz*(siz+1)/2<<' '<<k<<'\n';
                        if(k>0) cout<<'1';
                    }
                    cout<<'\n';
                }
            }
        }
    }
    return 0;
}