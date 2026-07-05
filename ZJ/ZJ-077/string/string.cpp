#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,k,m,dp[2005],f[2005],vis[2005];
string s,r,ans="",ss;
vector<char>g;
bool check(){
	int cnt=0;bool flg=false;

	for(int l=1;l<=m;l++){
		for(int rr=l;rr<=m;rr++){
			if(r.substr(l,rr-l+1)<ss)cnt++;
			if(r.substr(l,rr-l+1)==ss)flg=true;
		}
	}//if(r==" 10")cerr<<cnt<<' '<<k<<"____";
	return (cnt==k&&flg);
}
void dfs(int u){
	if(u==m+1){
		if(check())ans=r.substr(1,m);
		return;
	}
	r[u]='0';
	dfs(u+1);
	r[u]='1';
	dfs(u+1);
}
void solve(){
	cin>>n>>k>>s;ss=s;s=' '+s;r=s;
	if(c>=4&&c<=6){
		memset(dp,0x3f,sizeof dp);
		memset(f,-1,sizeof f);
		int u;int o=0;
		for(int j=1;j<n;j++){
			o+=n-j+1;
		}//cerr<<o<<' '<<k<<' '<<'\n';
		if(o>k||n==1)return void(cout<<"Impossible\n");
		u=(n-1)*(n-2)/2+(n-1);//bitset<2005>vis;
		for(int i=1;i<n;i++)vis[i*(i-1)/2+i]=i;
		for(int i=n;u+(n-1)*(i-n+1)<=2001;i++)vis[u+(n-1)*(i-n+1)]=i;
		//if(n==6)cerr<<u+(n-1)*(402-n+1)<<'\n';
		dp[0]=0;
		for(int i=1;i<=k;i++){
			for(int j=0;j<i;j++){
				if(vis[i-j]){
					if(dp[j]+1<dp[i])dp[i]=dp[j]+1,f[i]=i-j;
				}
			}
		}
		while(k){
			//if(n==6)cerr<<k<<' '<<dp[k]<<' '<<f[k]<<'\n';
			for(int i=1;i<=vis[f[k]];i++)cout<<'0';
			k-=f[k];
			if(k)cout<<'1';
		}
		cout<<"\n";
		return;
	}if(c<=3){ans="";
		for(int i=n;i<=15;i++){
			m=i;r.resize(m+1);
			dfs(1);
			if(ans.size()==m){
				cout<<ans<<'\n';return;
			}
		}cout<<"Impossible\n";
	}
}
signed main(){
//	string u="00000000",v="0000000";
//	cerr<<(u<v);
//	int tt=0;
//	for(int i=1;i<=6;i++){
//		tt+=402/i;
//	}cerr<<tt<<'\n';
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(nullptr);
	cin>>c>>t;
	while(t--)solve();
}
