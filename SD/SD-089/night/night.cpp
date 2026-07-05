#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N=200010;
int n,m,ans[N],p[N],q[N],a[N],b[N],ok,st[210][210],stt[N];
void dfs(int u,int ll,int rr){
	if(u==m){
		for(int i=ll;i<=rr;i++)if(q[i]^b[i-ll+1])return;
		ok=1;
		for(int i=n;i>m;i--)ans[i]=p[i];
		return;
	}
	int x=q[ll],y=q[ll+1];
	q[rr+1]=x^y,p[u]=1;
	dfs(u-1,ll+2,rr+1);q[ll]=x,q[ll+1]=y;
	x=q[rr],y=q[rr-1];
	q[ll-1]=x^y,p[u]=2;
	dfs(u-1,ll-1,rr-2);q[rr]=x,q[rr-1]=y;
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int tes,T;cin>>tes>>T;
	while(T--){
		scanf("%lld%lld",&n,&m);
		for(int i=1;i<=n;i++)scanf("%lld",a+i);
		for(int i=1;i<=m;i++)scanf("%lld",b+i);
		if(m==1){
			int res=0;
			for(int i=1;i<=n;i++)res^=a[i];
			if(res==b[1]){
				puts("Yes");
				for(int i=1;i<n;i++)printf("1 ");
				puts("");
			}
			else puts("No");
			continue;
		}
		if(n<=16){
			ok=0;
			for(int i=1;i<=n;i++)q[i+n]=a[i];
			dfs(n,n+1,n+n);
			if(ok){
				puts("Yes");
				for(int i=n;i>m;i--)printf("%lld ",ans[i]);puts("");
			}
			else puts("No");
			continue;
		}
		if(m==2){
			for(int i=1;i<=n;i++)a[i]^=a[i-1];
			st[1][0]=st[0][1]=1;
			for(int i=0;i<=n;i++)
				for(int j=0;j<=n;j++)if(st[i][j]){
					if(i)st[i-1][j+2]=2;
					if(j)st[i+2][j-1]=1;
				}
			stt[1]=1;
			for(int j=2;j<=n;j++){
				int x=0,y=j;
				while(x+y>1){
					if(x==1&&y==1)break;
					if(y>1){
						int t=y/2;
						x+=t,y-=t*2;
					}
					if(x>1){
						int t=x/2;
						y+=t,x-=t*2;
					}
					if(!x)stt[j]=1;
					else stt[j]=2;
				}
			}
			int flg=0;
			for(int i=0;i<n;i++){
				for(int j=i+1;j<=n+1;j++)if(st[i][n-j+1]&&stt[j-i-1]&&(a[j]^a[i-1])==b[1]){
					int x=i,y=n-j+1;
					puts("Yes");
					while(x+y>1){
						if(st[x][y]==1)printf("1 "),x-=2,y++;
						else printf("2 "),y-=2,x++;
					}
					if(x)y=j-i-1,x=0;
					else x=j-i-1,y=0;
					while(x+y>1){
						if(y>1){
							int t=y/2;
							x+=t,y-=t*2;
							while(t--)printf("2 ");
						}
						if(x>1){
							int t=x/2;
							y+=t,x-=t*2;
							while(t--)printf("1 ");
						}
					}
					flg=1;
					puts("");
					break;
				}
				if(flg)break;
			}
			if(!flg)puts("No");
		}
	}
}
