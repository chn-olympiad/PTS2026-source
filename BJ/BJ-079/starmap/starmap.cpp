#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){srand(time(0));return;}
const int N=505;
int ans,g[N][N],h[N][N],n,k,p[N],q[N],ch[N];
bool vis[N];
void update(vector<int> v,int op){
	if(op)	invert(v);
	for(auto p:v)for(auto q:v)if(p!=q)h[p][q]^=1;
}
int check(int op){
	memcpy(h,g,sizeof(h));int ans=0;
	for(int id=1;id+k<n;id++){
		vector<int> v;int x=p[id];
		for(int i=id+1;i<=n;i++)v.emplace_back(p[i]);
		sort(v.begin(),v.end(),[&](int a,int b){return h[x][a]<h[x][b];});
		int pos=0,sz=v.size();
		while(pos<sz&&!h[x][v[pos]])pos++;
		if((pos&1)&&(k&1)){
			while(pos<k){
				int y=v[pos],z=v[pos+1];
				vector<int> rst;rst.emplace_back(x);
				for(auto p:v){
					if(rst.size()>=k)	break;
					if(p!=y&&p!=z)	rst.emplace_back(p);
				}
				rst.emplace_back(y),update(rst,op),rst.pop_back();
				rst.emplace_back(z),update(rst,op),pos+=2;
			}
			while(pos>k){
				int y=v[pos-1],z=v[pos-2];
				vector<int> rst;rst.emplace_back(x);
				for(auto p:v){
					if(rst.size()>=k)	break;
					if(p!=y&&p!=z)	rst.emplace_back(p);
				}
				rst.emplace_back(y),update(rst,op),rst.pop_back();
				rst.emplace_back(z),update(rst,op),pos-=2;
			}
			vector<int> res;res.emplace_back(x);
			for(int i=0;i<pos;i++)res.emplace_back(v[i]);
			update(res,op),ans+=sz;
		}else{
			while(pos>1){
				int y=v[pos-1],z=v[pos-2];
				vector<int> rst;rst.emplace_back(x);
				for(auto p:v){
					if(rst.size()>=k)	break;
					if(p!=y&&p!=z)	rst.emplace_back(p);
				}
				rst.emplace_back(y),update(rst,op),rst.pop_back();
				rst.emplace_back(z),update(rst,op),pos-=2;
			}
			ans+=sz-pos;
			if(pos){
				int y=v.front(),z;
				if(op==0)	z=v[ch[x]=(rand()%sz)];
				else	z=v[ch[x]];
				if(y!=z){
					vector<int> rst;rst.emplace_back(x);
					for(auto p:v){
						if(rst.size()>=k)	break;
						if(p!=y&&p!=z)	rst.emplace_back(p);
					}
					rst.emplace_back(y),update(rst,op),rst.pop_back();
					rst.emplace_back(z),update(rst,op),pos-=2;
				}
			}
		}
	}
	vector<int> rst;
	for(int i=n-k;i<=n;i++)rst.emplace_back(p[i]);
	int cnt=0,all=k*(k+1)>>1;
	for(auto p:rst)for(auto q:rst)if(p<q)cnt+=h[p][q];
	if(cnt<all-cnt)	update(rst,op),cnt=all-cnt;
	return ans+cnt;
}
inline void getn(int sz,int c){n=sz,k=c-1;}
int deg[N];
inline void solve(){
	memset(deg,0,sizeof(deg));
	int ans=n*(n-1)>>1,del=0;
	for(int i=1;i<=n;i++)for(int j=1;j<=n;j++)deg[i]+=g[i][j];
	for(int i=1;i<=n;i++)del+=(n-1-deg[i])%k;
	for(int i=1;i<=n;i++)	p[i]=i;
	if(k==2){
		ans-=(del>>1);report(ans);
		random_shuffle(p+1,p+1+n);
		int cnt=0;
		while(++cnt<=100&&check(0)!=ans)	random_shuffle(p+1,p+1+n);
		check(0),check(1);
	}else{
		int mx=0;
		for(int cs=0;cs<=100;cs++){
			random_shuffle(p+1,p+1+n);
			mx=max(mx,check(0));
		}
		report(ans=mx);int cnt=0;
		while(++cnt<=100&&check(0)!=ans)	random_shuffle(p+1,p+1+n);
		check(1);
	}
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	memset(g,0,sizeof(g)),getn(n,k);
	for(int i=0;i<m;i++)	g[u[i]][v[i]]=g[v[i]][u[i]]=1;
	if(k==2){
		report(n*(n-1)>>1);
		for(int i=1;i<=n;i++)for(int j=1;j<i;j++)if(!g[i][j])
			invert(vector<int>{i,j});
		return;
	}
	memset(vis,0,sizeof(vis)),ans=0,solve();
}
