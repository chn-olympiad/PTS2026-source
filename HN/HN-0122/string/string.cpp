#include <bits/stdc++.h>
using namespace std;
bool f;
string ans;
void dfs(int x,int n,string s,string v,int k){
	if(f) return ;
	if(x==n+1){
		bool flag=0;
		for(int i=1;i<=n;i++){
			string ss="";
			for(int j=i;j<=n;j++){
				ss+=s[j];
				if(ss==v) flag=1;
				if(flag) break;
			}
			if(flag) break;
		}
		if(!flag) return ;
		int res=0;
		for(int i=1;i<=n;i++){
			string ss="";
			for(int j=i;j<=n;j++){
				ss+=s[j];
				if(ss<v) res++;
			}
		}
		if(res==k){
			f=1;
			for(int i=1;i<=n;i++) ans+=s[i];
		}
		return ;
	}
	dfs(x+1,n,s+"0",v,k),dfs(x+1,n,s+"1",v,k);
	return ;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin >>c>>T;
	while(T--){
		string s;
		int n,k;
		cin >>n>>k>>s;
		if(c>=1&&c<=3){
			for(int i=n;i<=15;i++){
				dfs(1,i," ",s,k);
				if(f==1) break;
			}
			if(f==1) cout <<ans;
			else cout <<"Impossible";
			f=0,ans="";
		}
		cout <<"\n";
	}
	return 0;
}
