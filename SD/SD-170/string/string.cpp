#include <iostream>
#include <cstdio>
#include <vector>
#include <string>
#include <cstring>
#include <queue>
using namespace std;
int c,t,n,mxl,k;
string s,ans;
bool ck(string x){
	if(!(x.find(s)+1))return 0;
	int cnt=0;
	for(int i=0;x[i];i++){
		for(int j=i;x[j];j++){
			if(x.substr(i,j-i+1)<s)cnt++;
		}
	}
	return cnt==k;
}
void dfs(int x,int mx,string tmp){
	if(x==mx){
		if(ck(tmp))ans=tmp;
		return ;
	}
	dfs(x+1,mx,tmp+'0');
	if(ans.size())return;
	dfs(x+1,mx,tmp+'1');
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		ans.clear();
		mxl=max(n,15);
		if(n>15){
			printf("Impossible\n");
		}else{
			for(int i=n;i<=mxl;i++){
				dfs(0,i,ans);
				if(ans.size())break;
			}
			if(ans.size()){
				cout<<ans<<'\n';
			}else{
				printf("Impossible\n");
			}
		}
	}
	return 0;
}
