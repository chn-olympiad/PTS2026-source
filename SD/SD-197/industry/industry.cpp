#include<bits/stdc++.h>
using namespace std;
const int N=2010,M=2*N,inf=0x3ff3f3f;
int c,n,m;
int e[M],ne[M],h[N],idx;
int S,T,ox,oy,r;
int cnt,p[N];

struct node{
	vector<int> re;
	int id;
}a[N];

void add(int a,int b){
	e[idx]=b,ne[idx]=h[a],h[a]=idx++;
}

void ad(int x,int y){
	for(auto t:a[y].re){
		a[x].re.push_back(t);
	}
}

bool cmp(node a,node b){
	int l1=a.re.size(),l2=b.re.size();
	for(int i=0;i<min(l1,l2);i++){
		if(a.re[i]!=b.re[i]){
			if(a.re[i]>b.re[i]) return true;
			else return false;
		}
	}
	if(l1>l2) return true;
	else return false;
}

void dfs(int u,int f){
	p[u]=f;
	bool leaf=1;
	for(int i=h[u];i!=-1;i=ne[i]){
		int j=e[i];
		if(j==f) continue;
		dfs(j,u);
		leaf=0;
	}
	if(leaf) a[u].re.push_back(-inf);
	int x=p[u];
	while(x){
		ad(x,u);
		x=p[x];
	}
	if(leaf) a[u].re.pop_back();
}

void solve1(){
	for(int i=1;i<=n;i++) a[i].re.clear();
	dfs(S,0);
	cnt=1;
	for(int i=1;i<=n;i++){
		if(a[i].id==T) continue;
		if(cmp(a[i],a[T])) cnt++;
	}
	if(cnt<=r) puts("1");
	else puts("0");
}

int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	memset(h,-1,sizeof(h));
	scanf("%d%d",&c,&n);
	for(int i=1;i<n;i++){
		int a,b;
		scanf("%d%d",&a,&b);
		add(a,b);
		add(b,a);
	}
	scanf("%d",&m);
	while(m--){
		scanf("%d%d%d%d%d",&S,&T,&ox,&oy,&r);
		solve1();
	}
	return 0;
}
