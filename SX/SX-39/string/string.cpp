#include <bits/stdc++.h>
using namespace std;

#define For(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<=(y);++i)
#define foR(i,x,y,...) for(int i=(x),##__VA_ARGS__;i>=(y);--i)
#define Rep(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<(y);++i)
typedef long long ll;
#define me(s,x) memset(s,x,sizeof s)
#define fi first
#define se second
#define PII pair<int,int>
const int N=205;
int C;
//char ch;
int n,k,mn=1e9,mxxx=0;
string s;
//int a[N];
map<string,bool> mp;
string ans="Impossible";
ll tot=0;
bool chk(string t){
	int cnt=0;
	Rep(l,0,t.size()){
		Rep(r,l,t.size()){
			tot++;
			string k=t.substr(l,r-l+1);
			if(k>s) break;
			if(k<s.substr(0,r-l+1)){
				cnt+=t.size()-1-r+1;
				break;
			}
			else if(k<s) cnt++;
//			else if(k==s.substr(0,r-l+1)) cnt++;
		}
	}
	return cnt==k;
}
void dfs(int u,string t){
	if(t.size()>mn) return;
	if(u>mxxx){
		if(mp[t]) return;
//		++tot;
		if(chk(t)){
			cout<<t<<endl;
			if(mn>t.size()){
				mn=t.size();
				ans=t;
			}
		}
		mp[t]=1;
		return;
	}
	dfs(u+1,t);
	dfs(u+1,t+'0');
	dfs(u+1,t+'1');
}
void MAIN(){
	cin>>n>>k>>s;
	if(C>=1&&C<=3){
		mxxx=15;
		dfs(1,"");
		cout<<ans<<endl;
		mp.clear();
		ans="Impossible";
		mn=1e9;
	}
	if(C>=4&&C<=6){
		if(n*(n-1)/2+n-1>k) cout<<"Impossible"<<endl;
		int sum=n*(n-1)/2+n-1,cnt=n;
//		cout<<cnt<<endl;
		cnt+=ceil(1.0*(k-sum)/1.0/(n-1));
		sum=(cnt+cnt+2-n)*(n-1)/2;
//		cout<<cnt<<" "<<sum<<endl;
		if(sum==k){
			For(i,1,cnt) cout<<0;
			cout<<endl;
		}
		else{
			mxxx=30;
			dfs(1,"");
			cout<<ans<<endl;
			mp.clear();
			ans="Impossible";
			mn=1e9;
		}
	}
}int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	int t;cin>>C>>t;while(t--){
		MAIN();
	}
	return 0;
}