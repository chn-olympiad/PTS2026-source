#include<bits/stdc++.h>
using namespace std;
int c,T,n,k,m;
char s[205],t[205];
bool cm;
inline void dfs(int x,int y){
	if(x==m+1){
		if(y)return;
		bool b=0;
		for(int i=1;i<=m-n+1;++i){
			b=1;
			for(int j=i,k=1;k<=n;++j,++k)if(t[j]!=s[k]){
				b=0;
				break;
			}
			if(b)break;
		}
		if(b){
			cm=1;
			for(int i=1;i<=m;++i)cout<<t[i];
			cout<<endl;
		}
		return;
	}
	t[x]='0';
	int num=0;
	for(int i=1;i<=x;++i){
		int b=0;
		for(int j=i,k=1;k<=n&&j<=x;++j,++k){
			if(t[j]<s[k]){
				b=1;
				break;
			}
			if(t[j]>s[k]){
				b=2;
				break;
			}
		}
		if(!b&&x-i+1<n)b=1;
		if(b==1){
			++num;
		}
	}
	if(num<=y)dfs(x+1,y-num);
	if(cm)return;
	t[x]='1';
	num=0;
	for(int i=1;i<=x;++i){
		int b=0;
		for(int j=i,k=1;k<=n&&j<=x;++j,++k){
			if(t[j]<s[k]){
				b=1;
				break;
			}
			if(t[j]>s[k]){
				b=2;
				break;
			}
		}
		if(!b&&x-i+1<n)b=1;
		if(b==1){
			++num;
		}
	}
	if(num<=y)dfs(x+1,y-num);
}
int f[2001],v[2001],pre[2001],g[2050][2][51][2001];
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&c,&T);
	while(T--){
		scanf("%d%d",&n,&k);
		scanf("%s",s+1);
		if(c<=3){
			cm=0;
			for(m=n;m<=15;++m){
				dfs(1,k);
				if(cm)break;
			}
			if(!cm)puts("Impossible");
			continue;
		}
		if(c<=6){
			if(n==1&&k)puts("Impossible");
			else{
				if(k<(n+2)*(n-1)/2)puts("Impossible");
				else{
					cm=0;
					for(int i=1;;++i){
						if(i<=n-1)v[i]=(1+i)*i/2;
						else v[i]=(n-1)*(i+i-n+2)/2;
						if(v[i]>k)break;
						if(v[i]==k){
							cm=1;
							for(int j=1;j<=i;++j)putchar('0');
							break;
						}
					}
					if(!cm){
						for(int i=0;i<=k;++i)f[i]=1e9;
						for(int i=n;;++i){
							if(v[i]>k)break;
							f[v[i]]=i+1;
							pre[v[i]]=i;
						}
						for(int i=0;i<k;++i){
							for(int j=1;i+v[j]<=k;++j){
								if(f[i+v[j]]>f[i]+j+1){
									f[i+v[j]]=f[i]+j+1;
									pre[i+v[j]]=j;
								}
							}
						}
						int now=k;
						while(now){
							if(now!=k)putchar('1');
							for(int i=1;i<=pre[now];++i)putchar('0');
							now-=v[pre[now]];
						}
					}
					printf("\n");
				}
			}
			continue;
		}
		if(c<=9){
			int maxl=k+1;
			if(n!=1)maxl=ceil((double)k/(double)(n-1)+(double)n/2.0);
			g[0][0][n-1][0]=1;
			cm=0;
			for(int i=1;i<=maxl;++i){
				for(int o=0;o<2;++o)for(int j=0;j<=n-1;++j)for(int v=0;v<=k;++v)g[i][o][j][v]=0;
				if(i>=n){
					for(int j=0;j<=n-1;++j){
						for(int v=0;v<=k;++v){
							if(g[i-n][0][j][v]){
								int num=n-j-1;
								int u=v+num*(i-n+num+i-n+1)/2;
								if(n-1<=i-n+num+1)u+=(n-1)*(n-num);
								else u+=(n-2+i-n+num+1)*(n-2-(i-n+num+1)+1)/2+(n-1)*(i-(n-2));
								if(u<=k)g[i][1][n-1][u]=j+1;
							}
						}
					}
				}
				for(int o=0;o<2;++o){
					for(int j=0;j<=n-1;++j){
						for(int v=0;v<=k;++v){
							if(g[i-1][o][j][v]){
								int u=v+i;
								if(u<=k)g[i][o][0][u]=-(j+1);
								u=v;
								if(j==n-1)u+=min(n-1,i);
								else u+=i;
								if(u<=k)g[i][o][min(j+1,n-1)][u]=-(n+j+1);
							}
						}
					}
				}
				for(int j=0;j<=n-1;++j){
					if(g[i][1][j][k]){
						int x=i,o=1,y=j,z=k;
						while(x){
							int jjx=g[x][o][y][z];
							if(jjx>0){
								--jjx;
								for(int v=1;v<=n;++v)putchar('1');
								int num=n-jjx-1;
								int u=z-num*(x-n+num+x-n+1)/2;
								if(n-1<=x-n+num+1)u-=(n-1)*(n-num);
								else u-=(n-2+x-n+num+1)*(n-2-(x-n+num+1)+1)/2+(n-1)*(x-(n-2));
								x-=n,o=0,y=jjx,z=u;
							}
							else{
								jjx=-jjx;
								--jjx;
								if(jjx<n){
									putchar('0');
									z-=x;
								}
								else{
									putchar('1');
									jjx-=n;
									if(jjx==n-1)z-=min(n-1,x);
									else z-=x;
								}
								--x,y=jjx;
							}
						}
						cm=1;
						printf("\n");
						break;
					}
				}
				if(cm)break;
			}
			if(!cm)puts("Impossible");
			continue;
		}
			int maxl=k+1;
			g[0][0][n-1][0]=1;
			cm=0;
			for(int i=1;i<=maxl;++i){
				for(int o=0;o<2;++o)for(int j=0;j<=n-1;++j)for(int v=0;v<=k;++v)g[i][o][j][v]=0;
				if(i>=n){
					for(int j=0;j<=n-1;++j){
						for(int v=0;v<=k;++v){
							if(g[i-n][0][j][v]){
								int num=n-j-1;
								int u=v+num*(i-n+num+i-n+1)/2;
								if(n-1<=i-n+num+1)u+=(n-1)*(n-num);
								else u+=(n-2+i-n+num+1)*(n-2-(i-n+num+1)+1)/2+(n-1)*(i-(n-2));
								if(u<=k)g[i][1][n-1][u]=j+1;
							}
						}
					}
				}
				for(int o=0;o<2;++o){
					for(int j=0;j<=n-1;++j){
						for(int v=0;v<=k;++v){
							if(g[i-1][o][j][v]){
								int u=v+i;
								if(u<=k)g[i][o][0][u]=-(j+1);
								u=v;
								if(j==n-1)u+=min(n-1,i);
								else u+=i;
								if(u<=k)g[i][o][min(j+1,n-1)][u]=-(n+j+1);
							}
						}
					}
				}
				for(int j=0;j<=n-1;++j){
					if(g[i][1][j][k]){
						int x=i,o=1,y=j,z=k;
						while(x){
							int jjx=g[x][o][y][z];
							if(jjx>0){
								--jjx;
								for(int v=1;v<=n;++v)putchar('1');
								int num=n-jjx-1;
								int u=z-num*(x-n+num+x-n+1)/2;
								if(n-1<=x-n+num+1)u-=(n-1)*(n-num);
								else u-=(n-2+x-n+num+1)*(n-2-(x-n+num+1)+1)/2+(n-1)*(x-(n-2));
								x-=n,o=0,y=jjx,z=u;
							}
							else{
								jjx=-jjx;
								--jjx;
								if(jjx<n){
									putchar('0');
									z-=x;
								}
								else{
									putchar('1');
									jjx-=n;
									if(jjx==n-1)z-=min(n-1,x);
									else z-=x;
								}
								--x,y=jjx;
							}
						}
						cm=1;
						printf("\n");
						break;
					}
				}
				if(cm)break;
			}
			if(!cm)puts("Impossible");
	}
}
