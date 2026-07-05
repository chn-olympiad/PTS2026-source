#include<bits/stdc++.h>
using namespace std;
const long long mod=998244353;
int pd=0;
int f[5005];
int n,k;
int b[5005];
void dfs(int x,int yu){
	if(pd)return;
	if(x==yu+1){
		int sum=0,po=0;
		for(int i=1;i<=yu;i++){
			int id=1;
			for(int j=i;j<=yu;j++){
				if(b[id]==f[j]){
					if(id==n)po=1;
					else sum++;
				}
				if(b[id]>f[j]){
					sum+=yu-j+1;
					break;
				}
				if(b[id]<f[j])break;
				id++;
				if(id>n)break;
			}
		}
		if(po&&sum==k){
			pd=1;
			for(int i=1;i<=yu;i++)cout<<f[i];
				cout<<"\n";
		}
		return;
	}
	f[x]=0;
	dfs(x+1,yu);
	f[x]=1;
	dfs(x+1,yu);
}
int dp[2005];
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int ID,T;
	cin>>ID>>T;
			// cout<<"?";
			// return 0;
	while(T--){
		cin>>n>>k;
		string s;
		cin>>s;
		for(int i=1;i<=n;i++)b[i]=s[i-1]-'0';
		pd=0;
		if(ID<=3&&ID>=1){
			for(int i=n;i<=15;i++){
				dfs(1,i);
			}
			if(!pd)cout<<"Impossible\n";
		}
		else if(ID<=6){
			int now=(n-1)*(n)/2+n-1;
			if(k<now){
				cout<<"Impossible\n";
			}
			else{
				if(n==1){
					if(k==0)cout<<"0\n";
					else cout<<"Impossible\n";
					continue;
				}
				for(int i=0;i<=k;i++)dp[i]=1000000;
				dp[now]=0;
				for(int i=1;i<n-1;i++){
					for(int j=0;j<=k;j++){
						if(j>=(1+i)*i/2)
							dp[j]=min(dp[j],dp[j-(1+i)*i/2]+1+i);
					}
				}
				int mi=1000000;
				for(int i=0;i<=k;i++){
					if((k-i)%(n-1)==0)mi=min(mi,dp[i]+(k-i)/(n-1));
				}
				int hj=0;
				for(int i=0;i<=k;i++){
					if((k-i)%(n-1)==0){
						if(dp[i]+(k-i)/(n-1)==mi){
							for(int j=1;j<=n+(k-i)/(n-1);j++)cout<<"0";
							int x=i;
							for(int j=1;j<=n;j++){
								while(1){
									if(x>=(1+j)*j/2){
										if(dp[x-(1+j)*j/2]==dp[x]-1-j){
											cout<<"1";
											for(int k=1;k<=j;k++)cout<<"0";
											x-=(1+j)*j/2;
											hj++;
											if(hj>10)return 0;
										}

										else break;
									}
									else break;
								}
							}
							cout<<"\n";
							continue;
						}
					}
				}
			}
		}
	}
	return 0;
}