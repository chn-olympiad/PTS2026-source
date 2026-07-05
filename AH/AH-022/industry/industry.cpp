#include<bits/stdc++.h>
#define forr(i,a,b) for(int i=(a);i<=(b);i++)
#define roff(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=1e5+10;
int c,n,q,deg[N];
vector<int> e[N];
int sz[N],sn[N],fa[N],dep[N],top[N];
void dfs1(int nw,int f,int dp){
	dep[nw]=dp;int mx=0;sz[nw]=1;fa[nw]=f;
	for(auto i:e[nw]){
		if(i==f)continue;
		dfs1(i,nw,dp+1);
		sz[nw]+=sz[i];
		if(sz[i]>mx)mx=sz[i],sn[nw]=i;
	}
}
void dfs2(int nw,int f,int tp){
	top[nw]=tp;
	if(sn[nw]){
		dfs2(sn[nw],nw,tp);
	}
	for(auto i:e[nw]){
		if(i==f||i==sn[nw])continue;
		dfs2(i,nw,i);
	}
}
int getlca(int u,int v){
	while(top[u]!=top[v]){
		if(dep[top[u]]<dep[top[v]])swap(u,v);
		u=fa[top[u]];
	}
	if(dep[u]<dep[v])swap(u,v);
	return v;
}
int getdis(int u,int v){
	return dep[u]+dep[v]-2*dep[getlca(u,v)]+1;
}
vector<int> g[N];
int dm[N],rk[N],tr,p[N],ccnt[N];
void dfs4(int nw,int f){
	dm[nw]=0;
	for(auto i:e[nw]){
		if(i==f)continue;
		dfs4(i,nw);
		dm[nw]=max(dm[nw],dm[i]);
	}
	dm[nw]++;
	if(dm[nw]==1){
		rk[nw]=1;
	}
}
bool cp1(int x,int y){
	return dm[x]<dm[y];
}
bool cmp(int x,int y){
	int szz=min(g[x].size(),g[y].size());
	forr(i,0,szz-1){
		if(g[x][i]<g[y][i])return 1;
		if(g[x][i]>g[y][i])return 0;
	}
	
	if(g[x].size()<g[y].size())return 1;
	return 0;
	// return  x < y
}
bool ccp(int x,int y){
	return x>y;
}/*
void dfss(int nw,int fa){
	for(auto i:e[nw]){
		if(dm[i]==dm[nw]-1){cout<<nw<<' '<<i<<endl;
			dfss(i,nw);
			
		}
	}
}*/
int main(){
	ios::sync_with_stdio(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	forr(i,1,n-1){
		int u,v;cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
		deg[u]++;
		deg[v]++;
	}
	if(c==1){
		int root;
		forr(i,1,n)if(deg[i]==n-1)root=i;
		cin>>q;
		while(q--){
			int s,t,o1,o2,r;
			cin>>s>>t>>o1>>o2>>r;
			if(o1==1&&o2==1){
				if(s==root&&t==root){
					cout<<1<<endl;
				}else if(s==root||t==root){
					if(r==1)cout<<2<<endl;
					else cout<<4<<endl;
				}else {
					if(r==1)cout<<3<<endl;
					else if(r==2){
						cout<<7<<endl;
					}else{
						cout<<9<<endl;
					}
				}
			}else if(o1==0&&o2==0){
				if(s==t){
					cout<<1<<endl;
				}else if(s!=root&&t!=root){
					if(r>=3)cout<<1<<endl;
					else cout<<0<<endl;
				}else {
					if(r>=2)cout<<1<<endl;
					else cout<<0<<endl;
				}
			}else {
				if(s==t)cout<<1<<endl;
				else if(s==root||t==root){
					cout<<min(r,2)<<endl;
				}else{
					cout<<min(r,3)<<endl;
				}
			}
		}
		return 0;
	}else if(c==2){
		dfs1(1,1,1);dfs2(1,1,1);
		cin>>q;
		while(q--){
			int s,t,o1,o2,r;
			cin>>s>>t>>o1>>o2>>r;
			if(o1==0&&o2==0){
				cout<<(s==t)<<endl;
			}else if(o1==1&&o2==1){
				cout<<getdis(s,t)<<endl;
			}else{
				cout<<1<<endl;
			}
		}
		return 0;
	}else if(c>=5&&c<=8){
		cin>>q;//int cnts=0;
		while(q--){
			int s,t,o1,o2,r;
			cin>>s>>t>>o1>>o2>>r;//cnts++;
			dfs4(s,s);
			forr(i,1,n)p[i]=i;
			sort(p+1,p+1+n,cp1);
			int ll=1,rr=1;tr=1;
			while(ll<n&&dm[p[ll]]==1)ll++;
			while(ll<=n){
				rr=ll;
				while(rr<n&&dm[p[rr+1]]==dm[p[ll]])rr++;
				forr(i,ll,rr){
					for(auto j:e[p[i]]){
						if(dm[j]==dm[p[i]]-1){
							g[p[i]].push_back(rk[j]);
						}
					}		
					sort(g[p[i]].begin(),g[p[i]].end(),ccp);
				}
				sort(p+ll,p+1+rr,cmp);
				forr(i,ll,rr){
					if(i==ll||cmp(p[i-1],p[i])){
						rk[p[i]]=++tr;
					}else rk[p[i]]=tr;
				}
				ll=rr+1;
			}
			forr(i,1,n)ccnt[rk[i]]++;
			roff(i,n,1)ccnt[i]+=ccnt[i+1];
			/*if(cnts==454){
				cout<<ccnt[rk[t]+1]+1<<' '<<dm[t]<<' ';
				int cts=0;
				forr(i,1,n)if(rk[i]==rk[t])cts++;
				cout<<cts<<' ';
				//forr(i,1,n){
			//		cout<<p[i]<<' '<<rk[p[i]]<<"  ";
			//		for(auto j:g[p[i]])cout<<j<<' ';
			//		cout<<endl;
			//	}
			//	forr(i,1,n)if(rk[i]==27){dfss(i,i);cout<<endl;}
			}*/
			cout<<((ccnt[rk[t]+1]+1)<=r)<<endl;
			forr(i,1,n)g[i].clear(),dm[i]=p[i]=rk[i]=0,ccnt[i]=0;
		}
		return 0;
	}
	return 0;
}
