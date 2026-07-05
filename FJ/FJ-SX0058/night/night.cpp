#include<bits/stdc++.h>
using namespace std;
inline int read(){
	char c=getchar();
	int x=0;
	for(;(c<'0')||(c>'9');c=getchar());
	for(;('0'<=c)&&(c<='9');c=getchar()){
		x=(x*10+(c-'0'));
	}
	return x;
}
const int N=2010;
int a[N],b[N],f[110][N];
bool ans;
int dl[N],cr[N];
int n,m;
inline void dfs(int x){
	if(x==n-m+1){
		bool fl=true;
		for(int i=1;i<=m;++i){
			if(f[n-m][i]!=b[i]){
				fl=false;
				break;
			}
		}
		if(fl){
			ans=true;
			for(int i=1;i<=n-m;++i)cr[i]=dl[i];
		}
		return;
	}
	if(ans)return;
	f[x][n-x]=f[x-1][1]^f[x-1][2];
	for(int i=3;i<=n-x+1;++i)f[x][i-2]=f[x-1][i];
	dl[x]=1;
	dfs(x+1);
	f[x][1]=f[x-1][n-x]^f[x-1][n-x+1];
	for(int i=1;i<=n-x-1;++i)f[x][i+1]=f[x-1][i];
	dl[x]=2;
	dfs(x+1);
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C=read(),T=read();
	C*=1;
	while(T--){
		n=read(),m=read();
		for(int i=1;i<=n;++i)a[i]=read();
		for(int i=1;i<=m;++i)b[i]=read();
		if(m==1){
			int sum=0;
			for(int i=1;i<=n;++i)sum=(sum^a[i]);
			if(sum==b[1]){
				printf("Yes\n");
				for(int i=1;i<=n-m;++i)printf("1 ");
				printf("\n");
			}
			else{
				printf("No\n");
			}
			continue;
		}
		ans=false;
		for(int i=1;i<=n;++i)f[0][i]=a[i];
		dfs(1);
		if(ans){
			printf("Yes\n");
			for(int i=1;i<=n-m;++i)printf("%d ",cr[i]);
			printf("\n");
		}
		else{
			printf("No\n");
		}
	}
	return 0;
}
