#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,c,h[N],cnt=1,m,deg[N],rt,ans;
struct Edge{
	int x,r;
}a[N<<1];
int f(int x,int y){
	if(x==rt&&y==rt)return 1;
	if(x==rt)return 2;
	if(y==rt)return 2;
	if(y==x)return 1;
	return 3;
}
int main(){
	freopen("industry.in","r",stdin),freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v),deg[u]++,deg[v]++;
		a[cnt].x=v,a[cnt].r=h[u],h[u]=cnt++,a[cnt].x=u,a[cnt].r=h[v],h[v]=cnt++;
	}
	scanf("%d",&m);
	if(c==1){
		for(int i=1;i<=n;i++){
			if(deg[i]==n-1)rt=i;
		}
		while(m--){
			int s,t,ox,oy,r,x[3],y[3],lx,ly;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r),ans=0;
			if(ox){
				if(s==t)x[0]=s,lx=1;
				else if(s==rt||t==rt)x[0]=s,x[1]=t,lx=2;
				else x[0]=s,x[1]=t,x[2]=rt,lx=3;
			}
			else x[0]=s,lx=1;
			if(oy){
				if(s==t)y[0]=t,ly=1;
				else if(s==rt||t==rt)y[0]=s,y[1]=t,ly=2;
				else y[0]=s,y[1]=t,y[2]=rt,ly=3;
			}
			else y[0]=t,ly=1;
			for(int i=0;i<lx;i++){
				for(int j=0;j<ly;j++){
//					printf("f(%d,%d)=%d\n",x[i],y[j],f(x[i],y[j]));
					ans+=(f(x[i],y[j])<=r);
				}
			}
			printf("%d\n",ans);
		}
	}
}