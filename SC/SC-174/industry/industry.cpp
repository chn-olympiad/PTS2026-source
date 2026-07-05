#include<bits/stdc++.h>
using namespace std;
const int maxn=100000+10;
const int maxm=100+10;
int tid,n,q,top[maxm],root=0,f[30][maxn],h[maxn];
string s[maxm],t[maxm][maxm];
vector<int> e[maxn],son[maxm];
bool cmp(string u1,string u2){
	return u1>u2;
}
void dfs1(int u,int fa){
	h[u]=h[fa]+1;
	for(int i=0;i<(int)e[u].size();i++){
		int v=e[u][i];
		if(v==fa) continue;
		f[0][v]=u; dfs1(v,u);
	}
	return ;
}
void dfs2(int u,int fa){
	int ok=0;
	top[u]=0;
	for(int i=0;i<(int)e[u].size();i++){
		int v=e[u][i];
		if(v==fa) continue;
		ok=1; dfs2(v,u);
		for(int j=0;j<(int)son[v].size();j++){
			int pv=son[v][j];
			son[u].push_back(pv);
			t[u][++top[u]]='1'+s[pv]+'1';
		}
		son[u].push_back(v);
		t[u][++top[u]]=s[v];
	}
	if(!ok) s[u]='0';
	else {
		sort(t[u]+1,t[u]+top[u]+1,cmp);
		for(int i=1;i<=top[u];i++) s[u]+=t[u][i];
	}
	return ;
}
int lca(int u,int v){
	if(h[u]<h[v]) swap(u,v);
	for(int i=20;i>=0;i--) if((h[u]-h[v])>=(1<<i)) u=f[i][u];
	for(int i=20;i>=0;i--) if(f[i][u]!=f[i][v]) u=f[i][u],v=f[i][v];
	if(u!=v) u=f[0][u],v=f[0][v];
	return u;
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int u,v,ox,oy,rk;
	cin>>tid>>n;
	for(int i=1;i<n;i++){
		scanf("%d%d",&u,&v);
		if(!root && tid==1){
			if((int)e[u].size()) root=u;
			if((int)e[v].size()) root=v;
		}
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(tid==1){
		cin>>q;
		while(q--){
			scanf("%d%d%d%d%d",&u,&v,&ox,&oy,&rk);
			if(ox==0 && oy==0){
				if(u==root){
					if(v==root) printf("1\n");
					else {
						if(rk==1) printf("0\n");
						else printf("1\n");
					}
				} else {
					if(u==v) printf("1\n");
					else if(v==root){
						if(rk==1) printf("0\n");
						else printf("1\n");
					} else {
						if(rk<=2) printf("0\n");
						else printf("1\n");
					}
				}
			} else if(ox==0 && oy==1){
				if(u==root){
					if(v==root) printf("1\n");
					else {
						if(rk==1) printf("1\n");
						else printf("2\n");
					}
				} else {
					if(u==v) printf("1\n");
					else if(v==root){
						if(rk==1) printf("1\n");
						else printf("2\n");
					} else {
						if(rk==1) printf("1\n");
						else if(rk==2) printf("2\n");
						else printf("3\n");
					}
				}
			} else if(ox==1 && oy==0){
				if(u==root){
					if(v==root) printf("1\n");
					else {
						if(rk==1) printf("1\n");
						else printf("2\n");
					}
				} else {
					if(u==v) printf("1\n");
					else if(v==root){
						if(rk==1) printf("1\n");
						else printf("2\n");
					} else {
						if(rk==1) printf("1\n");
						else if(rk==2) printf("2\n");
						else printf("3\n");
					}
				}
			} else {
				if(u==root){
					if(v==root) printf("1\n");
					else {
						if(rk==1) printf("2\n");
						else printf("4\n");
					}
				} else {
					if(u==v) printf("1\n");
					else if(v==root){
						if(rk==1) printf("2\n");
						else printf("4\n");
					} else {
						if(rk==1) printf("3\n");
						else if(rk==2) printf("7\n");
						else printf("9\n");
					}
				}
			}
		}
	} else if(tid==2){
		dfs1(1,0);
		for(int i=1;i<=20;i++) for(int j=1;j<=n;j++) f[i][j]=f[i-1][f[i-1][j]];
		cin>>q;
		while(q--){
			scanf("%d%d%d%d%d",&u,&v,&ox,&oy,&rk);
			if(ox==0 && oy==0){
				if(u==v) printf("1\n");
				else printf("0\n");
			} else if(ox==0 && oy==1) printf("1\n");
			else if(ox==1 && oy==0) printf("1\n");
			else printf("%d\n",h[u]+h[v]-2*h[lca(u,v)]+1);
		}
	} else {
		cin>>q;
		while(q--){
			scanf("%d%d%d%d%d",&u,&v,&ox,&oy,&rk);
			int pcnt=1; dfs2(u,0);
			for(int i=1;i<=n;i++) if(s[i]>s[v]) pcnt++;
			if(pcnt<=rk) printf("1\n");
			else printf("0\n");
			for(int i=1;i<=n;i++) s[i]="",son[i].clear();
		}
	}
	return 0;
}