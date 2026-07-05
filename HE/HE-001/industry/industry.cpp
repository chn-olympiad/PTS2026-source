#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
vector<int>e[N];
int n,m;
void slove1(){
	int rt=0;
	for(int i=1;i<=n;i++){
		if(e[i].size()==n-1)rt=i;
	}
	for(int i=1;i<=m;i++){
		int a,b,op1,op2,r;
		cin>>a>>b>>op1>>op2>>r;
		vector<int>s1,s2;
		if(op1==0)s1.push_back(a);
		else {
			s1.push_back(a);
			if(a!=b){
				s1.push_back(b);
				if(a!=rt&&b!=rt)s1.push_back(rt);
			}
		}
		if(op2==0)s2.push_back(b);
		else{
			s2.push_back(a);
			if(a!=b){
				s2.push_back(b);
				if(a!=rt&&b!=rt)s2.push_back(rt);
			}
		}
		int ans=0;
		for(int x:s1)for(int y:s2){
			if(x==rt){
				if(y==rt)ans+=(r>=1);
				else ans+=(r>=2);
			}
			else{
				if(y==x)ans+=(r>=1);
				else if(y==rt)ans+=(r>=2);
				else ans+=(r>=3);
			}
		}
		cout<<ans<<"\n";
	}
}
int dep[N],f[N][22],logg[N];
void dfs1(int a,int fa){
	dep[a]=dep[fa]+1;f[a][0]=fa;
	for(int i=1;i<=20;i++)f[a][i]=f[f[a][i-1]][i-1];
	for(int to:e[a]){
		if(to==fa)continue;
		dfs1(to,a);
	}
}
int LCA(int a,int b){
	if(dep[a]>dep[b])swap(a,b);
	while(dep[a]!=dep[b])b=f[b][logg[dep[b]-dep[a]]];
	if(a==b)return a;
	for(int i=20;i>=0;i--){
		if(f[a][i]!=f[b][i]){
			a=f[a][i];b=f[b][i];
		}
	}
	return f[a][0];
}
void slove2(){
	dfs1(1,0);
	for(int i=2;i<=n;i++)logg[i]=logg[i/2]+1;
	for(int i=1;i<=m;i++){
		int a,b,op1,op2,r;
		cin>>a>>b>>op1>>op2>>r;
		if((op1^op2)==1)cout<<"1\n";
		if(op1==0&&op2==0){
			if(a==b)cout<<"1\n";
			else cout<<"0\n";
		}
		if(op1==1&&op2==1){
			cout<<dep[a]+dep[b]-2*dep[LCA(a,b)]+1<<"\n";
		}
	}
}
string s[N];
struct nod{string s;int i;};
vector<nod>son[N];
bool cmp(nod x,nod y){return x.s>y.s;}
void dfs2(int a,int fa){
	son[a].clear();
	for(int to:e[a]){
		if(to==fa)continue;
		dfs2(to,a);
		for(auto x:son[to])son[a].push_back(x);
	}
	sort(son[a].begin(),son[a].end(),cmp);
	s[a]="1";for(auto x:son[a])s[a]+=x.s;s[a]+="0";
	son[a].push_back({s[a],a}); 
}
int val[2100][2100];
void slove3(){
	for(int i=1;i<=n;i++){
		dfs2(i,0);
		sort(son[i].begin(),son[i].end(),cmp);
		int rk=0;
		for(int l=0,r;l<son[i].size();l=r+1){
			r=l;while(r+1<son[i].size()&&son[i][r+1].s==son[i][r].s)r++;
			for(int j=l;j<=r;j++)val[i][son[i][j].i]=rk+1;
			rk+=(r-l+1);
		}
	}
	for(int i=1;i<=m;i++){
		int a,b,op1,op2,r;
		cin>>a>>b>>op1>>op2>>r;
		cout<<(val[a][b]<=r)<<"\n";
	}
}
vector<int>c[N],bel[N];
int fi[N],F[N],id[N];
void dfs3(int a,int fa){
	F[a]=fa;fi[a]=1;
	for(int to:e[a]){
		if(to==fa)continue;
		dfs3(to,a);
		fi[a]=max(fi[a],fi[to]+1);
	}
}
bool cmp2(int a,int b){
	int len=min(c[a].size(),c[b].size());
	for(int i=0;i<len;i++){
		if(c[a][i]<c[b][i])return 1;
		if(c[a][i]>c[b][i])return 0;
	}
	return c[a].size()<c[b].size();
}
int check(int a,int b){
	if(c[a].size()!=c[b].size())return 0;
	for(int i=0;i<c[a].size();i++){
		if(c[a][i]!=c[b][i])return 0;
	}
	return 1;
}
void slove4(){
	for(int x=1;x<=n;x++){
		dfs3(x,0);
		int tot=n;
		for(int i=1;i<=n;i++)bel[i].clear(),c[i].clear();
		for(int i=1;i<=n;i++)bel[fi[i]].push_back(i);
		for(int i=1;i<=n;i++){
			for(auto a:bel[i]){
				for(int to:e[a])if(to!=F[a])c[a].push_back(val[x][to]);
				sort(c[a].begin(),c[a].end());
				reverse(c[a].begin(),c[a].end());
			}
			sort(bel[i].begin(),bel[i].end(),cmp2);
			for(int l=0,r;l<bel[i].size();l=r+1){
				r=l;while(r+1<bel[i].size()&&check(bel[i][l],bel[i][r+1]))r++;
				tot-=(r-l+1);
				for(int j=l;j<=r;j++)val[x][bel[i][j]]=tot+1;
			}
		}
	}
	for(int i=1;i<=m;i++){
		int a,b,op1,op2,r;
		cin>>a>>b>>op1>>op2>>r;
		cout<<(val[a][b]<=r)<<"\n";
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	int ID;cin>>ID;
	cin>>n;
	for(int i=1;i<n;i++){
		int a,b;cin>>a>>b;
		e[a].push_back(b);
		e[b].push_back(a);
	}
	cin>>m;
	if(ID==1)slove1();
	else if(ID==2)slove2();
	else if(ID==5||ID==6)slove3();
	else slove4();
	return 0;
}
