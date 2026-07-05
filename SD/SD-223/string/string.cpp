//
#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define rop(i,a,b) for(int i=a;i<b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
#define por(i,a,b) for(int i=a;i>b;i--)
#define endl '\n'
#define pii pair<int,int>
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef double lf;
typedef long double ld;
using namespace std;
int c,t,n,k;
string s,a;
struct{
	void solve(){
		int cnt;
		rep(len,n,15){
			rop(i,0,1<<len){
				cnt=0;
				rep(j,1,len-n+1){
					rep(k,j,j+n-1)
						if(s[k-j+1]-48!=((i>>k-1)&1))
							goto loop1;
					goto loop2;
					loop1:;
				}
				continue;
				loop2:;
				rep(j,1,len){
					int k=1;
					while(k<=n&&((i>>k+j-2)&1)==s[k]-48)
						k++;
					if(k==n+1)
						cnt+=k-2;
					else if(((i>>k+j-2)&1)>s[k]-48)
						cnt+=k-1;
					else
						cnt+=len-j+1;
				}
				if(cnt==k){
					rep(j,1,len)
						cout<<((i>>j-1)&1);
					cout<<endl;
					return; 
				}
			}
		}
		cout<<"Impossible\n";
	}
}solve1;
int dp[3005],lst[3005];
struct{
	void solve(){
		k-=n*(n+1)/2-1;
		if(k<0){
			cout<<"Impossible\n";
			return; 
		}
		memset(dp,0x3f,sizeof(dp));
		memset(lst,0,sizeof(lst));
		dp[0]=0;
		rep(i,1,k){
			for(int j=1;j*(j+1)/2<=i&&j<n;j++)
				dp[i]=min(dp[i],dp[i-j*(j+1)/2]+j);
			for(int j=1;j*(j+1)/2<=i&&j<n;j++)
				if(dp[i]==dp[i-j*(j+1)/2]+j)
					lst[i]=j;
		}
		int ans=0x3f3f3f3f;
		rep(i,0,k/(n-1))
			ans=min(ans,dp[k-i*(n-1)]+i);
		rep(i,0,k/(n-1))
			if(ans==dp[k-i*(n-1)]+i){
				rep(j,1,n+i)
					cout<<0;
				int now=k-i*(n-1);
				while(now){
					cout<<1;
					rep(j,1,lst[now])
						cout<<0;
					now-=lst[now]*(lst[now]+1)/2;
				}
				cout<<endl;
				return;
			}
	}
}solve2;
struct{
	void solve(){
		int len=(sqrt(k*8+1)+1)/2,x=len*(len+1)/2-k-1;
		if(len-n-x<0){
			cout<<"Impossible\n";
			return;
		}
		rep(i,1,len-n-x)
			cout<<0;
		rep(i,1,n)
			cout<<1;
		rep(i,1,x)
			cout<<0;
		cout<<endl;
	}
}solve3;
void solve(){
	cin>>n>>k>>s;
	s=" "+s;
	if(c<=3){
		solve1.solve();
		return;
	}
	if(c>=4&&c<=6){
		solve2.solve();
		return;
	}
	if(c>=7&&c<=9){
		solve3.solve();
		return;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}
/*

*/

