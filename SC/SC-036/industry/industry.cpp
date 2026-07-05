#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int N=2e5+5;
int sub,n,q;
vector<int>e[N];
int fa[N];
vector<int>to[N],id;
int cnt;
int rk[N];
inline int cmp(vector<int>&A,vector<int>&B){
	int mi=min(A.size(),B.size());
	for(int i=0;i<mi;i++){
		if(rk[A[i]]<rk[B[i]])return 1;
		if(rk[A[i]]>rk[B[i]])return 0;
	}
	if(A.size()<B.size())return 1;
	return 0;
}
inline int gid(vector<int>&tp){
	if(!cnt){
		++cnt;
		to[cnt]=tp;
		id={1};
		rk[1]=0;
		return 1;
	}
	int l=0,r=cnt-1;
	bool fl=0;
	while(l<=r){
		int mid=(l+r)>>1;
		if(cmp(to[id[mid]],tp)){
			l=mid+1;
		}
		else r=mid-1,fl=1;
	}
	if(!fl){
		to[++cnt]=tp;
		id.push_back(cnt);
		rk[cnt]=cnt-1;
		return cnt;
	}
	if(to[id[r+1]]==tp)return id[r+1];
	for(int i=r+1;i<cnt;i++){
		rk[id[i]]++;
	}
	to[++cnt]=tp;
	rk[cnt]=r+1;
	id.insert(id.begin()+r+1,cnt);
	return cnt;
}
int f[N];
int L[N],R[N],dfn;
int st[20][N];
inline int cmpl(int u,int v){
	return L[u]<L[v]?u:v;
}
inline int lca(int u,int v){
	if(u==v)return u;
	u=L[u],v=L[v];
	if(u>v)swap(u,v);
	int s=__lg(v-u++);
	return cmpl(st[s][u],st[s][v-(1<<s)+1]);
}
bool kkf=0;
int dep[N];
void pdfs(int u,int pf){
	st[0][L[u]=++dfn]=pf;
	dep[u]=dep[pf]+1;
	for(auto v:e[u]){
		if(v==pf)continue;
		pdfs(v,u);
	}
}
void dfs(int u,int pf){
	fa[u]=pf;
	vector<int>now;
	for(auto v:e[u]){
		if(v==fa[u])continue;
		dfs(v,u);
		now.push_back(f[v]);
	}
	sort(now.begin(),now.end(),[&](const int A,const int B){
		return cmp(to[A],to[B]);
	});
	reverse(now.begin(),now.end());
	f[u]=gid(now);
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>sub>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	pdfs(1,0);
	for(int i=1;(1<<i)<=n;i++){
		for(int j=1;j+(1<<i)-1<=n;j++){
			st[i][j]=cmpl(st[i-1][j],st[i-1][j+(1<<(i-1))]);
		}
	}
	cin>>q;
	int s,t,o1,o2,r;
	for(int i=1;i<=q;i++){
		cin>>s>>t>>o1>>o2>>r;
		if(r==1){
			if(o1==0&&o2==0){
				cout<<(s==t)<<"\n";
			}
			else if(o1==0&&o2==1){
				cout<<1<<"\n";
			}
			else if(o1==1&&o2==0){
				cout<<"1\n";
			}
			else cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
			continue;
		}
		if(o1==0&&o2==0){
			dfn=0;
			id.clear();
			for(int j=0;j<=cnt;j++){
				vector<int>().swap(to[j]);
			}
			cnt=0;
			dfs(s,0);
			int pt=1;
			for(int j=1;j<=n;j++){
				pt+=rk[f[j]]>rk[f[t]];
			}
			if(pt<=r){
				cout<<"1\n";
			}
			else cout<<"0\n";
		}
	}
	return 0;
}