#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<queue>
#include<algorithm>
#define ll long long
using namespace std;
string S;
int a[205];
void solve1(int n,int K){
	for(int len=n;len<=15;len++){
		for(int num=0;num<(1<<len);num++){
			int cnt=0;
			int fl=0;
			for(int i=len-1;i>=0;i--){
				if(!fl&&i+1>=n){
					int ff=1;
					for(int j=i;j>=i-n+1;j--){
						if(((num>>j)&1)!=a[i-j]){
							ff=0;
							break;
						}
					}
					fl|=ff;
				}
				for(int j=i;j>=0&&i-j+1<=n;j--){
					int tmp=((num>>j)&1);
					if(tmp>a[i-j]) break;
					else if(tmp==a[i-j]&&i-j+1<n) cnt++;
					else if(tmp<a[i-j]){
						cnt+=j+1;
						break;
					}
				}
			}
			if(cnt==K&&fl){
				for(int i=len-1;i>=0;i--){
					cout<<((num>>i)&1);
				}
				cout<<'\n';
				return ;
			}
		}
	}
	cout<<"Impossible\n";
	return ;
}
int b[2005];
int dp[2005][2];
pair<int,int> pre[2005][2];
void solve2(int n,int K){
	if(n==1){
		if(K>0) cout<<"Impossible\n";
		else cout<<0<<'\n';
		return ;
	}
	int top=0;
	for(int i=1;i<=K&&b[i-1]<=K;i++){
		if(i<n) b[i]=b[i-1]+i;
		else b[i]=b[i-1]+n-1;
		top=i;
	}
	memset(dp,0x3f,sizeof dp);
	dp[0][0]=0;
	for(int i=top;i>=1;i--){
		for(int j=b[i];j<=K;j++){
			if(i>=n){
				if(dp[j][1]>dp[j-b[i]][0]+i+1){
					dp[j][1]=dp[j-b[i]][0]+i+1;
					pre[j][1]={i,0};
				}
				if(dp[j][1]>dp[j-b[i]][1]+i+1){
					dp[j][1]=dp[j-b[i]][1]+i+1;
					pre[j][1]={i,1};
				}
			}
			else{
				if(dp[j][1]>dp[j-b[i]][1]+i+1){
					dp[j][1]=dp[j-b[i]][1]+i+1;
					pre[j][1]={i,1};
				}
				if(dp[j][0]>dp[j-b[i]][0]+i+1){
					dp[j][0]=dp[j-b[i]][0]+i+1;
					pre[j][0]={i,0};
				}
			}
		}
	}
	if(dp[K][1]>10000000){
		cout<<"Impossible\n";
	}
	else{
		int tmp=1;
		while(K){
			for(int i=1;i<=pre[K][tmp].first;i++){
				cout<<0;
			}
			int tt=pre[K][tmp].second;
			K-=b[pre[K][tmp].first];
			tmp=tt;
			if(K) cout<<1;
		}
		cout<<'\n';
	}
	return ;
}
void solve3(int n,int K){
	int minn=1000000000;
	int t1=0,t2=0,t3=0;
	for(int i=0;i<=300;i++){
		for(int j=n;j<=300;j++){
			for(int k=0;k<=300;k++){
				ll cnt=i*(i+1)/2+(n+k)*i+n*(n-1)/2+(n-1)*(j-n+1)+k*(n-1);
				if(cnt==K&&i+j+k<minn){
					t1=i;t2=j;t3=k;
					minn=cnt;
				}
			}
		}
	}
	if(minn>1000000){
		cout<<"Impossible\n";
	}
	else{
		for(int i=1;i<=t1;i++) cout<<0;
		for(int i=1;i<=t2;i++) cout<<1;
		for(int i=1;i<=t3;i++) cout<<0;
		cout<<'\n';
	}
}
int main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int C,T,n,K;
	cin>>C>>T;
	while(T--){
		cin>>n>>K;
		cin>>S;
		for(int i=0;i<n;i++) a[i]=S[i]-'0';
		if(C<=3){
			solve1(n,K);
		}
		else if(C<=6){
			solve2(n,K);
		}
		else if(C<=9){
			solve3(n,K);
		}
		else{
			cout<<"Impossible\n";
		}
	}
	return 0;
}
