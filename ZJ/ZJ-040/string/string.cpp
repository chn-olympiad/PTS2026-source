#include <bits/stdc++.h>
using namespace std;
using ll=long long;
namespace A{
	int n,k;
	string s;
	void mymain(){
		cin>>n>>k;
		cin>>s;
		int f=0;
		for(int len=1;len<=15;len++){
			for(int msk=0;msk<(1<<len);msk++){
				int cnt=0,ff=0;
				for(int l=0;l<len;l++){
					int ok=0;
					for(int r=l;r<len;r++){
						if(!ok&&(r-l>=n||((msk>>r)&1)>s[r-l]-'0')) break;
						if(!ok&&r-l<n&&((msk>>r)&1)<s[r-l]-'0') ok=1;
						if(ok||r-l<n-1) cnt++;
					}
					int p=0;
					for(int r=l;r<len;r++){
						if(r-l<n&&((msk>>r)&1)==s[r-l]-'0') p++;
					}
					if(p==n) ff=1;
				}
				if(cnt==k&&ff==1){
					f=1;
					for(int i=0;i<len;i++) cout<<((msk>>i)&1);
					cout<<'\n';
					return;
				}
			}
		}
		if(!f) cout<<"Impossble\n";
	}
}
namespace B{
	const int maxn=2e3+5;
	const int inf=0x3f3f3f3f;
	int n,k;
	string s;
	int a[maxn];
	int dp[maxn][maxn],pre[maxn][maxn];
	void mymain(){
		cin>>n>>k;
		cin>>s;
		for(int i=1;i<=k;i++){
			a[i]=0;
			for(int j=1;j<=i&&j<n;j++){
				a[i]+=i-j+1;
			}
		}
		for(int i=0;i<=k;i++) dp[0][i]=inf,pre[0][i]=0;
		for(int i=n;i<=k;i++) if(a[i]<=k) dp[0][a[i]]=i+1,pre[0][a[i]]=i;
		for(int i=1;i<=k;i++){
			for(int j=0;j<=k;j++){
				dp[i][j]=dp[i-1][j],pre[i][j]=pre[i-1][j];
				if(j>=a[i]&&dp[i][j-a[i]]+i+1<dp[i][j]){
					dp[i][j]=dp[i][j-a[i]]+i+1;
					pre[i][j]=i;
				}
			}
		}
		if(dp[k][k]>=inf) return cout<<"Impossble\n",void();
		int x=k,y=k;
		int T=10;
		while(T--&&y){
			int t=pre[x][y];
			for(int i=1;i<=t;i++) cout<<0;
			x=t,y-=a[t];
			if(y) cout<<1;
		}
		cout<<'\n';
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int Typ,_;
	cin>>Typ>>_;
	if(Typ<=3){
		while(_--) A::mymain();
	}else if(Typ<=6){
		while(_--) B::mymain();
	}
	return 0;
}
