#include <bits/stdc++.h>
using namespace std;
char ST;
int C,t;
int n,m,sq,lim;
char s[205];
int kmp[205];
int nxt[205][2],val[205][2];
bitset<2005> dp[225][66][152][2];
char ans[3095];
bool full0(){
	for(int i=1;i<=n;++i){
		if(s[i]=='1') return 0;
	}
	return 1;
}
int dp2[2005],from[2005];
int f[2005];
void solve0(){
	if(n==1){
		printf("Impossible\n");
		return;
	}
	for(int i=1;i<=m;++i){
		f[i]=f[i-1]+min(i,n-1);
	}
	memset(dp2,0x3f,sizeof(dp2));
	for(int i=n;f[i]<=m;++i) dp2[f[i]]=i,from[f[i]]=i;
	for(int i=0;i<=m;++i)if(dp2[i]){
		for(int j=1;j<=m;++j)if(i+f[j]<=m){
			if(dp2[i]+j+1<dp2[i+f[j]]){
				dp2[i+f[j]]=dp2[i]+j+1;
				from[i+f[j]]=j;
			}
		}
	}
	if(dp2[m]<=123456){
		int len=0;
		for(int L=m;L;L-=f[from[L]]){
			if(len) ans[++len]='1';
			for(int i=1;i<=from[L];++i) ans[++len]='0';
		}
		ans[len+1]=0;
		printf("%s\n",ans+1);
	}else{
		printf("Impossible\n");
	}
}
char ED;
signed main(){
	// cerr<<"Memory: "<<((&ED)-(&ST))/1024.0/1024.0<<"MB\n";
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&C,&t);
	while(t--){
		scanf("%d%d",&n,&m);
		sq=sqrt(m*2)+1;
		lim=n+sq+5;
		scanf("%s",s+1);
		if(full0()){
			solve0();
			continue;
		}
		kmp[0]=-1;
		for(int i=1,j=-1;i<=n;++i){
			while(~j&&s[j+1]!=s[i]) j=kmp[j];
			kmp[i]=++j;
		}
		if(s[1]=='0'){
			nxt[0][0]=1;
			nxt[0][1]=0;
			val[0][0]=(n==1);
			val[0][1]=1;
		}else{
			nxt[0][0]=0;
			nxt[0][1]=1;
			val[0][0]=0;
			val[0][1]=(n==1);
		}
		for(int i=1;i<=n;++i){
			for(int j=0;j<=1;++j){
				if(s[i+1]==(j+48)){
					nxt[i][j]=i+1;
				}else{
					nxt[i][j]=nxt[kmp[i]][j];
				}
				val[i][j]=val[kmp[i]][j]+(j>(s[i+1]-48)&&i!=n);
				if(i==n-1&&nxt[i][j]==n) ++val[i][j];
			}
		}
		int L=0;
		for(int i=0;i<=m;++i)
			for(int j=0;j<=n;++j)
				for(int k=0;k<=1;++k){
					dp[0][i][j][k].reset();
				}
		dp[0][0][0][0][0]=1;
		while(1){
			++L;
			if(L>lim) break;
			for(int i=0;i<=sq;++i)
				for(int j=0;j<=n;++j)
					for(int k=0;k<=1;++k){
						dp[L][i][j][k].reset();
					}
			for(int i=0;i<=sq;++i)
				for(int j=0;j<=n;++j)
					for(int k=0;k<=1;++k){
						for(int b=0;b<=1;++b){
							int ni=i+1-val[j][b];
							int nj=nxt[j][b];
							int nk=k||nj==n;
							dp[L][ni][nj][nk]|=dp[L-1][i][j][k]<<ni;
						}
					}
			// for(int i=0;i<=sq;++i)
			// 	for(int j=0;j<=n;++j)
			// 		for(int k=0;k<=1;++k)
			// 			for(int V=0;V<=m;++V){
			// 				if(dp[L][i][j][k][V]){
			// 					cerr<<L<<" "<<i<<" "<<j<<" "<<k<<" "<<V<<"\n";
			// 				}
			// 			}
			bool flag=0;
			for(int i=0;i<=sq;++i){
				for(int j=0;j<=n;++j){
					if(dp[L][i][j][1][m]){
						// cerr<<"! "<<i<<" "<<j<<"\n";
						flag=1;
						i=sq+1;
						break;
					}
				}
			}
			if(flag) break;
		}
		if(L>lim){
			printf("Impossible\n");
			continue;
		}
		int I=0,J=0,K=1,V=m;
		for(int i=0;i<=sq;++i)
			for(int j=0;j<=n;++j)
				if(dp[L][i][j][1][m]){
					I=i;J=j;
					i=sq+1;
					break;
				}
		ans[L+1]=0;
		while(L--){
			for(int i=0;i<=sq;++i)
				for(int j=0;j<=n;++j)
					for(int k=0;k<=1;++k){
						for(int b=0;b<=1;++b){
							int ni=i+1-val[j][b];
							int nj=nxt[j][b];
							int nk=k||nj==n;
							if(ni!=I||nj!=J||nk!=K) continue;
							int rV=V-ni;
							if(rV<0) continue;
							if(dp[L][i][j][k][rV]){
								ans[L+1]=b^48;
								I=i;J=j;K=k;V=rV;
								i=sq+1;j=n+1;k=2;b=2;
								break;
							}
						}
					}
		}
		printf("%s\n",ans+1);
	}
	return 0;
}