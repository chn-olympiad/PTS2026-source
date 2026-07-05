#include<iostream>
#include<cstdio>
#include<string>
using namespace std;
const int N=30;
string s;
int n,k;
int a[N];
int g[N];
int res=0;
int len=0;
void nordo(){
	cout<<"Impossible\n";
	return ;
}
bool solve(){
	bool fg=0;
	for(int i=1;i<=res-len+1;i++){
		bool flg=1;
		for(int j=i;j<=len+i-1;j++){
			if(a[j]!=g[j-i+1]){
				flg=0;
				break;
			}
		}
		if(flg){
			fg=1;
			break;
		}
	}
	if(!fg)return 0;
	
	int cnt=(2*res-len+2)*(len-1)/2;
	
	for(int i=1;i<=res-len+1;i++){
		bool flg=0;
		for(int j=i;j<=len+i-1;j++){
			if(a[j]<g[j-i+1]){
				flg=1;
				break;
			}
		}
		if(flg==1)cnt++;
	}
	
	if(cnt==k){
		for(int i=1;i<=res;i++){
			cout<<a[i];
		}
		cout<<"\n";
		return 1;
	}
	
	return 0;
}
bool dfs(int d){
	if(d==1){
		a[d]=1;
		if(solve())return 1;
		a[d]=0;
		if(solve())return 1;
		return 0;
	}
	else{
		a[d]=1;
		if(dfs(d-1))return 1;
		a[d]=0;
		if(dfs(d-1))return 1;
		return 0;
	}
	return 0;
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--){
		cin>>n>>k;
		cin>>s;
		len=s.size();
		
//		cout<<len<<" len\n";

		for(int i=0;i<s.size();i++){
			g[i+1]=(int)(s[i]-'0');
		}
		
//		for(int i=1;i<=len;i++){
//			cout<<g[i];
//		}
//		cout<<" qwq\n\n";

		bool flag=0;
		for(int i=len;i<=15;i++){
			res=i;
			if(((2*res-len+2)*(len-1)/2)>k)continue;
			if(dfs(res)){
				flag=1;
				break;
			}
		}
		if(!flag)nordo();
	}
	return 0;
}
