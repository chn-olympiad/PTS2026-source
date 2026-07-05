#include <bits/stdc++.h>
using namespace std;
const int N=60,K=2010,inf=0x3f3f3f3f,M=210;
int C,t,n,k,f[N],dp[N][K],fr[N][K],sumlen;
char c[M],s[M];
bool mk=0;
int calc(int m){
	int sum=0;
	for(int i=1;i<=m;i++){
		bool f=0;
		for(int j=i;j<=min(i+n-1,m);j++){
			if(f) sum++;
			else if(s[j]==c[j-i+1]&&j-i+1<n) sum++;
			else if(s[j]<c[j-i+1]) sum++,f=1;
			else break;
		}
		if(f) sum+=max(0,m-i-n+1);
	}
	return sum;
}
void dfs2(int p,int lim){
	if(!lim){
		if(calc(p-1)==k) mk=1,sumlen=p-1;
		return;
	}
	s[p]='0';
	dfs2(p+1,lim-1);
	if(mk) return;
	s[p]='1';
	dfs2(p+1,lim-1);
}
void dfs1(int p,int lim){
	if(!lim){
		for(int i=p;i<=p+n-1;i++) s[i]=c[i-p+1];
		dfs2(p+n,sumlen);
		return;
	}
	s[p]='0';
	dfs1(p+1,lim-1);
	if(mk) return;
	s[p]='1';
	dfs1(p+1,lim-1);
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>C>>t;
	while(t--){
		cin>>n>>k;
		for(int i=1;i<=n;i++) cin>>c[i];
		if(n==1&&c[1]=='0'){
			cout<<"Impossible\n";
			continue;
		}
		if(C>=4&&C<=6){
			int m=0;
			for(int i=1;i<=n+1;i++) f[i]=(i+1)*i/2;
			f[n]=f[n-1]+n-1;
			k-=f[n];
			if(k<0){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=1;i<=n;i++) m+=f[i];
			m=min(m,k);
			dp[0][0]=0;
			for(int i=1;i<=m;i++) dp[0][i]=inf;
			for(int i=1;i<=n;i++){
				for(int j=1;j<=m;j++){
					if(j<f[i]) dp[i][j]=dp[i-1][j],fr[i][j]=j;
					else{
						if(dp[i-1][j]>dp[i-1][j-f[i]]+i+1) dp[i][j]=dp[i-1][j-f[i]]+i+1,fr[i][j]=j-f[i];
						else dp[i][j]=dp[i-1][j],fr[i][j]=j;
					}
				}
			}
			int minn=inf,p=0;
			for(int i=0;i<=k;i++){
				if(m+i*(n-1)<k||i*(n-1)>k) continue;
				int x=k-i*(n-1);
				if(i+dp[n][x]<minn) minn=i+dp[n][x],p=i;
			}
			for(int i=1;i<=n+p;i++) cout<<0;
			p=k-p*(n-1);
			for(int i=n;i>=1;i--){
				if(fr[i][p]==p) continue;
				cout<<1;
				for(int j=1;j<=i;j++) cout<<0;
				p=fr[i][p];
			}
			cout<<"\n";
			for(int i=0;i<=n;i++) for(int j=0;j<=m;j++) dp[i][j]=fr[i][j]=0;
		}
		else{
			mk=0;
			for(int i=1;i<=n;i++) s[i]=c[i];
			if(calc(n)>k){
				cout<<"Impossible\n";
				continue;
			}
			for(int i=0;;i++){
				for(int j=0;j<=i;j++){
					sumlen=i-j;
					dfs1(1,j);
					if(mk) break;
				}
				if(mk) break;
			}
			for(int i=1;i<=sumlen;i++) cout<<s[i];
			cout<<"\n";
		} 
	}
	return 0;
}

