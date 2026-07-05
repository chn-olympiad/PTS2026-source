#include<bits/stdc++.h>
using namespace std;
namespace solve_A{
	int n,m;
	int a[20],b[20];
	bool check(int S){
		deque<int> q;
		for(int i=1;i<=n;i++)	q.push_back(a[i]);
		for(int i=0;i<(n-m);i++){
			int op=((S>>i)&1);
			if(op==0){q.push_back(q[0]^q[1]);q.pop_front();q.pop_front();}
			else{q.push_front(q[q.size()-1]^q[q.size()-2]);q.pop_back();q.pop_back();}
		}
		for(int i=1;i<=m;i++)
			if(q[i-1]!=b[i])
				return false;
		return true;
	}
	void write(int S){cout<<"Yes\n";for(int i=0;i<(n-m);i++){int op=(S>>i)&1;cout<<(op+1)<<" ";}cout<<"\n";}
	void solve(){
		cin>>n>>m;
		for(int i=1;i<=n;i++)	cin>>a[i];
		for(int i=1;i<=m;i++)	cin>>b[i];
		for(int i=0;i<(1<<(n-m));i++)
			if(check(i)){write(i);return;}
		cout<<"No\n";
	}
}
namespace solve_B{
	int n,m,sumA,sumB;
	void write(){cout<<"Yes\n";for(int i=1;i<=(n-m);i++){cout<<1<<" ";}cout<<"\n";}
	void solve(){
		cin>>n>>m;sumA=0;sumB=0;
		for(int i=1;i<=n;i++){int x;cin>>x;sumA^=x;}
		for(int i=1;i<=m;i++){int x;cin>>x;sumB^=x;}
		if(sumA!=sumB){cout<<"No\n";return;}
		write();
	}
}
namespace solve_C{
	int n,m,sumA,sumB;
	int a[305],b[305],sum[305];
	int dp[305][305][2];
	void write(int x,int y,int op){
		if(x==1&&y==0&&op==0)	return;
		if(x==0&&y==1&&op==1)	return;
		if(x>=2&&dp[x-2][y+1][op]){cout<<1<<" ";write(x-2,y+1,op);return;}
		if(y>=2&&dp[x+1][y-2][op]){cout<<2<<" ";write(x+1,y-2,op);return;}
	}
	void solve(){
		cin>>n>>m;sumA=0;sumB=0;
		for(int i=1;i<=n;i++){cin>>a[i];sumA^=a[i];}
		for(int i=1;i<=m;i++){cin>>b[i];sumB^=b[i];}
		if(sumA!=sumB){cout<<"No\n";return;}
		memset(dp,0,sizeof(dp));dp[1][0][0]=1;dp[0][1][1]=1;
		for(int sum=0;sum<=n;sum++){
			for(int i=0;i<=n;i++){
				int j=(sum-i);
				if(i>=2&&dp[i-2][j+1][0])	dp[i][j][0]=1;
				if(j>=2&&dp[i+1][j-2][0])	dp[i][j][0]=1;
				if(i>=2&&dp[i-2][j+1][1])	dp[i][j][1]=1;
				if(j>=2&&dp[i+1][j-2][1])	dp[i][j][1]=1;
			}
		}
		for(int i=1;i<=n;i++)	sum[i]=sum[i-1]^a[i];
		for(int i=0;i<=n;i++){
			for(int j=i;j<=n;j++){
				if((sum[i]^sum[n]^sum[j])==b[1]&&dp[i][n-j][0]==1&&dp[0][j-i][1]==1){cout<<"Yes\n";write(i,n-j,0);write(0,j-i,1);cout<<"\n";return;}
				if((sum[i]^sum[n]^sum[j])==b[1]&&dp[i][n-j][1]==1&&dp[j-i][0][1]==1){cout<<"Yes\n";write(i,n-j,1);write(j-i,0,1);cout<<"\n";return;}
				if((sum[i]^sum[n]^sum[j])==b[2]&&dp[i][n-j][0]==1&&dp[0][j-i][0]==1){cout<<"Yes\n";write(i,n-j,0);write(0,j-i,0);cout<<"\n";return;}
				if((sum[i]^sum[n]^sum[j])==b[2]&&dp[i][n-j][1]==1&&dp[j-i][0][0]==1){cout<<"Yes\n";write(i,n-j,1);write(j-i,0,0);cout<<"\n";return;}
			}
		}
		cout<<"No\n";
	}
}
namespace solve_D{
	int n,m,sumA,sumB;
	int a[305],b[305];
	void write(){cout<<"Yes\n";for(int i=1;i<=(n-m);i++){cout<<1<<" ";}cout<<"\n";}
	void solve(){
		cin>>n>>m;sumA=0;sumB=0;
		for(int i=1;i<=n;i++){cin>>a[i];sumA^=a[i];}
		for(int i=1;i<=m;i++){cin>>b[i];sumB^=b[i];}
		if(sumA!=sumB){cout<<"No\n";return;}
		int sum=0;
		for(int i=1;i<=n;i++){
			for(int j=1;j<=m;j++){
				int now=0;
				while((now+j)<=m&&(now+i)<=n&&a[i+now]==b[j+now])	now++;
				sum=max(sum,now);
			}
		}
		if(sum<((m<<1)-n)){cout<<"No\n";return;}
		write();
	}
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T,Id;cin>>Id>>T;
	if(Id==1||Id==2){while(T--){solve_A::solve();}}
	if(Id==3){while(T--){solve_B::solve();}}
	if(Id==4||Id==5||Id==6){while(T--){solve_C::solve();}}
	if(Id>=7){while(T--){solve_D::solve();}}
	return 0;
}
