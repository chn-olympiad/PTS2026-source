#include<bits/stdc++.h>
//longlong,memrey,time,file
using namespace std;
string ans,ans1;
int n,k;
string s;
void dfs(int i){
	if(i==16||i>=ans1.size()){
		return;
	}
	int f=0;
	for(int j=0;j+n-1<i;j++){
		for(int k=0;k<n;k++){
			if(s[k]!=ans[j+k]){
				break;
			}
			if(k+1==n){
				f=1;
			}
		}
		if(f){
			break;
		}
	}
	if(f){
		int cnt=0;
		for(int l=0;l<i;l++){
			for(int len=1;len+l-1<i;len++){
				if(ans.substr(l,len)>ans){
					cnt++;
				}
			}
		}
		if(cnt==k){
			ans1=ans;
		}
	}
	ans+='0';
	dfs(i+1);
	ans[i]='1';
	dfs(i+1);
	ans.pop_back();
}
void tmin(int c){
	cin>>n>>k>>s;
	if(c<=3){
		ans=ans1="";
		dfs(0);
		cout<<ans1<<"\n";
		return;
	}else if(c<=6){
		
	}else if(c<=9){
	}else if(c<=12){
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		tmin(c);
	}
}
