#include <bits/stdc++.h>
using namespace std;

const int N=205;

int c,t,n,k;
string s,Now="",ans="Impossible";

void dfs(int u){
	if(u>=s.size()){
		int res=0;
		bool flag=0;
		for(int i=0;i<Now.size();++i){
			string tmp="";
			for(int j=1;j+i-1<Now.size();++j){
				tmp+=Now[j+i-1];
				if(tmp<s)++res;
				if(tmp==s)flag=1;
			}
		}
		if(flag&&res==k&&Now.size()<ans.size())ans=Now;
	}
	if(u==15)return;
	string tmp=Now;
	Now+='0';
	dfs(u+1);
	Now=tmp;
	Now+='1';
	dfs(u+1);
	Now=tmp;
}

int main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(false);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		if(c<=3){
			ans="Impossible";
			Now="";
			dfs(0);
			cout<<ans<<"\n";
		}
	}
}
