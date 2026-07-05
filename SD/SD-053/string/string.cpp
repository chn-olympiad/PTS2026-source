#include<bits/stdc++.h>
using namespace std;
int c,T;
int n,m;
string s;
int a[20];
bitset<2005>dp[205][55];//第 i 位连续 j 个 0 凑出来 k 是否可行 
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n>>m>>s;
		s=" "+s;
		if(c<=3){
			int win=0;
			for(int i=n;i<=15;i++){
				for(int j=0;j<=1<<i;j++){
					if(win)break;
					for(int k=1;k<=i;k++){
						if(j&(1<<(k-1)))a[k]=1;
						else a[k]=0;
					}
					int ff=0;
					for(int k=1;k+n-1<=i;k++){
						int f=1;
						for(int l=k;l<=k+n-1;l++){
							if(a[l]!=s[l-k+1]-'0')f=0;
						}
						if(f)ff=1;
					}
					if(!ff)continue;
					int cnt=0;
					for(int l=1;l<=i;l++){
						for(int r=l;r<=i;r++){
							int len=r-l+1;
							int qwq=2;
							for(int k=1;k<=min(n,len);k++){
								if(s[k]-'0'<a[k+l-1]){
									qwq=0;break;
								}
								if(s[k]-'0'>a[k+l-1]){
									qwq=1;break;
								}
							}
							if(qwq==2){
								if(n>len)qwq=1;
								else qwq=0;
							}
							cnt+=qwq;
						}
					}
					if(cnt==m){
						win=1;
						for(int k=1;k<=i;k++)cout<<a[k];
						cout<<'\n';
					}
				}
			}
			if(!win)cout<<"Impossible\n";
		}
		if(c>=4&&c<=6){
			if(m<(2+n)*(n-1)/2||n==1){
				cout<<"Impossible\n";
				continue;
			}
			dp[n][n][(2+n)*(n-1)/2]=1;
			int f=0;
			for(int i=n+1;i<=200;i++){
				if(f)break;
				for(int j=1;j<=i;j++)dp[i][0]|=dp[i-1][j];
				for(int j=1;j<=i;j++){
					for(int k=1;k<=i;k++){
					    if(dp[i-1][j-1][k]){
					    	dp[i][j][k+min(n-1,j)]=1;
						}
					}
					if(dp[i][j][m]){
						f=1;
						int now=j;
						break;
					}
				}
			}
			if(!f)cout<<"Impossible\n";
			/*
			int now=0,cnt=0;
			while(cnt<m){
				if(cnt+min(now+1,n-1)>m)cout<<1,now=0;
				else cout<<0,cnt+=min(now+1,n-1),now++;
			}
			cout<<'\n';*/
		}
	}
	return 0;
}
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
