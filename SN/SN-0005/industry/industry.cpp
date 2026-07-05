#include<bits/stdc++.h>
//#define int long long
#define vi vector<int>
#define pr pair<int,int>
#define fi first
#define se second
#define pb push_back
#define ptn putchar('\n')
#define For(i,l,r) for(int i=l;i<=r;i++)
#define Rof(i,r,l) for(int i=r;i>=l;i--)
using namespace std;
const int N=1e5+10,inf=1e9;int TT=1,TID,tcase;
int n,m,dep[N],f[N][20];
vi g[N];
void dfs(int x,int fa){
	f[x][0]=fa;
	For(i,1,19)f[x][i]=f[f[x][i-1]][i-1];
	dep[x]=dep[fa]+1;
	for(int y:g[x]){
		if(y==fa)continue;
		dfs(y,x);
	}
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	Rof(i,19,0)if(dep[f[x][i]]>=dep[y])x=f[x][i];
	if(x==y)return x;
	Rof(i,19,0)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
	return f[x][0];
}
long long d[20];
int pp[20],ans[20][20];
const int B=11;
bool cmp(int x,int y){
	return d[x]>d[y];
}
void work(int x,int fa){
	d[x]=1;
	for(int y:g[x]){
		if(y==fa)continue;
		work(y,x);
		d[x]+=d[y]*B;
	}
}
void Solve(){
	cin>>n;
//	return;
	For(i,1,n-1){
		int x,y;
		scanf("%d%d",&x,&y);
		g[x].pb(y);
		g[y].pb(x);
	}
	if(TID==5||TID==6){
		For(i,1,n){
			memset(d,0,sizeof(d));
			work(i,0);
			For(j,1,n)pp[j]=j;
			sort(pp+1,pp+n+1,cmp);
			For(j,1,n)if(d[pp[j]]==d[pp[j-1]])ans[i][pp[j]]=ans[i][pp[j-1]];else ans[i][pp[j]]=j;
//			For(j,1,n)cout<<ans[i][j]<<" ";ptn;
		}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ans[s][t]<=r)printf("1\n");else printf("0\n");
		}
		return;
	}
	dfs(1,0);
	int rr=0;
	For(i,1,n)if(g[i].size()==n-1)rr=i;
	cin>>m;
//	cout<<'*';
	For(i,1,m){
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
//		cout<<i<<" ";
		if(r==1){
			if(s==t){
				printf("1\n");
				continue;
			}
			int res=0;
				int cc=lca(s,t),dis=dep[s]+dep[t]-dep[cc]*2+1;
			if(ox){
				if(oy){
					res=dis;
				}
				else {
					res=1;
				}
			}
			else {
				if(oy){
					res++;
				}
			}
			printf("%d\n",res);
			continue;
		}
		if(rr){
			if(s==t){
				printf("1\n");
				continue;
			}
			if(n==2){
				if(ox&&oy)printf("4\n");
				else if(ox||oy)printf("2\n");
				else printf("1\n");
				continue;
			}
			if(r==2){
				if(ox){
					if(oy){
						if(g[s].size()==1&&g[t].size()==1)printf("7\n");
						else printf("4\n");
					}
					else {
						printf("2\n");
					}
				}
				else {
					if(oy){
						printf("2\n");
					}
					else {
						if(g[s].size()>1||g[t].size()>1)printf("1\n");
						else printf("0\n");
					}
				}
			}
			else {
				if(ox){
					if(oy){
						if(g[s].size()==1&&g[t].size()==1)printf("9\n");
						else printf("4\n");
					}
					else {
						if(g[s].size()==1&&g[t].size()==1)printf("3\n");
						else printf("2\n");
					}
				}
				else {
					if(oy){
						if(g[s].size()==1&&g[t].size()==1)printf("3\n");
						else printf("2\n");
					}
					else {
						printf("1\n");
					}
				}
			}
		}
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>TID;
	for(tcase=1;tcase<=TT;tcase++)Solve();
	return 0;
}

