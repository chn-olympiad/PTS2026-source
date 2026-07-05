#include<bits/stdc++.h>
#define int long long
#define ll long long
#define ull unsigned long long
#define ALL(x) x.begin(),x.end()
#define debug(x) cerr<<"["<<#x<<"]: "<<x<<"\n";
using namespace std;
const int INF=1e18;
const int MOD1=1e9+7,MOD2=998244353;
const int MOD=MOD1;
const int N=100005;
int n,k;
string s;
namespace sub1{
	string ans;
	int calc(string t){
		int cnt=0;
		for(int i=0;i<t.size();i++){
			for(int j=1;i+j-1<t.size();j++){
				string tmp=t.substr(i,j);
				if(tmp<s){
					cnt++;
				}
			}
		}
		return cnt;
	}
	void dfs(string now){
		int x=calc(now);
		if(x==k){
			if(now.find(s)<s.size()){
				if(ans==""){
					ans=now;
				}else{
					if(now.size()<ans.size()){
						ans=now;
					}
				}
				return;
			}
		}else if(x>k){
			return;
		}
		if(now.size()>=15){
			return;
		}
		dfs(now+'0');
		dfs(now+'1');
	}
	void solve(){
		cin>>n>>k;
		cin>>s;
		ans="";
		dfs("");
		if(ans==""){
			cout<<"Impossible\n";
			return;
		}
		cout<<ans<<"\n";
	}
}
namespace sub2{
	inline int w(int x,int y){
		if(x<y)return x*(x+1)/2;
		return (y-1)*(x-y+2)+(y-1)*(y-2)/2;
	}
	int f[2005],g[2005];
	void solve(){
		cin>>n>>k;
		cin>>s;
		if(k<n*(n+1)/2-1){
			cout<<"Impossible\n";
			return;
		}
		for(int i=0;i<=k;i++){
			f[i]=INF;
		}
		for(int i=n;i<=k;i++){
			if(w(i,n)>k)break;
			f[w(i,n)]=i;
			g[w(i,n)]=i;
		}
		for(int i=n*(n+1)/2;i<=k;i++){
			for(int j=1;j<=k;j++){
				if(w(j,n)>i)break;
				if(f[i-w(j,n)]==INF)continue;
				f[i]=min(f[i],f[i-w(j,n)]+j+1);
			}
			for(int j=1;j<=k;j++){
				if(w(j,n)>i)break;
				if(f[i-w(j,n)]+j+1==f[i]){
					g[i]=j;
				}
			}
		}
		if(f[k]==INF){
			cout<<"Impossible\n";
			return;
		}
		int now=k;
		string ans;
		while(now){
			int t=g[now];
			ans="1"+ans;
			for(int j=1;j<=t;j++){
				ans="0"+ans;
			}
			now-=w(t,n);
		}
		ans.pop_back();
		cout<<ans<<"\n";
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0); 
	cout.tie(0);
	int testcase=1,cid=0,multitest=1;
	if(multitest)cin>>cid>>testcase;
	while(testcase--){
		if(cid<=3){
			sub1::solve();
		}else if(cid>=4&&cid<=6){
			sub2::solve();
		}else{
			sub1::solve();
		}
	}
	return 0;
}
