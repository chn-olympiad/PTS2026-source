#include<bits/stdc++.h>
#define mst(a,x) memset(a,x,sizeof a)
#define pii pair<int,int>
#define fir first
#define sec second
using namespace std;
const int N=210,M=3010,INF=0x3f3f3f3f;
int C;
int n,k,a[N];
namespace sol1 {
	const int N=16;
	int b[N],c[N];
	void sol() {
		for(int ln=1;ln<=15;ln++) {
			for(int s=0;s<1<<ln;s++) {
				for(int i=1;i<=ln;i++) b[i]=s>>i-1&1;
				int fg=0;
				for(int i=1;i+n-1<=ln;i++) {
					int ff=1;
					for(int j=1;j<=n;j++) if(b[i+j-1]!=a[j]) ff=0;
					if(ff) fg=1;
				}
				if(!fg) continue;
//				for(int i=1;i<=ln;i++) printf("%d",b[i]); puts("");
				int tt=0;
				for(int i=1;i<=ln;i++) for(int j=i;j<=ln;j++) {
					for(int k=i;k<=j;k++) c[k-i+1]=b[k];
					int rt=0;
					for(int k=1,l=1;k<=j-i+1&&l<=n;k++,l++) {
						if(c[k]<a[l]) {rt=1; break;}
						if(c[k]>a[l]) {rt=-1; break;}
					}
					if(!rt&&j-i+1<n) rt=1;
					if(rt>0) tt++;
				}
//				printf("%d\n",tt);
				if(tt==k) {
					for(int i=1;i<=ln;i++) printf("%d",b[i]);
					puts("");
					return;
				}
			}
		}
		puts("Impossible");
	}
}
namespace sol2 {
	const int M=2010;
	int f[M][2],P[M][2],Q[M][2],R[M][2];
	void sol() {
		if(n==1||k<n*(n+1)/2-1) {
			puts("Impossible");
			return;
		}
		mst(f,0x3f),mst(P,0),mst(Q,0),mst(R,0),f[0][0]=0;
		for(int i=1;i<=k;i++) for(int j=1;;j++) {
			int vl;
			if(j<n) vl=j*(j+1)/2;
			else vl=(n-1)*n/2+(n-1)*(j-n+1);
			if(vl>i) break;
			for(int o=0;o<2;o++) {
				int fg=j>=n;
				if(f[i-vl][o]+j+1<f[i][o|fg]) {
					f[i][o|fg]=f[i-vl][o]+j+1,P[i][o|fg]=i-vl,Q[i][o|fg]=j;
					R[i][o|fg]=o;
				}
			}
		}
		if(f[k][1]==INF) {
			puts("Impossible");
			return;
		}
		int x=k,y=1;
		string as;
		while(x) {
			int p=P[x][y],q=Q[x][y],r=R[x][y];
			if(x<k) as+='1';
			while(q--) as+='0';
			x=p,y=r;
		}
		reverse(as.begin(),as.end()),cout<<as<<"\n";
	}
}
namespace sol3 {
	const int N=105,M=2010;
	int f[N][M][N];
	pii pr[N][M][N];
	void sol() {
		mst(f,0),mst(pr,0);
		f[0][0][0]=1;
		for(int i=0;i<=N-5;i++) for(int j=0;j<=k;j++) for(int p=0;p<=i;p++) if(f[i][j][p]) {
//			if(f[i][j][p]) printf("%d %d %d\n",i,j,p);
			if(j==k&&f[i][j][p]) {
				int x=i,y=j,z=p;
				string as;
				while(x) {
//					printf("%d %d %d %d\n",x,y,z,f[x][y][z]);
					int yy=pr[x][y][z].fir,zz=pr[x][y][z].sec;
					if(z) as+='1';
					else as+='0';
					x--,y=yy,z=zz;
				}
				reverse(as.begin(),as.end());
				cout<<as<<"\n";
				return;
			}
			//append 0
			int nx=j+i+1;
			if(nx<=k) {
				f[i+1][nx][0]=1;
				pr[i+1][nx][0]={j,p};
			}
			//append 1
			nx=j+(p>=n-1?n-1:i+1);
			if(nx<=k) {
				f[i+1][nx][p+1]=1;
				pr[i+1][nx][p+1]={j,p};
			}
		}
		puts("Impossible");
	}
}
void qwq() {
	scanf("%d%d",&n,&k);
	for(int i=1;i<=n;i++) scanf("%1d",&a[i]);
	if(1<=C&&C<=3) return sol1::sol();
	if(4<=C&&C<=6) return sol2::sol();
	if(7<=C&&C<=9) return sol3::sol();
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t=1;
	scanf("%d%d",&C,&t);
	while(t--) qwq();
}
/*
qwq
qwqwq
qwqwqwq

4 1
9 57
000000000
*/
