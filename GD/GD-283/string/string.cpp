#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int MAXN=1e5+5,inf=0x3f3f3f3f,mod=998244353;
typedef long long ll;
typedef pair<int,int> pir;
int id,T,n,k;
string s,ans;
string t;
void dfs(int now){
//	cerr<<("1"<"1")<<"\n";
//	if(t=="10")
//	cerr<<"now: "<<t<<"\n"<<"len="<<now<<"\n";
	while(now>=n){
		if(t.find(s)==string::npos)
			break;
//		if(t=="10")
//			cerr<<"passed 1\n";
//		string s1="1",s2="1";
//		cerr<<(s1.substr(1,1)<s2)<<"\n";
		int sum=0;
		for(int l=0;l<now;l++)
			for(int len=1;len<=now-l+1;len++){
				if(t.substr(l,len)<s)
					++sum;
				if(sum>k)
					break;
			}
//		if(t=="10")
//			cerr<<"passed 2\n";
		if(sum<k)
			break;
		if(ans==""||now<=ans.size())
			ans=t;
//		cerr<<"okay\n";
		break;
	}
	if(now>15)
		return ;
	t+='0';
	dfs(now+1);
	t.pop_back();
	t+='1';
	dfs(now+1);
	t.pop_back();
}
void solve(){
	ans="";
	t="";
	cin>>n>>k>>s;
	dfs(0);
	if(ans=="")
		cout<<"Impossible\n";
	else
		cout<<ans<<"\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(nullptr)->sync_with_stdio(false);
	cin>>id>>T;
	while(T--)
		solve();
	return 0;
}

