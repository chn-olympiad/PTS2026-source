#include<bits/stdc++.h>
using namespace std;
namespace solve_A{
	int n,K;
	char S[20],T[20];
	bool check(int sum,int d){
		int usd=0,flag=0;
		for(int i=0;i<sum;i++)	T[i]=((d>>i)&1)+'0';
		for(int i=0;i<sum;i++){
			int now=0;
			while((i+now)<sum&&now<n&&S[now]==T[i+now])	now++;
			if(now==n){usd+=(now-1);flag=1;continue;}
			if(S[now]<T[i+now]){usd+=now;continue;}
			usd+=(sum-i);
			if(usd>K)	return false;
		}
		return (usd==K)&&(flag==1);
	}
	void write(int sum){T[sum]='\0';cout<<T<<"\n";}
	void solve(){
		cin>>n>>K>>S;
		for(int sum=n;sum<=15;sum++)
			for(int j=0;j<(1<<sum);j++)
				if(check(sum,j)){write(sum);return;}
		cout<<"Impossible\n";
	}
}
namespace solve_B{
	int n,K;
	char S[60],T[50005];
	int dp[2005][2005],sum[2005];
	void write(int id,int num,int &usd){
		if(id==0){for(int i=1;sum[i]<=num;i++){T[usd++]='0';}}
		else{
			if(dp[id][num]==dp[id-1][num])
				{write(id-1,num,usd);return;}
			write(id,num-sum[id],usd);
			if(usd>0)	T[usd++]='1';
			for(int i=1;i<=id;i++)	T[usd++]='0';
		}
	}
	void solve(){
		cin>>n>>K>>S;sum[0]=0;
		for(int i=1;i<=K;i++)	sum[i]=sum[i-1]+min(i,n-1);
		for(int i=0;i<=K;i++)	dp[0][i]=0x3f3f3f3f;
		for(int i=n;sum[i]<=K;i++)	dp[0][sum[i]]=i;
		for(int i=1;sum[i]<=K;i++){
			for(int j=0;j<=K;j++)	dp[i][j]=dp[i-1][j];
			for(int j=sum[i];j<=K;j++)
				dp[i][j]=min(dp[i][j],dp[i][j-sum[i]]+i+1);
		}
		int p=1,usd=0;
		while(sum[p]<=K)	p++;
		if(dp[p-1][K]==0x3f3f3f3f){cout<<"Impossible\n";return;}
		write(p-1,K,usd);T[usd]='\0';cout<<T<<"\n";
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T,Id;cin>>Id>>T;
	if(Id==1||Id==2||Id==3){while(T--){solve_A::solve();}}
	if(Id==4||Id==5||Id==6){while(T--){solve_B::solve();}}
	return 0;
}
