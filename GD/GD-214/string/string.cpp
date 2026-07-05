#include<bits/stdc++.h>
#define wujie cout<<"Impossible\n"
using namespace std;
int _,t,n,k;string s;
bool all0(){for(int i=1;i<=n;i++)if(s[i]!='0')return 0;return 1;}
namespace sub1{
	int dp[2105][2105],to1[2105][2105],to2[2105][2105];
	void print(int i,int j){
		if(!to1[i][j]){
			for(int i=1;i<=n;i++)cout<<0;
			return;
		}
		print(to1[i][j],to2[i][j]);
		cout<<(j==0);
	}
	void main(){
		if(n*(n+1)/2-1>k)return wujie,void();
		queue<pair<int,int>>q;
		q.push({n*(n+1)/2-1,n});
		memset(dp,0x3f,sizeof(dp)),dp[n*(n+1)/2-1][n]=n;
		memset(to1,0,sizeof(to1)),memset(to2,0,sizeof(to2));
		while(!q.empty()){
			int d=q.front().first,l=q.front().second;q.pop();
			if(d>k||l>k)continue;
			if(dp[d+min(l+1,n-1)][l+1]>dp[d][l]+1){
				dp[d+min(l+1,n-1)][l+1]=dp[d][l]+1;
				to1[d+min(l+1,n-1)][l+1]=d,to2[d+min(l+1,n-1)][l+1]=l;
				q.push({d+min(l+1,n-1),l+1});
			}
			if(dp[d][0]>dp[d][l]+1){
				dp[d][0]=dp[d][l]+1;
				to1[d][0]=d,to2[d][0]=l;
				q.push({d,0});
			}
		}
		int pl=0;
		for(int i=1;i<=2100;i++)if(dp[k][i]<dp[k][pl])pl=i;
		if(dp[k][pl]==0x3f3f3f3f)return wujie,void();
		print(k,pl);cout<<'\n';
	}
}
namespace sub2{
	int dat[20];
	int find(int x){
		for(int s=0;s<(1<<x);s++){
			int fl=0;
			for(int i=0;i<=x-n&&!fl;i++){
				if((s>>i&((1<<n)-1))==dat[n])fl=1;
			}
			if(!fl)continue;
			int cnt=0;
			for(int i=0;i<x;i++)for(int j=i;j<x;j++){
				int len=min(n,j-i+1);
				int x=dat[len],y=(s>>(j+1-len)&((1<<len)-1));
//				cerr<<s<<' '<<i<<' '<<j<<' '<<x<<' '<<y<<'\n';
				if(y<x||(y==x&&j-i+1<n))cnt++;
			}
			if(cnt==k)return s;
		}
		return -1;
	}
	void main(){
		dat[0]=0;
		for(int i=1;i<=n;i++)dat[i]=dat[i-1]*2+(s[i]=='1');
		for(int i=n;i<=15;i++){
			int x=find(i);
			if(x!=-1){
				for(int j=i-1;j>=0;j--)cout<<((x>>j)&1);
				cout<<'\n';
				return;
			}
		}
		wujie;
	}
}
void solve(){
	cin>>n>>k>>s;s=' '+s;
	if(n<=50&&k<=2000&&all0())sub1::main();
	else sub2::main();
}
int main(){
//	system("fc string.ans string.out");return 0;
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>_>>t;while(t--)solve();
} 
