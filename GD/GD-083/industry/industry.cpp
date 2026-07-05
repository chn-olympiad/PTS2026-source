#include<bits/stdc++.h>
using namespace std;
#define ve vector
#define pii pair<int,int>
#define fi first
#define se second
#define mp make_pair
#define pb push_back
#define ull unsigned long long
const int N=1e5+5,M=2005,p=133;
int d[N],lb[N],F[N];
ull pw[N],hsh[N];
ve<int>e[N];
inline int lca(int x,int y){
	if(d[x]<d[y])swap(x,y);
	while(d[x]>d[y])x=(d[lb[x]]>=d[y]?lb[x]:F[x]);
	while(x^y)(lb[x]^lb[y]?(x=lb[x],y=lb[y]):(x=F[x],y=F[y]));
	return x;
}
int dis(int x,int y){return d[x]+d[y]-(d[lca(x,y)]<<1);}
void solve(int id){
	int m;cin>>m;
	while(m--){
		int s,t,r,op,op1;
		cin>>s>>t>>op>>op1>>r;
		ve<int>X,Y;
		if(s==t)X=Y={s};
		else if(s==id||t==id){
			if(op)X={s,t};else X={s};
			if(op1)Y={s,t};else Y={t};
		}else{
			if(op)X={s,t,id};else X={s};
			if(op1)Y={s,t,id};else Y={t};
		}
		int ans=0;
		for(int i:X)
			for(int j:Y)
				ans+=((j==i?1:(j==id||i==id?2:3))<=r);
		cout<<ans<<'\n';
	}
}
int dfn[N],low[N],ct,rk[N],val[M][M],cnt[N];
ve<int>w;
void get_lf(int u,int fa){
	d[u]=d[F[u]=fa]+1;
	int x=lb[fa],y=lb[x];
	lb[u]=(d[fa]-d[x]==d[x]-d[y]?y:fa);
	int cr=0;dfn[u]=++ct;
	for(int v:e[u])if(v^fa)
		get_lf(v,u),++cr;
	if(!cr)w.pb(u);low[u]=ct;
}
int c,n,mx[N],id,maxd,tot;
ve<pii>tmp[N];
bool vis[N];
unordered_map<ull,bool>flag;
void getrk(int i,int I,int L,int R,int &r){
	assert(L<=R);
	int lst=R;if(!r)return;
	for(int j=R-1;j>=L;j--)
		if(val[tmp[i][j].se][I]!=val[tmp[i][j+1].se][I]){
			if(r>=lst-j){
				for(int k=lst;k>j;k--)vis[tmp[i][k].se]=1,
					r-=!flag[hsh[tmp[i][k].se]],flag[hsh[tmp[i][k].se]]=1;
				flag.clear();lst=j;
			}else if(r){
				if(!I){
					for(int k=j+1;k<=lst;k++)
						vis[tmp[i][k].se]=1;
					--r;continue;
				}
				sort(tmp[i].begin()+j+1,tmp[i].begin()+lst+1,[&](pii x,pii y){return val[x.se][I-1]<val[y.se][I-1];}),
				getrk(i,I-1,j+1,lst,r);if(!r)return;
			}
		}
	if(r>=lst-L+1){
		for(int k=L;k<=lst;k++)vis[tmp[i][k].se]=1,
			r-=!flag[hsh[tmp[i][k].se]],flag[hsh[tmp[i][k].se]]=1;
		flag.clear();
		return;
	}else if(r){
		if(!I){
			for(int k=L;k<=lst;k++)
				vis[tmp[i][k].se]=1;
			--r;
			return;
		}
		sort(tmp[i].begin()+L,tmp[i].begin()+lst+1,[&](pii x,pii y){return val[x.se][I-1]<val[y.se][I-1];}),getrk(i,I-1,L,lst,r);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0); 
	cin>>c>>n;
	for(int i=pw[0]=1;i<=n;i++)pw[i]=pw[i-1]*p;
	for(int i=1,u,v;i<n;i++)
		cin>>u>>v,++d[u],++d[v],
		e[u].pb(v),e[v].pb(u);
	for(int i=1;i<=n;i++)
		if(d[i]>maxd)maxd=d[i],id=i;
	if(maxd==n-1){solve(id);return 0;}
	get_lf(1,0);
	int m;cin>>m;
	while(m--){
		int s,t,op,op1,r;
		cin>>s>>t>>op>>op1>>r;
		if(r==1){
			ve<int>w;int X[2],Y[2];
			X[0]=s,Y[1]=t;
			X[1]=(op?t:s);
			Y[0]=(op1?s:t);
			for(int i=0;i<2;i++)
				for(int j=0;j<2;j++)
					w.pb(lca(X[i],Y[j]));
			sort(w.begin(),w.end(),[&](int x,int y){return d[x]>d[y];});
			int lc=lca(w[0],w[1]);
			cout<<dis(w[0],w[1])+(dis(lc,X[0])+dis(lc,X[1])==dis(X[0],X[1])&&
								  dis(lc,Y[0])+dis(lc,Y[1])==dis(Y[0],Y[1]))<<'\n';
			continue;
		}
		if(!op){
			w.clear(),ct=0,tot=0,get_lf(s,0);
			for(int i=1;i<=n;i++)vis[i]=0;
			for(int i=1;i<=n;i++){
				int c=0;mx[i]=0;
				for(int j:w)
					if(dfn[i]<=dfn[j]&&low[i]>=dfn[j]){
						if(d[j]-d[i]>mx[i])mx[i]=d[j]-d[i],c=1;
						else if(d[j]-d[i]==mx[i])++c;
						++val[i][d[j]-d[i]],hsh[i]+=pw[d[j]-d[i]];
					}
				tmp[mx[i]].pb(mp(c,i));
			}
			for(int j=0;j<n;j++)
				sort(tmp[j].begin(),tmp[j].end());
			int lst=n;
			for(int i=n-1;~i;i--){
				int ned=0;
				for(pii j:tmp[i])
					ned+=!flag[hsh[j.se]],flag[hsh[j.se]]=1;
				flag.clear();
				if(r>=ned)r-=ned,lst=i;
				else{getrk(i,i,0,tmp[i].size()-1,r);if(!r)break;}
			}
			int ans=0;
			if(op1){
				int lc=lca(s,t);
				for(int u=s;u!=lc;u=F[u])ans+=(mx[u]>=lst||vis[u]);
				for(int u=t;u!=lc;u=F[u])ans+=(mx[u]>=lst||vis[u]);
				ans+=(mx[lc]>=lst||vis[lc]);
			}else ans=(mx[t]>=lst||vis[t]);
			for(int j=0;j<n;j++)tmp[j].clear();
			cout<<ans<<'\n';
		}
	}
	return 0;
}
