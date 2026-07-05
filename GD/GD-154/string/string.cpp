#include<bits/stdc++.h>
using namespace std;
#define rep(i,l,r) for(int i=l;i<=r;++i)
#define int long long
const int N=20;
int n,k;
string s;
inline bool chk(string a,string b,int k){
	int res=0;
	bool f=0;
	for(int i=0;i<a.size();++i){
		for(int j=1;i+j-1<a.size();++j){
			if(a.substr(i,j)==b) f=1;
			if(a.substr(i,j)<b) ++res;
		}
	}
	if(f&&res==k) return 1;
	return 0;
}
string ans;
void dfs(int u,string t){
	if(chk(t,s,k)){
		ans=min(ans,t);
	}
	if(u==16) return ;
	dfs(u+1,t+'0');
	dfs(u+1,t+'1');
}
void solve(){
	cin>>n>>k;
	cin>>s;
	ans="3";
	dfs(1,"");
//	rep(i,0,(1<<15)-1){
//		string t="";
//		bool f=1;
//		rep(j,1,15){
//			if(i>>(j-1)&1){
//				f=0,t+=char((i>>(j-1)&1)+'0');
//			}
//			else if(!f) t+=char((i>>(j-1)&1)+'0'); 
//		}
//		
//	}
	if(ans=="3") cout<<"Impossible\n";
	else cout<<ans<<"\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	int c,t;
	cin>>c>>t;
	while(t--) solve();	
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
