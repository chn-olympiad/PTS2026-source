#include"starmap.h"
#include<string.h>
#include<vector>
#include<queue>
#include<algorithm>

using namespace std;

void init(int c,int t){return ;}

const int N=505;

int dg[N],g[N][N],vis[N],op[N];
vector<int> a,b,c,d,e;
vector<vector<int> > ans;
queue<int> q;

void _invert(vector<int> s){
	ans.push_back(s);

	for(int i=0,j;i<s.size();i++)
		for(j=i+1;j<s.size();j++){
			if(g[s[i]][s[j]])
				dg[s[i]]--,dg[s[j]]--;
			else
				dg[s[i]]++,dg[s[j]]++;

			g[s[i]][s[j]]^=1;
			g[s[j]][s[i]]^=1;
		}
}

void solve(int s,int x,int k){
	int i,y;

	for(i=1;i<=s;i++) vis[i]=-1;

	vis[x]=-2;
	q.push(x);

	while(!q.empty()){
		x=q.front();
		q.pop();

		for(i=0;i<=x;i++){
			y=x-i+k-i;

			if(x+k-i<=s&&vis[y]==-1){
				vis[y]=x;
				op[y]=i;
				q.push(y);
			}
		}
	}

	d.clear();

	for(i=s;vis[i]>=0;i=vis[i])
		d.push_back(op[i]);
}

void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	int i,j,x,y,t=0,res=0;
	e.clear();
	ans.clear();
	memset(dg,0,sizeof(dg));
	memset(g,0,sizeof(g));

	for(i=1;i<=n;i++)
		e.push_back(i);
	
	for(i=0;i<m;i++)
		dg[u[i]]++,dg[v[i]]++,g[u[i]][v[i]]=g[v[i]][u[i]]=1;

	while(e.size()>k){
		x=e[0];

		for(int v:e)
			if(!(k&1)||((e.size()-dg[v])&1)){
				x=v;
				break;
			}

		a.clear();
		b.clear();

		for(int v:e)
			if(v!=x){
				if(g[x][v]) a.push_back(v);
				else b.push_back(v);
			}

		if((k&1)&&!((e.size()-dg[x])&1)) b.pop_back();
		
		solve(a.size()+b.size(),a.size(),k-1);

		while(!d.empty()){
			y=d.back();
			d.pop_back();

			c.clear();
			c.push_back(x);

			for(i=0;i<y;i++){
				c.push_back(a.back());
				a.pop_back();
			}

			for(i=0;i<k-y-1;i++){
				c.push_back(b.back());
				b.pop_back();
			}

			_invert(c);

			for(i=0;i<k-y-1;i++){
				a.push_back(c.back());
				c.pop_back();
			}

			for(int v:c) if(v!=x) b.push_back(v);
		}

		for(int v:e)
			if(g[x][v]) dg[v]--;

		res+=dg[x];
		c.clear();

		for(int v:e)
			if(v!=x) c.push_back(v);

		swap(e,c);
	}

	for(int v:e)
		t+=dg[v];

	if(t<k*(k-1)/2){
		_invert(e);
		t=k*(k-1)-t;
	}

	res+=t/2;
	report(res);

	for(auto s:ans)
		invert(s);
}