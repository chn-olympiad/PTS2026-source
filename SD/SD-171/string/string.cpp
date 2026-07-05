#include<bits/stdc++.h>
using namespace std;
int t,n,k,c,w;
string s,e;
void dfs(string ans,int len){
	if(ans.size()==len){
		int cnt=0;bool v=0;
		for(int i=0;i<ans.size();i++)for(int j=i;j<ans.size();j++){
			e="";
			for(int q=i;q<=j;q++)e+=ans[q];
			if(s>e)cnt++;
			if(e==s)v=1;
		}
		if(cnt==k&&v){
			cout<<ans<<endl,w++;
		}
		return;
	}
	if(w==0)dfs("0"+ans,len);
	if(w==0)dfs("1"+ans,len);
}
signed main(){
	freopen("string.in","r",stdin);freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;w=0;
		for(int x=1;x<=15;x++){
			if(w==0)dfs("0",x);
			if(w==0)dfs("1",x);
		}
		if(w==0)cout<<"Impossible\n";
	}
	return 0;
}




























//(我强行将三道题代码都写成64行)
