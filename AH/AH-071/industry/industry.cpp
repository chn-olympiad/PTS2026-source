#include<bits/stdc++.h>
using namespace std;
struct o{
	int a,b;
}a[100005];
queue<o>q;
int vis[100005];
vector<int>e[100005];
int ans[2005][2005];
void f(int x,int fa){
	int v;
	a[x].a++;
	for(int i=0;e[x][i]!='\0';i++){
		v=e[x][i];
		if(v==fa)continue;
		f(v,x);
		a[x].a+=a[v].a;
	}
	return;
}
int jlzd;
int jl(int x,int fa){
	if(x==jlzd){
		return 1;
	}
	int v,g;
	for(int i=0;e[x][i]!='\0';i++){
		v=e[x][i];
		if(v==fa)continue;
		g=jl(v,x);
		if(g){
			return g+1;
		}
	}
	return 0;
}
bool cmp(o x,o y){
	return x.a>y.a;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int csbh,n,u,v,m;
	int s,t,sf1,sf2,r;
	scanf("%d%d",&csbh,&n);
	if(5<=csbh&&csbh<=11){
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		for(int i=1;i<=n;i++){
			f(i,-1);
			for(int j=1;j<=n;j++){
				a[j].b=j;
			}
			sort(a+1,a+n+1,cmp);
			ans[i][a[1].b]=1;
			for(int j=2;j<=n;j++){
				if(a[j].a==a[j-1].a)ans[i][a[j].b]=ans[i][a[j-1].b];
				else ans[i][a[j].b]=j;
			}
		}
		scanf("%d",&m);
		while(m--){
			scanf("%d%d%d%d%d",&s,&t,&sf1,&sf2,&r);
			if(ans[s][t]<=r)printf("1\n");
			else printf("0\n");
		}
		return 0;
	}
	if(3<=csbh&&csbh<=4){
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		vector<int>gg[100005];
		for(int i=1;i<=n;i++){
			f(i,-1);
			for(int j=1;j<=n;j++){
				a[j].b=j;
			}
			sort(a+1,a+n+1,cmp);
			gg[i].push_back(a[1].b);
			gg[i].push_back(a[2].b);
			for(int j=3;j<=n;j++){
				if(a[j].a==a[j-1].a)gg[i].push_back(a[j].b);
				else{
					break;
				}
			}
		}
		scanf("%d",&m);
		while(m--){
			scanf("%d%d%d%d%d",&s,&t,&sf1,&sf2,&r);
			int uu=0;
			for(int i=0;gg[s][i]!='\0';i++){
				if(gg[s][i]==t){
					uu=1;
					break;
				}
			}
			if(uu)printf("1\n");
			else printf("0\n");
		}
		return 0;
	}
	//if(csbh==2){
		for(int i=1;i<n;i++){
			scanf("%d%d",&u,&v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		scanf("%d",&m);
		while(m--){
			scanf("%d%d%d%d%d",&s,&t,&sf1,&sf2,&r);
			if(sf1==0&&sf2==0){
				if(s==t)printf("1\n");
				else printf("0\n");
			}
			if( (sf1==0&&sf2==1)|| (sf1==1&&sf2==0) ){
				printf("1\n");
			}
			if(sf1==1&&sf2==1){
				jlzd=t;
				printf("%d\n",jl(s,-1));
			}
		}
		return 0;
	//}
	return 0;
}
