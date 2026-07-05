#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10,M=2010;
int C,n,x,y,m,ox,oy,r;
vector<int>v[N];
string tmp[M];
struct node{int id;string t;}a[N];
int dfu,dfn[N],dy[N],rk[M][M];
bool cmp(string x,string y){return x>y;}
void dfs(int u,int fa){
	dy[++dfu]=u,dfn[u]=dfu,a[u].t="";
	if(fa&&v[u].size()==1){a[u].t="0";return ;}
	for(int to:v[u]) if(to!=fa) dfs(to,u);
	int tot=0;
	for(int i=dfn[u]+1;i<=dfu;i++) tmp[++tot]=a[dy[i]].t;
	sort(tmp+1,tmp+1+tot,cmp);
	a[u].t+="1";
	for(int i=1;i<=tot;i++) a[u].t+=tmp[i];
	a[u].t+="1";
}
bool cmp2(node x,node y){return x.t>y.t;}
void subtask1(){
	for(int i=1;i<=n;i++){
		dfu=0,dfs(i,0);
		for(int j=1;j<=n;j++) a[j].id=j;
		sort(a+1,a+1+n,cmp2);
		for(int j=1,s=0;j<=n;j++) s+=(a[j].t!=a[j-1].t),rk[i][a[j].id]=s;
	}
	cin>>m;
	while(m--){
		scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
		if(rk[x][y]<=r) printf("1\n");
		else printf("0\n");
	}
}
int gettask2(int rt,int id,int x){//根为rt,菊花中心id,x的rank
	if(rt==id) return (x==rt?1:2);
	if(x==rt) return 1;
	return (x==id?2:3); 
}
vector<int>getch(int id,int x,int y,int op,int k){
	vector<int>v;v.clear();
	if(op==0){v.push_back((k==1)?x:y);return v;}
	v.push_back(x);
	if(x!=y) v.push_back(y);
	if(x!=id&&y!=id) v.push_back(id);
	return v;
}
void subtask2(){//菊花图 
	int id=0;
	for(int i=1;i<=n;i++)
	  if(v[i].size()>v[id].size()) id=i;
	cin>>m;
	vector<int>vX,vY;
	int Line=0;
	while(m--){
		Line++;
		scanf("%d%d%d%d%d",&x,&y,&ox,&oy,&r);
		vX=getch(id,x,y,ox,1),vY=getch(id,x,y,oy,2);
		int gs=0;
		for(int tx:vX)
		  for(int ty:vY)
		    if(gettask2(tx,id,ty)<=r) gs++;
		printf("%d\n",gs);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>C>>n;
	for(int i=1;i<n;i++){
		scanf("%d%d",&x,&y);
		v[x].push_back(y);
		v[y].push_back(x);
	}
	if(C==1) subtask2();
	else if(n<=100&&m<=100) subtask1();
	return 0;
}
/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
