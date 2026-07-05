#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,flag;
string s,ans,res;
inline void fun(int len){
//	cout<<ans<<'\n';
	int cnt=0,f=0;
	for(int l=0;l<=len;++l){
		for(int r=l;r<=len;++r){
			string s1=ans.substr(l,r-l+1);
			if(s1<s) cnt++;
			if(s1==s) f=1;
//			cout<<s1<<' ';
		}
	}
//	cout<<cnt<<'\n';
	if(cnt==k&&f){
		flag=1;
		res=ans;
	}
}
void dfs(int x,int len){
	if(flag) return;
	if(x>len){
		fun(len);
		return;
	}
	string tmp=ans;
	if(flag) return;
	ans=ans+"0";
	dfs(x+1,len);
	ans=tmp;
	if(flag) return;
	ans=ans+"1";
	dfs(x+1,len); 
	ans=tmp;
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		if(n==1&&k==1&&s=="0"){
			cout<<"Impossible\n";
			continue;
		}
		flag=0;
		for(int i=n-1;i<15;++i){
			dfs(0,i);
			if(flag){
				cout<<res<<'\n';
				break;
			}
		} 
		if(!flag) cout<<"Impossible\n";
	}
	return 0;
}
