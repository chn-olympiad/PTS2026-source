#include<bits/stdc++.h>
using namespace std;
int c,n,m,x,y,s,t,r,i,ox,oy;
vector<int>v[100005];
void solvea(){
	int rt;
	vector<int>x,y;
	for(i=1;i<=n;i++)if(v[i].size()>1)rt=i;
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		x.clear();
		y.clear();
		x.push_back(s);
		if(ox&&s!=t){
			x.push_back(t);
			if(s!=rt&&t!=rt)x.push_back(rt);
		}
		y.push_back(t);
		if(oy&&s!=t){
			y.push_back(s);
			if(s!=rt&&t!=rt)y.push_back(rt);
		}
		c=0;
		for(auto s:x){
			for(auto t:y){
				if(s==rt){
					if(t==rt)c++;
					else c+=(r>1);
				}else{
					if(s==t)c++;
					else if(t==rt)c+=(r>1);
					else c+=(r>2);
				}
			}
		}
		cout<<c<<'\n';
	}
	return;
}
int d[100005],f[100005],_d[100005];
vector<int>p[100005];
void dfs(int x,int y){
	d[x]=d[y]+1;
	f[x]=y;
	for(auto i:v[x]){
		if(i==y)continue;
		dfs(i,x);
	}
}
void dfs2(int x,int y){
	_d[x]=_d[y]+1;
	p[x].clear();
	p[x].push_back(d[x]);
	for(auto i:v[x]){
		if(i==y)continue;
		for(auto j:p[i])p[x].push_back(j);
	}
}
bool cmp(vector<int>a,vector<int>b){
	for(int i=0;i<min(a.size(),b.size());i++)if(a[i]!=b[i])return a[i]>b[i];
	return a.size()>b.size();
}
void init(int x){
	int i;
	dfs2(x,0);
	for(i=1;i<=n;i++)sort(p[i].begin(),p[i].end(),greater<int>());
}
int F(int x,int y){
	int i,c=0;
	for(i=1;i<=n;i++)if(cmp(p[i],p[y]))c++;
	return c;
}
void solveb(){
	vector<int>x,y;;
	dfs(1,0);
	while(m--){
		cin>>s>>t>>ox>>oy>>r;
		x.clear();
		y.clear();
		if(ox){
			if(d[s]<d[t])swap(s,t);
			while(d[s]>d[t]){
				x.push_back(s);
				s=f[s];
			}
			while(s!=t){
				x.push_back(s);
				x.push_back(t);
				s=f[s];
				t=f[t];
			}
			x.push_back(s);
		}else x.push_back(s);
		y.push_back(t);
		if(oy)y=x;
		c=0;
		for(auto s:x){
			init(s);
			for(auto t:y){
				c+=(F(s,t)<r);
			}
		}
		cout<<c<<'\n';
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	cin>>c>>n;
	for(i=n;--i;){
		cin>>x>>y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	cin>>m;
	if(c==1)return solvea(),0;
	solveb();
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
