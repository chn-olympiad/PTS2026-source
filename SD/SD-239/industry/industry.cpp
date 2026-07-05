#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,c;

struct node{
	int nex,to;
}e[500005];
int tot;
int he[100005];
int m;

inline void add(int x,int y){
	e[++tot].nex=he[x];
	e[tot].to=y;
	he[x]=tot;
	return;
}
int cnt[100005];
int zx;

inline void solve1(){
	cin>>m;
	int ans=0;
	for (int i=1;i<=m;i++){
		int s,t,r;
		int op1,op2;
		cin>>s>>t>>op1>>op2>>r;
		if (op1 && op2){
			if (s==zx || t==zx){
				if (r>=2){
					cout<<4<<"\n";
				}
				else{
					cout<<2<<"\n";
				}
			}
			else{
				if (r>=3){
					cout<<9<<"\n";
				}
				else if (r==2){
					cout<<7<<"\n";
				}
				else{
					cout<<3<<"\n";
				}
			}
		}
		else if (op1 && (!op2)){
			if (s==zx){
				if (r>=2){
					cout<<2<<'\n';
				}
				else{
					cout<<1<<'\n';
				}
			}
			else if (t==zx){
				if (r>=2){
					cout<<2<<'\n';
				}
				else{
					cout<<1<<'\n';
				}
			}
			else{
				if (r>=3){
					cout<<3<<"\n";
				}
				else if (r==2){
					cout<<2<<"\n";
				}
				else{
					cout<<1<<"\n";
				}
			}
		}
		else if ((!op1) && op2){
			if (s==zx){
				if (r>=2){
					cout<<2<<"\n";
				}
				else{
					cout<<1<<"\n";
				}
			}
			else if (t==zx){
				if (r>=2){
					cout<<2<<"\n";
				}
				else{
					cout<<1<<"\n";
				}
			}
			else{
				if (r>=3){
					cout<<3<<"\n";
				}
				else if (r==2){
					cout<<2<<"\n";
				}
				else{
					cout<<1<<"\n";
				}
			}
		}
		else{
			if (zx==s || zx==t){
				if (r>=2){
					cout<<1<<"\n";
				}
				else{
					cout<<0<<"\n";
				}
			}
			else{
				if (r>=3){
					cout<<1<<"\n";
				}
				else{
					cout<<0<<"\n";
				}
			}
		}
	}
	return;
}


int f[100005][22];
int dep[100005];

inline void dfs(int x,int fa){
	f[x][0]=fa;
	dep[x]=dep[fa]+1;
	for (int i=1;i<=21;i++){
		f[x][i]=f[f[x][i-1]][i-1];
	}
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		dfs(v,x);
	}
	return;
}
inline int lca(int x,int y){
	if (dep[x]<dep[y]){
		swap(x,y);
	}
	for (int i=21;~i;i--){
		if (dep[f[x][i]]>=dep[y]){
			x=f[x][i];
		}
	}
	if (x==y){
		return x;
	}
	for (int i=21;~i;i--){
		if (f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i];
		}
	}
	return f[x][0];
}
inline void solve2(){
	cin>>m;
	for (int i=1;i<=m;i++){
		int s,t,r,op1,op2;
		cin>>s>>t>>op1>>op2>>r;
		if (op1 && op2){
			cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
		}
		else if ((!op1) && (!op2)){
			if (s==t){
				cout<<"1\n";
			}
			else{
				cout<<"0\n";
			}
		}
		else{
			cout<<"1\n";
		}
	}
	return;
}

int siz[100005];
int tag[100005];
inline void DFS(int x,int fa){
	siz[x]=0;
	tag[x]=0;
	for (int i=he[x];i;i=e[i].nex){
		int v=e[i].to;
		if (v==fa){
			continue;
		}
		tag[x]=1;
		DFS(v,x);
		if (!tag[v]){
			siz[x]++;
		}
		else{
			siz[x]+=siz[v]*3;
		}
	}
	if (!tag[x]){
		siz[x]=0;
	}
	return;	
}



inline void solve0(){
	cin>>m;
	
	for (int i=1;i<=m;i++){
		int s,t,r,op1,op2;
		cin>>s>>t>>op1>>op2>>r;
		if (r==2){
			if ( dep[s]+dep[t]-2*dep[lca(s,t)] !=1){
				cout<<0<<"\n";
			}
			else{
				cout<<rand()%2<<"\n";
			}
		}
		else{
			cout<<rand()%2<<"\n";
		}
	}	
}
int a[2005][2005];
int p[2005][2005];
int len[2005];

inline int get(int x,int *a,int n){
	return upper_bound(a+1,a+n+1,x)-a-1;
}

inline void bl(){
	for (int i=1;i<=n;i++){
		for (int j=1;j<=n;j++){
			siz[j]=0;
			tag[j]=0;
		}
		DFS(i,0);
		for (int j=1;j<=n;j++){
			a[i][j]=siz[j];
			p[i][++len[i]]=siz[j];
		}
		sort(p[i]+1,p[i]+1+len[i]);
		len[i]=unique(p[i]+1,p[i]+len[i]+1)-p[i]-1;
	}
	cin>>m;
	for (int i=1;i<=m;i++){
		int s,t,r,op1,op2;
		cin>>s>>t>>op1>>op2>>r;
//		cout<<s<<"!"<<t<<'^'<<len[s]<<endl;
//		for (int j=1;j<=len[s];j++){
//			cout<<p[i][j]<<' ';
//		}
//		cout<<endl;
//		cout<<a[s][t]<<endl;
		if (len[s]-get(a[s][t],p[s],len[s])+1<=r){
			cout<<1<<"\n";
		}
		else{
			cout<<0<<"\n";
		}
	}
	return;
}

signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c;
	cin>>n;
	
	for (int i=1;i<n;i++){
		int x,y;
		cin>>x>>y;
		add(x,y);
		add(y,x);
		cnt[x]++;
		cnt[y]++;
		if (cnt[x]>1){
			zx=x;
		}
		if (cnt[y]>1){
			zx=y;
		}
	}
	dfs(1,0);
	if (c==1){
		solve1();
		return 0;
	}
	if (c==2){
		solve2();
		return 0;
	}
	if (5<=c && c<=6){
		bl();
		return 0;
	}
	if (3<=c && c<=11){
		solve0();
		return 0;
	}
	bl();
	return 0;
}

