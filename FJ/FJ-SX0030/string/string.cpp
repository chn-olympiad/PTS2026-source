#include<bits/stdc++.h>
using namespace std;
int n,k;
string s,ans,fans;
int vi[20];
void chk(){
	int sz=ans.size(),tot=0,tot2=0;
	for(int i=1;i<=sz;i++){
		string ss="";
		for(int j=i;j<=sz;j++){
			ss+=ans[j-1];
			if(ss<s){
				tot++;
			}
			if(ss==s){
				tot2++;
			}
		}
	}
	if(tot==k&&tot2!=0){
		int sz2=fans.size();
		if(sz<sz2){
			fans=ans;
		}
	}
	return;
}
void dfs(int x){
	if(x>15){
		return;
	}
	ans="";
	for(int i=1;i<=x;i++){
		ans+=vi[i]+'0';
	}
	chk();
	vi[x+1]=0;
	dfs(x+1);
	vi[x+1]=1;
	dfs(x+1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		fans="111111111111111111";
		ans="";
		dfs(0);
		if(fans=="111111111111111111"){
			cout<<"Impossible"<<'\n';
		}
		else{
			cout<<fans<<'\n';
		}
	}
}
