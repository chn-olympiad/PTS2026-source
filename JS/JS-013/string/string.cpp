#include<bits/stdc++.h>
using namespace std;
int n, k, tc, T, a[205], c[205], dp[2005], las[2005], val[2005], f[105][2005][55], lst[105][2005][55];
string s;
bool eq(int l, int r){
	if(r-l+1!=n)return 0;
	for(int i=l; i<=r; i++)if(c[i]!=a[i-l+1])return 0;
	return 1;
}
bool sm(int l, int r){
	for(int i=l; i<=min(l+n-1,r); i++)if(c[i]!=a[i-l+1])return c[i]<a[i-l+1];
	return r-l+1<n;
}
int calc(int m){
	int flg=0, sum=0;
	for(int i=1; i<=m; i++)for(int j=i; j<=m; j++){
		if(eq(i,j))flg=1;
		if(sm(i,j))sum++;
	}
	if(!flg)return 0;
	return sum;
}
string anss;
void dfs(int x){
	if(!x)return;
	if(x!=k&&x)anss+="1";
	for(int i=1; i<=las[x]; i++)anss+="0";
	dfs(x-val[las[x]]);
}
int lll;
void dfs2(int x, int y, int z){
	if(!x)return;
	// cout<<x<<' '<<y<<' '<<z<<' '<<f[x][y][z]<<'\n';
	if(lst[x][y][z]<0){
		anss+="0";
		dfs2(x-1,y,-lst[x][y][z]-1);
	}
	else{
		anss+="1";
		int v=(z>=n?lll-x+1:0);
		dfs2(x-1,y+v,lst[x][y][z]);
	}
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>tc>>T;
	while(T--){
		cin>>n>>k>>s;
		s=' '+s;
		for(int i=1; i<=n; i++)a[i]=s[i]-'0';
		if(1<=tc&&tc<=3){
			for(int l=n; l<=15; l++){
				for(int i=0; i<(1<<l); i++){
					for(int j=1; j<=l; j++)c[j]=(i>>(j-1))&1;
					if(calc(l)==k){
						for(int i=1; i<=l; i++)cout<<c[i];
						cout<<'\n';
						goto end;
					}
				}
			}
			cout<<"Impossible\n";
			end:;
			continue;
		}
		if(4<=tc&&tc<=6){
			if(n*(n+1)/2-1>k){
				cout<<"Impossible\n";
				continue;
			}
			if(n==1){
				cout<<"Impossible\n";
				continue;
			}
			memset(dp,0x3f,sizeof dp);
			dp[0]=0;
			for(int j=1; j<=k; j++)val[j]=(j<n?j*(j+1)/2:j*(j+1)/2-(j-n+1)*(j-n+2)/2);
			for(int i=0; i<=k; i++){
				for(int j=k; j>=(!i?n:1); j--){
					if(i+val[j]<=k){
						if(dp[i+val[j]]>dp[i]+j+1){
							las[i+val[j]]=j;
							dp[i+val[j]]=dp[i]+j+1;
						}
					}
				}
			}
			anss="";
			dfs(k);
			cout<<anss<<'\n';
			continue;
		}
		if(7<=tc&&tc<=9){
			if(n*(n+1)/2-1>k){
				cout<<"Impossible\n";
				continue;
			}
			for(int l=n; l<=90; l++){
				memset(f,0,sizeof f);
				int ll=l*(l+1)/2-k;
				if(ll<0)continue;
				f[0][ll][0]=1;
				for(int i=1; i<=l; i++){
					for(int j=0; j<=ll; j++)for(int k=0; k<=n; k++)if(f[i-1][j][k]){
						lst[i][j][0]=-k-1;
						f[i][j][0]=1;
						int v=(k>=n-1?l-i+1:0);
						if(j>=v)lst[i][j-v][min(k+1,n)]=k,f[i][j-v][min(k+1,n)]=1;
					}
				}
				int flg=-1;
				for(int k=0; k<=n; k++)if(f[l][0][k])flg=k;
				anss="";
				if(flg!=-1){
					lll=l;
					dfs2(l,0,flg);
					reverse(anss.begin(),anss.end());
					cout<<anss<<'\n';
					goto endd;
				}
			}
			cout<<"Impossible\n";
			endd:;
		}
	}
	return 0;
}