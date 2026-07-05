#include<bits/stdc++.h>
#define FL(i,a,b) for(int i=(a);i<=(b);i++)
#define FR(i,a,b) for(int i=(a);i>=(b);i--)
#define ll long long
#define ld long double
#define PII pair<int,int>
using namespace std;
const int MAXN = 250 + 10;

int n,m;
int a[MAXN],b[MAXN],c[MAXN<<2];
int ans[MAXN],ch[MAXN];
bool Fg;

void dfs(int d,int l,int r){
	if(Fg) return ;
//	printf("d=%d\n",d);
//	FL(i,l,r) printf("%d ",c[i]);
//	puts("");
	if(d>n-m){
		bool fg=1;
		FL(i,l,r){
			if(c[i]!=b[i-l+1]){
				fg=0;
				break;
			}
		}
		if(!fg) return ;
//		puts("out");
//		FL(i,l,r) printf("%d ",c[i]);
		Fg=1;
		FL(i,1,n-m) ans[i]=ch[i];
		return ;
	}
	int pl=l,pr=r,pc1=c[pl],pc2=c[pl+1],val=c[pl]^c[pl+1];
	ch[d]=1,c[++pr]=val,pl+=2;
	dfs(d+1,pl,pr);
	c[l]=pc1,c[l+1]=pc2;
	pl=l,pr=r,pc1=c[pr],pc2=c[pr-1],val=c[pr]^c[pr-1];
	ch[d]=2,c[--pl]=val,pr-=2;
	dfs(d+1,pl,pr);
	c[r]=pc1,c[r-1]=pc2;
}

int main(){
//	freopen("night1.in","r",stdin);
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int ID,Num;
	scanf("%d%d",&ID,&Num);
	while(Num--){
		scanf("%d%d",&n,&m),Fg=0;
		FL(i,1,n) scanf("%d",&a[i]);
		FL(i,1,m) scanf("%d",&b[i]);
		FL(i,1,n) c[i+n]=a[i];
		dfs(1,1+n,n+n);	
		if(Fg){
			puts("Yes");
			FL(i,1,n-m) printf("%d ",ans[i]);
			puts("");
		}
		else puts("No");
	}
}
