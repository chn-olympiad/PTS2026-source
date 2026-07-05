#include<bits/stdc++.h>
using namespace std;
const int lim=1e6,N=255;
int chk,n,m,cnt,p[N],d[N],a[N],b[N];
void dfs(int k){
	if (k>n-m){
		int h=n,t=2*n-1;
		for (int i=h;i<=t;i++) p[i]=a[i-h+1];
		for (int i=1;i<=n-m;i++)
			if (d[i]==1) p[++t]=p[h]^p[h+1],h+=2;
			else p[--h]=p[t]^p[t-1],t-=2;
		for (int i=h;i<=t;i++) if (p[i]!=b[i-h+1]) return ;
		chk=1;
		printf ("Yes\n");
		for (int i=1;i<=n-m;i++) printf ("%d ",d[i]);
		printf ("\n");
		return ;
	}
	++cnt;
	if (cnt>=lim||chk) return ;
	d[k]=1;
	dfs(k+1);
	if (cnt>=lim||chk) return ;
	d[k]=2;
	dfs(k+1);
	return ;
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int ID,T;scanf ("%d%d",&ID,&T);
	while (T--){
		scanf ("%d%d",&n,&m);
		int k1=0,k2=0;chk=cnt=0;
		for (int i=1;i<=n;i++){
			scanf ("%d",&a[i]);
			k1^=a[i];
		}
		for (int i=1;i<=m;i++){
			scanf ("%d",&b[i]);
			k2^=b[i];
		}
		if (k1!=k2){
			printf ("No\n");
			continue;
		}
		dfs(1);
		if (!chk) printf ("No\n");
	}
	return 0;
}

