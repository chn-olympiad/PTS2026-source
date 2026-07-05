#include<bits/stdc++.h>
using namespace std;
const int N=205,M=3005;bitset<M>dp[M][N][2];
int T,n,k,cnt[N][2],same[N][2],nxt[N][2],s[N],anss[M];
inline void dfs(int ans,int x,int j,int t,int w) {
	if(!x)return;
	for(int i=0;i<=n;i++) {
		for(int wi=0;wi<=1;wi++) {
			for(int ch=0;ch<=1;ch++) {
				int delta=same[i][ch]+cnt[i][ch]*(ans-x+1);
				if(t>=delta&&nxt[i][ch]==j&&(wi||(nxt[i][ch]==n))==w&&dp[x-1][i][wi][t-delta]) {
					anss[x]=ch;dfs(ans,x-1,i,t-delta,wi);return;
				}
			}
		}
	}
	assert(false);return;
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%*d %d",&T);
	for(;T--;) {
		scanf("%d %d",&n,&k);s[n+1]=-1;s[0]=-1;
		for(int i=1;i<=n;i++)scanf("%1d",&s[i]);
		bool xingzhi=true;
		for(int i=1;i<=n;i++)xingzhi&=(s[i]==0);
		for(int i=0;i<=n;i++) {
			for(int ch=0;ch<=1;ch++) {
				//s[1,i]+ch
				cnt[i][ch]=0;nxt[i][ch]=0;same[i][ch]=0;
				if(s[1]==ch) {
					if(i+1<n||n>1)same[i][ch]++;nxt[i][ch]=1;
				}
				else if(s[1]>ch)cnt[i][ch]++;
				for(int j=i;j>=1;j--) {
					if(xingzhi&&j==n)continue;
					bool flag=true;
					for(int t=0;t<=i-j;t++)
						if(s[t+1]!=s[j+t]){flag=false;break;}
					if(flag) {
						if(s[(i-j+1)+1]==ch) {
							if(i+1<n||j>1)same[i][ch]++;nxt[i][ch]=(i-j+1)+1;
						}
						else if(s[(i-j+1)+1]>ch)cnt[i][ch]++;
					}
				}
			}
			//printf("(%d,%d)(%d,%d)(%d,%d)\n",cnt[i][0],cnt[i][1],same[i][0],same[i][1],nxt[i][0],nxt[i][1]);
		}
		int ans=n,lim;bool flag=false;
		if(n==1)lim=k+5;else lim=k/(n-1)+n+5;
		for(;ans<=lim;ans++) {
			for(int x=0;x<=ans;x++)
				for(int i=0;i<=n;i++)memset(dp[x][i],0x00,sizeof(dp[x][i]));
			dp[0][0][0][0]=true;
			for(int x=0;x<ans;x++) {
				for(int j=0;j<=n;j++)
					for(int ch=0;ch<=1;ch++) {
						int delta=same[j][ch]+cnt[j][ch]*(ans-x);
						if(nxt[j][ch]==n) {
							dp[x+1][nxt[j][ch]][1]|=(dp[x][j][0]<<delta);
							dp[x+1][nxt[j][ch]][1]|=(dp[x][j][1]<<delta);
						}
						else {
							dp[x+1][nxt[j][ch]][0]|=(dp[x][j][0]<<delta);
							dp[x+1][nxt[j][ch]][1]|=(dp[x][j][1]<<delta);
						}
					}
			}
			for(int j=0;j<=n;j++)
				if(dp[ans][j][1][k]) {
					flag=true;dfs(ans,ans,j,k,1);break;
				}
			if(flag)break;
		}
		if(!flag) {
			puts("Impossible");continue;
		}
		for(int i=1;i<=ans;i++)
			printf("%d",anss[i]);puts("");
	}
	return 0;
}

