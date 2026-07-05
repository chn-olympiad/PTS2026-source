#include<cstdio>
using namespace std;
template<typename T>
void read(T &x){
	char ch=getchar();x=0;
	bool fg=0;
	while(ch!='-'&&(ch<'0'||ch>'9')) ch=getchar();
	if(ch=='-') fg=1,ch=getchar();
	while(ch>='0'&&ch<='9')
		x=(x<<3)+(x<<1)+(ch-'0'),ch=getchar();
	x=(fg?-x:x);
	return ;
}
int n,m,k,z,x,s,p,y;
int a[255],b[255],c[1005];
int ans[255];
int f[255][255][2];
int q[255];
bool fg;
bool check(){
	int l=n+1,r=2*n;
	for(int i=l;i<=r;i++) c[i]=a[i-l+1];
	for(int i=1;i<=n-m;i++){
		if(ans[i]==1) ++r,c[r]=c[l]^c[l+1],l+=2;
		else l--,c[l]=c[r]^c[r-1],r-=2;
		// for(int i=l;i<=r;i++)
		// 	printf("%d ",c[i]);
		// printf("\n");
	}
	// for(int i=l;i<=r;i++)
	// 	printf("%d ",c[i]);
	// printf("\n");
	for(int i=1;i<=m;i++)
		if(c[i-1+l]!=b[i]) return 0;
	return 1;
}
void dfs(int xx){
	if(xx>n-m){
		if(check()==1) fg=1;
		return ;
	}
	ans[xx]=1;
	dfs(xx+1);
	if(fg==1) return ;
	ans[xx]=2;
	dfs(xx+1);
	return ;
}
int main(){
	//night
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int id,tz;
	read(id),read(tz);
	while(tz--){
		fg=0;
		read(n),read(m);
		for(int i=1;i<=n;i++) read(a[i]);
		for(int i=1;i<=m;i++) read(b[i]);
		if(m==1){
			s=0;
			for(int i=1;i<=n;i++) s^=a[i];
			if(s!=b[1]) printf("No\n");
			else{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)
					printf("1 ");
				printf("\n");
			}
			continue;
		}
		if(n<=16){
			dfs(1);
			if(fg==0) printf("No\n");
			else{
				printf("Yes\n");
				for(int i=1;i<=n-m;i++)
					printf("%d ",ans[i]);
				printf("\n");
			}
			continue;
		}
		if(id>=7&&id<=11){
			if(n==3){
				printf("Yes\n\n");
				continue;
			}
			for(int i=4;i<=n;i++)
				q[i]=q[i-1]^a[i];
			for(int i=1;i<=n;i++){
				for(int j=1;j<=m;j++)
					f[i][j][0]=-1,f[i][j][1]=-1;
			}
			f[3][3][0]=0;
			for(int i=3;i<n;i++){
				for(int j=3;j<m;j++){
					if(f[i][j][0]!=-1){
						if(a[i+1]==b[j+1])
							f[i+1][j+1][0]=1,f[i+1][j+1][1]=1;
					}
					if(f[i][j][0]!=-1||f[i][j][1]!=-1){
						for(int u=0;u*3+4+i<=n;u++){
							if((q[u*3+4+i]^q[i])==b[j+1])
								f[u*3+4+i][j+1][1]=u*3+4;
						}
					}
				}
			}
			if(f[n][m][1]==-1) printf("No\n");
			else{
				printf("Yes\n");
				x=n,y=m,z=0;
				int tp=1;
				int cnt=0;
				while(x>3){
					if(f[x][y][tp]==1) x--,y--,tp=0;
					else{
						++cnt;
						for(int u=1;u*3+4<=f[x][y][tp];u++){
							ans[++z]=2,ans[++z]=2,ans[++z]=1;
						}
						x-=f[x][y][tp],y--;
						ans[++z]=2,ans[++z]=2;
					}
				}
				for(int i=1;i<=cnt;i++) ans[++z]=1;
				for(int i=1;i<=n-m;i++)
					printf("%d ",ans[i]);
				printf("\n");
			}
			continue;
		}
	}
	return 0;
}