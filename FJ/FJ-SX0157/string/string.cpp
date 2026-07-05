#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,T,n,k,dp[1000000],t[100000];
string s,tt,ans;
void dfs(int x){
	int sum=0;
	if(x>16) return;
	if(x>1){
		int f=0;
		for(int i=1;i<x;i++){
			tt="";
			for(int j=i;j<x;j++){
				tt+='0'+t[j];
				if(tt<s) sum++;
				if(tt==s) f=1;
			}
		}
		if(sum==k&&f){
			string tt="";
			for(int i=1;i<x;i++) tt+='0'+t[i];
			if(tt.size()<ans.size()||ans=="Impossible") ans=tt;
		}
	}
	t[x]=0;
	dfs(x+1);
	t[x]=1;
	dfs(x+1);
	t[x]=0;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		ans="Impossible";
		int f=0;
		cin>>n>>k;
		cin>>s;
		if(c<=3){
			dfs(1);
			cout<<ans<<endl;
			continue;
		}
		s=' '+s;
		for(int i=1;i<=n;i++)
			if(s[i]==1) f=1;
		if(!f){
			if(n==1)
				cout<<"Impossible\n";
			else{
				int l=0;
				l=n*(n-1)/2+n-1;
				if(l>k){
					cout<<"Impossible\n";
					continue;
				}
				for(int i=1;i<=k-l;i++){
					dp[i]=1e18;
					if(i>=n-1) dp[i]=min(dp[i],dp[i-n+1]+1);
					int w=0;
					for(int j=1;j<n;j++){
						w+=j;
						if(i>=w) dp[i]=min(dp[i],dp[i-w]+j+1);
					}
				}
				cout<<s;
				int x=k-l;
				while(x){
					if(x>=n-1&&dp[x-n+1]+1==dp[x]){
						cout<<0;
						x-=n-1;
					}
					else{
						int w=0;
						for(int j=1;j<n;j++){
							w+=j;
							if(x>=w&&dp[x-w]+j+1==dp[x]){
								cout<<1;
								for(int k=1;k<=j;k++)
									cout<<0;
								x-=w;
								break;
							}
						}
					}
				}
				cout<<endl;
			}
		}
	}
}
