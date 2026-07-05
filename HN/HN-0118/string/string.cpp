#include<bits/stdc++.h>
// #define int long long
using namespace std;
const int N=5e3+5;
string as,stk[N],s;
int tp,dep,k,n,C,T;
bool cheke(){
	tp=0;
	for(int i=1;i<=dep;i++){
		string h="";
		for(int j=i;j<=dep;j++){
			h=h+as[j];
			stk[++tp]=h;
		}
	}
	sort(stk+1,stk+1+tp);
	return stk[k+1]==s&&stk[k]!=s;
}
bool dfs(int u){
	if(u==0) return cheke();
	as[u]='0';
	if(dfs(u-1)) return 1;
	as[u]='1';
	if(dfs(u-1)) return 1;
	return 0;
}
void work(){
	cin>>n>>k>>s;
	if(C<=3){
		as="0000000000000000";
		dep=0;
		while(!dfs(dep)&&dep<=15)
			dep++;
		if(dep>=15){
			cout<<"Impossible\n";
			return ;
		}
		for(int i=1;i<=dep;i++)
			cout<<as[i];
		cout<<'\n';
		
	}
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);	
	cin>>C>>T;
	while(T--){
		work();
	}
	return 0;
}
/*
*/