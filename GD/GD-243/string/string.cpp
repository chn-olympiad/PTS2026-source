#include<bits/stdc++.h>
#define N 10009
using namespace std;
int c,g[17],f=0,n,k;
int val[N],shu[N],dp[N],lst[N],wu[N];
string s;
int a[17],ans[N];
void dfs(int now,int mu){
	if(f==1)return;
	if(now>=mu+1){
		int fl=0;
		for(int l=1;l<=mu;l++){
			int r=l+n-1;
			if(r>mu)break;
			for(int j=l;j<=r;j++){
				if(a[j-l+1]!=g[j])break;
				if(j==r)fl=1;
			}
			if(fl==1)break;
		}
		if(fl==0)return;
		int sum=0;
		for(int l=1;l<=mu;l++)
			for(int r=l;r<=mu;r++){
				int fl=0;
				for(int j=l;j<=r;j++){
					if(j-l+1>n)break;
					if(g[j]<a[j-l+1]){
						fl=1;
						break;
					}	
					if(g[j]>a[j-l+1])break;
					if(j==r&&r-l+2<=n)fl=1;
				}
				sum+=fl;
			}
		if(sum==k){
			for(int l=1;l<=mu;l++)cout<<g[l];
			cout<<"\n";
			f=1;
		}		
		return;
	}
	g[now]=0;
	dfs(now+1,mu);
	g[now]=1;
	dfs(now+1,mu);
}
void solve(){
	f=0;
	scanf("%d%d",&n,&k);
	cin>>s;
	if(1<=c&&c<=3){
		for(int i=1;i<=n;i++)
			a[i]=s[i-1]-'0';
		for(int len=n;len<=15;len++){
			dfs(1,len);
			if(f!=0)return;
		}
		printf("Impossible\n");
		return;
	}
	if(4<=c&&c<=6){
		if((n+2)*(n-1)/2>k||n==1){
			printf("Impossible\n");
			return;
		}
		memset(dp,0x3f,sizeof dp);
		dp[0]=0;
		for(int i=1;i<=n-1;i++)
			shu[i]=i*(i+1)/2,val[i]=i+1;
		for(int j=1;j<=n-1;j++)
			for(int w=shu[j];w<=k;w++)
				if(dp[w-shu[j]]+val[j]<dp[w]){
					dp[w]=dp[w-shu[j]]+val[j];
					lst[w]=w-shu[j],wu[w]=j;
				}
		int now=0,mn=214748364,fir=0;
		for(int i=n;;i++){
			if((2*i+2-n)*(n-1)/2>k)break;
			int nk=k-(2*i+2-n)*(n-1)/2;
			if(i+dp[nk]<mn)mn=i+dp[nk],fir=i;
		}
		for(int i=1;i<=fir;i++)ans[i]=0;
		now=fir;
		k-=(2*fir+2-n)*(n-1)/2;
		while(k!=0){
			ans[++now]=1;
			int nxt=lst[k];
			for(int i=1;i<=wu[k];i++)ans[++now]=0;
			k=nxt;
		}
		for(int i=1;i<=now;i++)cout<<ans[i];
		cout<<"\n";
		return;
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t;
	cin>>c>>t;
	while(t--)solve();	
	return 0;
}
