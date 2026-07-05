#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=210,M=2010;
char s[N],sbr[N];
int n,m;
bitset<2010> f[M];
int cmpbr(int l,int r){
	for(int i=l;i<=r&&i<=l+n-1;i++)if(sbr[i]^s[i-l+1])return sbr[i]<s[i-l+1]?1:-1;
	return (r-l+1==n?0:(r-l+1<n?1:-1));
}
void printbr(int i,int j,int flg){
	for(int k=1;k<=i&&(k<=n-1?k*(k+1)/2:n*(n-1)/2+(n-1)*(k-n+1))<=j;k++)if(f[max(i-k-1,0ll)][j-(k<=n-1?k*(k+1)/2:n*(n-1)/2+(n-1)*(k-n+1))]){
		printbr(max(i-k-1,0ll),j-(k<=n-1?k*(k+1)/2:n*(n-1)/2+(n-1)*(k-n+1)),1);
		for(int ii=0;ii<k;ii++)putchar('0');
		if(flg)putchar('1');
		break;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int tes,T;cin>>tes>>T;
	while(T--){
		scanf("%lld%lld%s",&n,&m,s+1);
		if(tes<=3){
			int flg=0;
			for(int i=n;i<=15;i++){
				for(int j=0;j<(1<<i)-1;j++){
					for(int k=0;k<i;k++)sbr[k]=48^(j>>k&1);
					int cnt=0,cnt2=0;
					for(int ii=0;ii<i;ii++)
						for(int jj=ii;jj<i;jj++){
							int t=cmpbr(ii,jj);
							if(t==1)cnt++;
							if(t==0)cnt2++;
						}
					if(cnt==m&&cnt2){
						flg=1;
						for(int k=0;k<i;k++)putchar(sbr[k]);puts("");
						break;
					}
				}
				if(flg)break;
			}
			if(!flg)puts("Impossible");
		}
		else if(tes<=6){
			if(n*(n+1)/2-1>m||(n==1&&m)){
				puts("Impossible");
				continue;
			}
			for(int i=n;i<=m;i++)for(int j=1;j<=m;j++)f[i][j]=0;f[0][0]=1;
			for(int i=n;i<=m;i++)if(n*(n-1)/2+(n-1)*(i-n+1)<=m)f[i][n*(n-1)/2+(n-1)*(i-n+1)]=1;
			for(int i=n;i<=m;i++){
				if(f[i][m]){
					printbr(i,m,0),puts("");
					break;
				}
				for(int j=1;i+j+1<=m;j++)f[i+j+1]|=f[i]<<(j<=n-1?j*(j+1)/2:n*(n-1)/2+(n-1)*(j-n+1));
			}
		}
	}
}
