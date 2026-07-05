#include<bits/stdc++.h>
using namespace std;
int c;
int sum[100005];
int n,m;
vector<int>ve[100005];
int u,v;
int s[100005],t[100005],ox[100005],oy[100005],r[100005];
int deep[100005],dep[100005][25];
struct node{
	int y;
	int deep;
	int rk;
	string s[15];
	string alls;
}a[15][15];
struct node1{
	int y;
	int deep;
	int rk;
}b[2005][2005];
bool cmp(node a,node b){
	return a.alls>b.alls;
}
bool cmp1(node a,node b){
	return a.y<b.y;
}
bool cmp2(string a,string b){
	return a>b;
}
bool cmp3(node1 a,node1 b){
	return a.deep>b.deep;
}
bool cmp4(node1 a,node1 b){
	return a.y<b.y;
}
bool check_specialA(){
	for(int i=1;i<=n;i++){
		if(sum[i]==n-1)return 1;
	}
	return 0;
}
int getroot_specialA(){
	for(int i=1;i<=n;i++){
		if(sum[i]==n-1)return i;
	}
	return 0;
}
void do_specialA(){//4 points
	int root=getroot_specialA();
	for(int i=1;i<=m;i++){
		if(s[i]==t[i]){
			printf("1\n");
			continue;
		}
		if(ox[i]==1){
			if(s[i]==root){
				if(t[i]==root)printf("1\n");
				else{
					if(oy[i]==1)printf("%d\n",2+2*(r[i]>=2));
					else printf("%d\n",1+(r[i]>=2));
				}
			}
			else{
				if(t[i]==root){
					if(oy[i]==1)printf("%d\n",2+2*(r[i]>=2));
					else printf("%d\n",1+(r[i]>=2));
				}
				else{
					if(oy[i]==1)printf("%d\n",3+4*(r[i]>=2)+2*(r[i]>=3));
					else printf("%d\n",1+(r[i]>=2)+(r[i]>=3));
				}
			}
		}
		else{
			if(s[i]==root){
				if(t[i]==root)printf("1\n");
				else{
					if(oy[i]==1)printf("%d\n",1+(r[i]>=2));
					else printf("%d\n",(r[i]>=2));
				}
			}
			else{
				if(t[i]==root){
					if(oy[i]==1)printf("%d\n",1+(r[i]>=2));
					else printf("%d\n",(r[i]>=2));
				}
				else{
					if(oy[i])printf("%d\n",1+(r[i]>=2)+(r[i]>=3));
					else printf("%d\n",r[i]>=3);
				}
			}
		}
	}
}
void getdeep(int root,int xx,int fa){
	a[root][xx].y=xx;
	if(ve[xx].size()==1&&xx!=root){
		a[root][xx].s[1]="Z";
		a[root][xx].alls="Z";
		return;
	}
	int len=0;
	for(int i=0;i<(int)ve[xx].size();i++){
		if(ve[xx][i]!=fa){
			getdeep(root,ve[xx][i],xx);
			a[root][xx].s[++len]=a[root][ve[xx][i]].alls;
		}
	}
	a[root][xx].alls="{";
	sort(a[root][xx].s+1,a[root][xx].s+len+1,cmp2);
	for(int i=1;i<=len;i++){
		a[root][xx].alls+=a[root][xx].s[i];
	}
	a[root][xx].alls+="}";
}
void getdeep2(int root,int xx,int fa){
	b[root][xx].y=xx,b[root][xx].deep=1;
	for(int i=0;i<(int)ve[xx].size();i++){
		if(ve[xx][i]!=fa){
			getdeep2(root,ve[xx][i],xx);
			b[root][xx].deep+=b[root][ve[xx][i]].deep;
		}
	}
}
void do_specialB(){//8 points
	for(int i=1;i<=n;i++){
		getdeep(i,i,0);
		sort(a[i]+1,a[i]+n+1,cmp);
		a[i][1].rk=1;
		for(int j=2;j<=n;j++){
			a[i][j].rk=(a[i][j].alls==a[i][j-1].alls?a[i][j-1].rk:j);
		}
		sort(a[i]+1,a[i]+n+1,cmp1);
	}
	for(int i=1;i<=m;i++){
		printf("%d\n",(a[s[i]][t[i]].rk<=r[i]));
	}
}
void do_specialD(){//0~8 points
	for(int i=1;i<=n;i++){
		getdeep2(i,i,0);
		sort(b[i]+1,b[i]+n+1,cmp3);
		b[i][1].rk=1;
		for(int j=2;j<=n;j++){
			b[i][j].rk=(b[i][j].deep==b[i][j-1].deep?b[i][j-1].rk:j);
		}
		sort(b[i]+1,b[i]+n+1,cmp4);
	}
	for(int i=1;i<=m;i++){
		printf("%d\n",(b[s[i]][t[i]].rk<=r[i]));
	}
}
void getdeepC(int x,int fa,int Deep){
	deep[x]=Deep;
	if(fa)dep[x][0]=fa;
	else dep[x][0]=1;
	for(int i=0;i<(int)ve[x].size();i++){
		if(ve[x][i]!=fa){
			getdeepC(ve[x][i],x,Deep+1);
		}
	}
}
void init(){
	for(int i=1;i<=22;i++){
		for(int j=1;j<=n;j++){
			dep[j][i]=dep[dep[j][i-1]][i-1];
		}
	}
}
int lca(int x,int y){
	int u=x,v=y;
	if(deep[u]<deep[v])swap(u,v);
	for(int i=22;i>=0;i--){
		if(deep[u]-(1<<i)>=deep[v])u=dep[u][i];
	}
	for(int i=22;i>=0;i--){
		if(dep[u][i]!=dep[v][i]){
			u=dep[u][i],v=dep[v][i];
		}
	}
	return dep[u][0];
}
void do_specialC(){//4 points
	getdeepC(1,0,1);
	init();
	for(int i=1;i<=m;i++){
		if(ox[i]&&oy[i]){
			printf("%d\n",deep[s[i]]+deep[t[i]]-deep[lca(s[i],t[i])]*2+1);
		}
		else{
			printf("1\n");
		}
	}
}
bool check_specialC(){
	for(int i=1;i<=m;i++){
		if(r[i]!=1)return 0;
	}
	return 1;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	cin>>n;
	for(int i=1;i<n;i++){
		cin>>u>>v;
		sum[u]++;
		sum[v]++;
		ve[u].push_back(v);
		ve[v].push_back(u);
	}
	cin>>m;
	for(int i=1;i<=m;i++){
		cin>>s[i]>>t[i]>>ox[i]>>oy[i]>>r[i];
	}
	if(check_specialA()){
		do_specialA();
	}
	else if(check_specialC())do_specialC();
	else if(n<=300)do_specialB();
	else{
		do_specialD();
	}
	return 0;
}
//16~24 points
