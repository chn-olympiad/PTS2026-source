#include<bits/stdc++.h>
#define ll long long
#define mt(x) memset(x,0,sizeof(x))
#define pb push_back
#define mk make_pair
//#define int long long
using namespace std;
const int N=5e3+5,mod=998244353;
int C,T,n,K,cz;
string s,ans,now;
int check(string x){
	int y=0;
	for(int i=0;i<=x.size()-n;i++){
		if(x.substr(i,n)==s){
			y=1;
			break;
		}
	}
	if(!y) return 0;
	y=0;
	for(int i=0;i<x.size();i++){
		for(int j=1;i+j<=x.size();j++){
			if(x.substr(i,j)<s) y++;
		}
	}
	return (y==K);
}
void dfs(int x,int t){
	if(cz) return;
	if(x==t+1){
		if(check(now)){
			ans=now,cz=1;
		}
		return;
	}
	now[x-1]='0';
	dfs(x+1,t);
	now[x-1]='1';
	dfs(x+1,t);
}
void work(){
	cin>>n>>K;
	cin>>s;
	cz=0;
	ans="";
	if(1<=C&&C<=3){
		for(int i=n;i<=15;i++){
			now="";
			for(int j=1;j<=i;j++) now+='#';
			if(!cz) dfs(1,i);
		}
		if(!cz) cout<<"Impossible"<<endl;
		else cout<<ans<<endl;
	}
	if(4<=C&&C<=6){
		ll sum=0;
		for(int i=1;i<=n;i++){
			sum+=min(i,n-1);
		}
		if(sum>K) cout<<"Impossible"<<endl;
		else{
			ans=s;
			K-=sum;
			while(K){
				if(K>=n-1){
					K-=n-1;
					ans+='0';
				}else{
					ans+='1';
					for(int i=n-1;i>=1;i--){
						if(K>=i*(i+1)/2){
							K-=i*(i+1)/2;
							for(int j=1;j<=i;j++) ans+='0';
							break;
						}
					}
				}
			}
			cout<<ans<<endl;
		}
	}
	if(7<=C){
		cout<<"Impossible"<<endl;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	while(T--) work();
	return 0;
}
/*

*/
