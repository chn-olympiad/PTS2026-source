#include<cstdio>
#include<algorithm>
#include<vector>
using namespace std;
int c,n,m,f[100005][20],d[100005];
vector<int>e[100005];
struct Zip{
	vector<Zip>p;
	bool operator !=(const Zip x)const{
		if((int)p.size()!=(int)x.p.size())return true;
		if((int)p.size()==0)return false;
		for(int i=0;i<(int)p.size();i++)if(p[i]!=x.p[i])return true;
		return false;
	}
	bool operator <(const Zip x)const{
		for(int i=0;i<min((int)p.size(),(int)x.p.size());i++)
			if(p[i]!=x.p[i])return p[i]<x.p[i];
		return (int)p.size()<(int)x.p.size();
	}
};
struct P{
	int rk,k;
	Zip zip;
}xp[100005];
bool cmp1(P a,P b){
	return a.zip<b.zip;
}
bool cmp2(P a,P b){
	return a.k<b.k;
}
void dfs1(int p,int fa){
	f[p][0]=fa;
	d[p]=d[fa]+1;
	for(int i=0;i<(int)e[p].size();i++)if(e[p][i]!=fa)dfs1(e[p][i],p);
	return;
}
void dfs2(int p,int fa){
	xp[p].k=p;
	xp[p].zip.p.clear();
	xp[p].zip.p.push_back((Zip){vector<Zip>(0)});
	for(int i=0;i<(int)e[p].size();i++)if(e[p][i]!=fa){
		dfs2(e[p][i],p);
		xp[p].zip.p.push_back(xp[e[p][i]].zip);
	}
	return;
}
int get_lca(int u,int v){
	if(d[u]<d[v])swap(u,v);
	for(int i=17;i>=0;i--)while(d[f[u][i]]>=d[v] && d[u]>d[v])u=f[u][i];
	for(int i=17;i>=0;i--)while(f[u][i]!=f[v][i])u=f[u][i],v=f[v][i];
	while(u!=v)u=f[u][0],v=f[v][0];
	return u;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	scanf("%d",&n);
	for(int i=1,u,v;i<n;i++){
		scanf("%d %d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	scanf("%d",&m);
	if(c==1){
		int rt=0;
		for(int i=1;i<=n;i++)if((int)e[i].size()==n-1)rt=i;
		for(int i=1,s,t,o1,o2,r;i<=m;i++){
			scanf("%d %d %d %d %d",&s,&t,&o1,&o2,&r);
			if(o1==0 && o2==0){
				if(s==rt){
					if(t==s)printf("1\n");
					else if(r>=2)printf("1\n");
					else printf("0\n");
				}
				else{
					if(t==s)printf("1\n");
					else if(t==rt && r>=2)printf("1\n");
					else if(r>=3)printf("1\n");
					else printf("0\n");
				}
			}
			else if(o1==0 && o2==1){
				if(t==s)printf("1\n");
				else if(s==rt || t==rt){
					if(r==1)printf("1\n");
					else printf("2\n");
				}
				else{
					if(r==1)printf("1\n");
					else if(r==2)printf("2\n");
					else printf("3\n");
				}
			}
			else if(o1==1 && o2==0){
				if(s==t)printf("1\n");
				else if(s==rt || t==rt){
					if(r==1)printf("1\n");
					else printf("2\n");
				}
				else {
					if(r==1)printf("1\n");
					else if(r==2)printf("2\n");
					else printf("3\n");
				}
			}
			else if(o1==1 && o2==1){
				if(s==t)printf("1\n");
				else if(s==rt || t==rt){
					if(r==1)printf("2\n");
					else printf("4\n");
				}
				else{
					if(r==1)printf("3\n");
					else if(r==2)printf("7\n");
					else printf("9\n");
				}
			}
		}
	}
	if(c==2){
		dfs1(1,1);
		for(int j=1;j<=17;j++)for(int i=1;i<=n;i++)
		    f[i][j]=f[f[i][j-1]][j-1];
		for(int i=1,s,t,o1,o2,r,lca;i<=m;i++){
			// printf("%d\n",i);
			scanf("%d %d %d %d %d",&s,&t,&o1,&o2,&r);
			if(o1==0 && o2==0 && s!=t)printf("0\n");
			else if(o1==1 && o2==1){
				lca=get_lca(s,t);
				printf("%d\n",d[s]+d[t]-2*d[lca]+1);
			}
			else printf("1\n");
		}
	}
	if(3<=c && c<=11){
		for(int i=1,s,t,o1,o2,r;i<=m;i++){
			scanf("%d %d %d %d %d",&s,&t,&o1,&o2,&r);
			dfs2(s,s);
		    sort(xp+1,xp+n+1,cmp1);
		    xp[n].rk=1;
		    for(int i=n-1;i>=1;i--){
		    	if(xp[i].zip!=xp[i+1].zip)xp[i].rk=n-i+1;
		    	else xp[i].rk=xp[i+1].rk;
			}
		    sort(xp+1,xp+n+1,cmp2);
		    if(xp[t].rk<=r)printf("1\n");
		    else printf("0\n");
		}
	}
	return 0;
}
