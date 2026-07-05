#include<bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
int read(){
	int x=0,f=1;
	char c=getchar();
	while(c<'0'||c>'9'){
		if(c=='-')f=-f;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*f;
}
const int N=205,K=2e3+5;
int n;
int a[N];
int f[K][2];
int g[K][2];
char c[N];
int ans[K];
int pl(int x){
	if(x>=n)return (x+x-n+2)*(n-1)/2;
	else return x*(x+1)/2;
}
void slB(){
	int k;
	cin>>n>>k;
	cin>>c+1;
	memset(f,0x3f,sizeof(f));
	memset(g,0,sizeof(g));
	f[0][0]=0;
	for(int i=0;i<k;i++){
		for(int j=1;i+pl(j)<=k;j++){
			if(j>=n){
				int kl=f[i][0]+(i!=0)+j;
				if(kl<f[i+pl(j)][1]){
					f[i+pl(j)][1]=kl;
					g[i+pl(j)][1]=j*2;
				}
				kl=f[i][1]+(i!=0)+j;
				if(kl<f[i+pl(j)][1]){
					f[i+pl(j)][1]=kl;
					g[i+pl(j)][1]=j*2+1;
				}
			}
			else{
				int kl=f[i][0]+(i!=0)+j;
				if(kl<f[i+pl(j)][0]){
					f[i+pl(j)][0]=kl;
					g[i+pl(j)][0]=j*2;
				}
				kl=f[i][1]+(i!=0)+j;
				if(kl<f[i+pl(j)][1]){
					f[i+pl(j)][1]=kl;
					g[i+pl(j)][1]=j*2+1;
				}
			}
		}
	}
	int x=g[k][1],cnt=0,pp=k;
	if(f[k][1]>=1e7){
		cout<<"Impossible\n";
		return;
	}
	while(x>=2){
//		cout<<x<<"\n";
		ans[++cnt]=x/2;
		int kk=g[pp-pl(x/2)][x%2];
		pp-=pl(x/2);
		x=kk;
	}
	for(int i=1;i<=cnt;i++){
		if(i!=1)cout<<'1';
		for(int j=1;j<=ans[i];j++)cout<<'0';
	}
	cout<<"\n";
}
int b[N],m;
void sl(){
	cin>>n>>m;
	cin>>c+1;
	for(int i=1;i<=n;i++){
		a[i]=c[i]-'0';
	}
	for(int j=n;j<=15;j++){
		for(int s=0;s<(1<<j);s++){
			
			for(int i=1;i<=j;i++){
				b[i]=((s&(1<<i-1))>0);
			}
			bool se=0;
			for(int i=1;n+i-1<=j;i++){
				bool flag=1;
				for(int k=1;k<=n;k++){
					if(b[k+i-1]!=a[k])flag=0;
				}
				se|=flag;
			}
//			if(j==4&&s==5)cout<<"?\n";
			if(!se)continue;
			int ans=0;
			for(int i=1;i<=j;i++){
				int flag=0;
				for(int k=i;k<=j;k++){
					if(!flag){
						if(k-i+1>n){
							break;
						}
						if(b[k]>a[k-i+1]){
							break;
						}
						if(b[k]<a[k-i+1]){
							flag=1;
							ans++;
						}
						else if(k-i+1<n)ans++;
					}
					else {
						ans++;
					}
				}
			}
			if(ans==m){
				for(int i=1;i<=j;i++)cout<<b[i];
				cout<<"\n";
				return ;
			}
		}
	}
	cout<<"Impossible\n";
}
//int gg[105][2005][2][2];
//int h[4][105][2005][2][2];
//int pj(int x,int y,int p){
//	if(p==0)return (x+y+x+1)*y/2;
//	if(y<n)return (x+y+x+1)*y/2;
//	return (x+n-1+x+1)*(n-1)/2;
//}
void slC(){
	cin>>n>>m;
	cin>>c+1;
	memset(ans,0,sizeof(ans));
	if(n*(n+1)/2-1>m){
		cout<<"Impossible\n";
		return ;
	}
	for(int j=1;j<=100;j++){
		if(j*(j+1)/2>m&&j*(j+1)/2-(j-n+1)<=m){
			int t=j*(j+1)/2-m;
			for(int i=j-t+1;i>=j-t+1-n+1;i--)ans[i]=1;
			for(int i=1;i<=j;i++)cout<<ans[i];
			cout<<"\n";
			return ;
		}
	}
//	memset(gg,0,sizeof(gg));
//	memset(h,0,sizeof(h));
//	gg[0][0][0][0]=gg[0][0][0][1]=1;
//	for(int i=0;i<=100;i++){
//		for(int j=1;j+i-1<=100;j++){
//			for(int k=0;k<=m;k++){
//				if(k+pj(i,j,1)<=m){
//					if(j<n){
//						if(gg[i][k][0][0]){
//							gg[i+j][k+pj(i,j,1)][0][1]=1;
//							h[0][i+j][k+pj(i,j,1)][0][1]=i;
//							h[1][i+j][k+pj(i,j,1)][0][1]=k;
//							h[2][i+j][k+pj(i,j,1)][0][1]=0;
//							h[3][i+j][k+pj(i,j,1)][0][1]=1;
//						}
//						if(gg[i][k][1][0]){
//							gg[i+j][k+pj(i,j,1)][1][1]=1;
//							h[0][i+j][k+pj(i,j,1)][1][1]=i;
//							h[1][i+j][k+pj(i,j,1)][1][1]=k;
//							h[2][i+j][k+pj(i,j,1)][1][1]=1;
//							h[3][i+j][k+pj(i,j,1)][1][1]=1;
//						}
//					}
//					else {
//						if(gg[i][k][0][0]){
//							gg[i+j][k+pj(i,j,1)][1][1]=1;
//							h[0][i+j][k+pj(i,j,1)][1][1]=i;
//							h[1][i+j][k+pj(i,j,1)][1][1]=k;
//							h[2][i+j][k+pj(i,j,1)][1][1]=0;
//							h[3][i+j][k+pj(i,j,1)][1][1]=1;
//						}
//						if(gg[i][k][1][0]){
//							gg[i+j][k+pj(i,j,1)][1][1]=1;
//							h[0][i+j][k+pj(i,j,1)][1][1]=i;
//							h[1][i+j][k+pj(i,j,1)][1][1]=k;
//							h[2][i+j][k+pj(i,j,1)][1][1]=1;
//							h[3][i+j][k+pj(i,j,1)][1][1]=1;
//						}
//					}
//				}
//				if(k+pj(i,j,0)<=m){
//					if(gg[i][k][0][1]){
//						gg[i+j][k+pj(i,j,0)][0][0]=1;
//						h[0][i+j][k+pj(i,j,0)][0][0]=i;
//						h[1][i+j][k+pj(i,j,0)][0][0]=k;
//						h[2][i+j][k+pj(i,j,0)][0][0]=0;
//						h[3][i+j][k+pj(i,j,0)][0][0]=0;
//					}
//					if(gg[i][k][1][1]){
//						gg[i+j][k+pj(i,j,0)][1][0]=1;
//						h[0][i+j][k+pj(i,j,0)][1][0]=i;
//						h[1][i+j][k+pj(i,j,0)][1][0]=k;
//						h[2][i+j][k+pj(i,j,0)][1][0]=1;
//						h[3][i+j][k+pj(i,j,0)][1][0]=0;
//					}
//				}
//			}
//		}
//	}
//	for(int i=1;i<=100;i++){
//		if(gg[i][m][1][1]){
//			int x=i,y=m,p=1,po=1;
//			while(x){
//				for(int j=x;j>=h[0][x][y][p][po]+1;j--)ans[j]=h[3][x][y][p][po];
//				int xx=h[0][x][y][p][po],yy=h[1][x][y][p][po],pp=h[2][x][y][p][po];
//				po^=1;
//				x=xx,y=yy,p=pp;
//			}
//			for(int j=1;j<=i;j++)cout<<ans[i];
//			cout<<"\n";
//			return;
//		}
//		if(gg[i][m][1][0]){
//			int x=i,y=m,p=1,po=0;
//			while(x){
//				for(int j=x;j>=h[0][x][y][p][po]+1;j--)ans[j]=h[3][x][y][p][po];
//				int xx=h[0][x][y][p][po],yy=h[1][x][y][p][po],pp=h[2][x][y][p][po];
//				po^=1;
//				x=xx,y=yy,p=pp;
//			}
//			for(int j=1;j<=i;j++)cout<<ans[i];
//			cout<<"\n";
//			return;
//		}
//	}
//	cout<<"Impossible\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=read(),t=1;
	cin>>t;
	if(c<=3)while(t--)sl();
	else if(c<=6)while(t--)slB();
	else while(t--)slC();
	return 0;
}

