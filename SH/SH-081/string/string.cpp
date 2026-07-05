#include<bits/stdc++.h>
#define ll long long
#define ull unsigned long long
#define cll const ll
#define rep(i,a,b) for(ll i=a;i<=b;++i)
#define Rep(i,a,b) for(ll i=b;i>=a;--i)
#define Set(a,b) memset(a,b,sizeof(a))
#define Cpy(a,b) memcpy(a,b,sizeof(b))
#define all(x) x.begin(),x.end()
using namespace std;
bool _St;
cll N=220,K=3009;
ll n,k,c; string s;
namespace BF{
	bool valid(string t){
		ll sz=t.size();
		bool flg=0; ll cnt=0;
		rep(i,0,sz-1){
			string x="";
			rep(j,i,sz-1){
				x.push_back(t[j]);
				if(s==x)flg=1;
				if(x<s)cnt++;
				if(cnt>k)return 0;
			}
		}
		return flg&&cnt==k;
	}
	void solve(){
		if(valid(s)){ cout<<s<<endl; return; }
		rep(i,n+1,15){
			if(i*(i+1)<k*2)continue;
			ll st=(1<<i)-1;
			rep(s,0,st){
				string t="";
				Rep(j,0,i-1)t.push_back((s>>j&1)+'0');
				if(valid(t)){cout<<t<<endl; return;}
			}
		}
		cout<<"Impossible\n";
	}
}
namespace SpecialA{
	ll x[K],f[K],pre[K];
	void solve(){
		if(n*(n+1)/2-1>k){cout<<"Impossible\n"; return;}
		rep(i,1,n-1)x[i]=i*(i+1)/2;
		rep(i,n,k)x[i]=(n-1)*i-(n-1)*(n-2)/2;
		Set(f,0x3f); f[0]=0;
		rep(i,1,k){
			rep(j,x[i],k){
				ll val=f[j-x[i]]+i;
				if(val<f[j])f[j]=val,pre[j]=i;
			}
		}
		ll ans=1e18,id=0;
		rep(i,n,k){
			if(x[i]>k)break;
			ll val=i+f[k-x[i]];
			if(val<ans)ans=val,id=i;
		}
		rep(i,1,id)putchar('0');
		for(ll j=k-x[id];j;j-=x[pre[j]]){
			putchar('1');
			rep(i,1,pre[j])putchar('0');
		}
		putchar('\n');
	}
}
namespace SpecialB{
	ll sum(ll l,ll r){return (r+l)*(r-l+1)/2;}
	cll M=409;
	ll f[M][M],pre[M][M],pre2[M][M];
	bool OK(ll len){
		ll diff=len*(len+1)/2-k;Set(f,0);
		f[0][0]=1;
		rep(i,1,len-n+1)rep(j,0,diff){
			if(f[i-1][j]){f[i][j]=1, pre[i][j]=i+1, pre2[i][j]=j; continue;}
			Rep(l,1,i){
				if(sum(l,i)>j)break;
				ll x=j-sum(l,i);
				if(f[max(l-n-1,0ll)][x]){f[i][j]=1, pre[i][j]=l, pre2[i][j]=x; break;}
			}
		}
		if(!f[len-n+1][diff])return 0;
		string ans=""; rep(i,1,len)ans.push_back('0');
		vector<pair<ll,ll>> vec;
		for(ll j=len-n+1,k=diff;j;){
			if(pre[j][k]!=j+1)vec.emplace_back(len-j,len-pre[j][k]);
			ll jp=j; if(pre[j][k]!=j+1) j=max(pre[j][k]-n-1,0ll); else j=j-1;
			k=pre2[jp][k];
		}
		for(auto &_:vec)_.first-=n-1;
		for(auto _:vec)rep(i,_.first,_.second)ans[i]='1';
		cout<<ans<<endl;
		return 1;
	}
	void solve(){
		if(n*(n+1)/2-1>k){cout<<"Impossible\n"; return;}
		ll len=n;
		while(len*(len+1)/2<=k)len++;
		if(OK(len))return;
		if(OK(len+1))return;
		if(OK(len+2))return;
		if(OK(len+3))return;
		cout<<"Impossible\n"; return;
	}
}
namespace SpecialC{
	void solve(){
		ll c0=0,c1=0;
		rep(i,0,n-1)if(s[i]=='0')c0++; else c1++;
		ll now=c0*(c0-1)/2+n-1; k-=now;
		if(k<0){cout<<"Impossible\n"; return;}
	}
}
void work(){
	cin>>n>>k>>s;
	if(c<=3)BF::solve();
	else if(c<=6)SpecialA::solve();
	else if(c<=9)SpecialB::solve();
	else if(c<=12)SpecialC::solve();
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ll T;cin>>c>>T;
	while(T--)work();
	return 0;
}
