#include<bits/stdc++.h>
#define FL(i,a,b) for(int i=(a);i<=(b);i++)
#define FR(i,a,b) for(int i=(a);i>=(b);i--)
#define ll long long
#define ld long double
#define PII pair<int,int>
using namespace std;
const int MAXN = 1e5 + 10;

int ID,n,q,tot=0;
vector<int>G[MAXN];
string val[MAXN],b[MAXN],a[MAXN];
map<string,int>cnt;

void dfs(int u,int fth){
	val[u]="1";
	for(int v:G[u]){
		if(v==fth) continue;
		dfs(v,u);
	}
	tot=0;
	for(int v:G[u]){
		if(v==fth) continue;
		a[++tot]=val[u];
	}
	sort(a+1,a+tot+1,greater<string>());
	FL(i,1,tot) val[u]+=a[i];
	val[u]+="1";
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&ID,&n);
	FL(i,1,n-1){
		int u,v;
		scanf("%d%d",&u,&v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	scanf("%d",&q); 
	while(q--){
		int s,t,op1,op2,d;
		scanf("%d%d%d%d%d",&s,&t,&op1,&op2,&d);
		dfs(s,0);
		cnt.clear();
		FL(i,1,n) b[i]=val[i],cnt[val[i]]++;
		sort(b+1,b+n+1,greater<string>());
		int bcnt=unique(b+1,b+n+1)-val-1;
		int ps=lower_bound(b+1,b+bcnt+1,val[t],greater<string>())-b,nw=0;
		FL(i,1,ps-1) nw+=cnt[b[i]];
		if(nw+1<=d) puts("1");
		else puts("0"); 
	}
}
