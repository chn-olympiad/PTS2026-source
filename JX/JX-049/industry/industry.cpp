#include <iostream>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <set>
#include <vector>
#define ll long long
using namespace std;
inline ll read(){
	ll k=0,f=1;
	char c=getchar();
	for(;!isdigit(c);c=getchar())if(c=='-')f=-1;
	for(;isdigit(c);c=getchar())k=(k<<3)+(k<<1)+c-'0';
	return k*f;
}
inline void write(ll x){
	if(!x)return (void)puts("0");
	if(x<0)putchar('-'),x=-x;
	char c[20];int l=0;
	while(x)c[++l]=x%10+'0',x/=10;
	for(int i=l;i;i--)putchar(c[i]);
	puts("");
}
const int N=1e5+3;
int cid,n,T,eid,p[N],dep[N];
vector<string> a[N];
pair<int,string> s[N];
struct edge{
	int u,v,nxt;
}e[N<<1];
void add(int u,int v){
	e[eid].u=u,e[eid].v=v;
	e[eid].nxt=p[u],p[u]=eid++;
}
bool cmp(string s1,string s2){
	int l1=s1.size(),l2=s2.size(),l=min(l1,l2);
	for(int i=0;i<l;i++){
		if(s1[i]=='{'&&s2[i]=='}')return true;
		if(s1[i]=='}'&&s2[i]=='{')return false;
	}
	return l1>=l2;
}
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	for(int i=p[u];~i;i=e[i].nxt){
		int v=e[i].v;
		if(v==fa)continue;
		dfs(v,u);
		string str="{}";
		if(a[v].size()){
			str="{";
			for(int j=0;j<a[v].size();j++){
				str=str+a[v][j]+",";
			}
			str[str.size()-1]='}';
		}
		a[u].push_back(str);
	}
	sort(a[u].begin(),a[u].end(),cmp);
	s[u].first=u,s[u].second="{";
	for(int i=0;i<a[u].size();i++){
		s[u].second=s[u].second+a[u][i]+",";
	}
	s[u].second[s[u].second.size()-1]='}';
}
set<int> load;
int st,ed,o1,o2,r,cnt;
void search(int u){
	if(u==st)return ;
	for(int i=p[u];~i;i=e[i].nxt){
		int v=e[i].v;
		if(dep[v]<dep[u]){
			load.insert(v);
			search(v);
			break;
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cid=read(),n=read();
	memset(p,-1,sizeof p);
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		add(u,v),add(v,u);
	}
	T=read();
	while(T--){
		st=read(),ed=read(),o1=read(),o2=read(),r=read(),cnt=0;
		dfs(st,0);
		sort(s+1,s+1+n);
		if(o2){
			load.clear();
			search(ed);
			load.insert(ed);
			for(int i=1;i<=r;i++){
				if(load.count(s[i].first))cnt++;
			}
		}
		else{
			for(int i=1;i<=r;i++){
				if(s[i].first==ed){
					cnt++;
					break;
				}
			}
		}
		write(cnt);
	}
	return 0;
}
