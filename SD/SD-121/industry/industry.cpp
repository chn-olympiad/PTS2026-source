#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int dep[N],a[N],p[N][20],maxn[N],cnt[N],maxh,rt,n,m,c;
vector<int> g[N],coc[N],num[N],num1,num2;
void solve1(){
	for(int i=1;i<=n;i++){
		if(g[i].size()==n-1) rt=i; 
	}
	while(m--){
		int s,t,r,ox,oy,sum=0; scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		num1.clear(); num2.clear();
		if(ox==0||s==t) num1.emplace_back(s);
		else if(s==rt||t==rt){
			num1.emplace_back(s);
			num1.emplace_back(t);
		}else{
			num1.emplace_back(s);
			num1.emplace_back(rt);
			num1.emplace_back(t);
		}
		if(oy==0||s==t) num2.emplace_back(t);
		else if(s==rt||t==rt){
			num2.emplace_back(s);
			num2.emplace_back(t);
		}else{
			num2.emplace_back(s);
			num2.emplace_back(rt);
			num2.emplace_back(t);
		}
		for(int x:num1){
			for(int y:num2){
				if(x==y&&r>=1) sum++;
				else if(x==rt&&r>=2) sum++;
				else if(y==rt&&r>=2) sum++;
				else if(r>=3) sum++;
			}
		}
		cout<<sum<<"\n";
	}
}
void dfs(int x,int fa){
	for(int v:g[x]){
		if(v==fa) continue;
		p[v][0]=x; dep[v]=dep[x]+1; dfs(v,x);
	}
}
void init(){
	maxh=__lg(n);
	for(int j=1;j<=maxh;j++){
		for(int i=1;i<=n;i++) p[i][j]=p[p[i][j-1]][j-1];
	}
}
int LCA(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=maxh;i>=0;i--){
		if(dep[p[x][i]]>=dep[y]) x=p[x][i];
	}
	if(x==y) return x;
	for(int i=maxh;i>=0;i--){
		if(p[x][i]!=p[y][i]) x=p[x][i],y=p[y][i];
	}
	return p[x][0];
}
void solve2(){
	dfs(1,0); init();
	while(m--){
		int s,t,r,ox,oy,sum=0; scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(ox==1&&oy==1) cout<<dep[t]+dep[s]-2*dep[LCA(s,t)]+1<<"\n";	
		else if(ox==1||oy==1||s==t) cout<<1<<"\n";
		else cout<<0<<"\n";
	}
}
void dfs1(int x,int fa){
	maxn[x]=dep[x];
	for(int v:g[x]){
		if(v==fa) continue;
		dep[v]=dep[x]+1; dfs1(v,x);
		maxn[x]=max(maxn[v],maxn[x]);
	}
	coc[maxn[x]-dep[x]+1].push_back(x);
}
bool cmp(int x,int y){
	for(int i=0;i<min((int)num[x].size(),(int)num[y].size());i++){
		if(num[x][i]>num[y][i]) return 1;
		else if(num[x][i]<num[y][i]) return 0;
	}
	if((int)num[x].size()>(int)num[y].size()) return 1;
	return 0; 
}
void solve3(){
	while(m--){
		int s,t,r,ox,oy; scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		dep[s]=0; dfs1(s,0);
		for(int i=n;i>=1;i--) cnt[i]=cnt[i+1]+(int)coc[i].size();
		for(int v:coc[1]) a[v]=cnt[2]+1;
		for(int i=2;i<=n;i++){
			if(coc[i].size()==0) continue;
			for(int j:coc[i]){
				num[j].clear();
				for(int v:g[j]){
					if(dep[v]<dep[j]) continue;
					num[j].push_back(a[v]);
				}
				sort(num[j].begin(),num[j].end());
				reverse(num[j].begin(),num[j].end());
			}
			sort(coc[i].begin(),coc[i].end(),cmp);
			int tt=cnt[i+1]+1; a[coc[i][0]]=tt; tt++;
			for(int j=1;j<(int)coc[i].size();j++){
				if(cmp(coc[i][j-1],coc[i][j])==0) a[coc[i][j]]=a[coc[i][j-1]],tt++;
				else a[coc[i][j]]=tt,tt++;
			}
		}
		for(int i=1;i<=n;i++) coc[i].clear();
		if(a[t]<=r) cout<<1<<"\n";
		else cout<<0<<"\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		int u,v; scanf("%d%d",&u,&v);
		g[u].emplace_back(v);
		g[v].emplace_back(u);
	}
	scanf("%d",&m);
	if(c==1) solve1();
	else if(c==2) solve2();
	else solve3();
	return 0;
}
