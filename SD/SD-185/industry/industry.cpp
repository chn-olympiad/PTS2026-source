#include <bits/stdc++.h>
#define FAST ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
using namespace std;
/*
by qqqaaazzz
0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
10
9 6 0 0 8
7 2 0 0 10
4 3 0 0 10
9 10 0 0 1
8 10 0 0 3
10 1 0 0 10
8 6 0 0 3
7 5 0 0 6
10 9 0 0 10
4 9 0 0 2

*/
int c,n,m;
vector<int> v[500010];
int f[2010][2010];
struct Node{
	vector<Node> v;
};
bool cmp(Node x,Node y){
	if(x.v.empty()&y.v.empty()) return 0;
	sort(x.v.begin(),x.v.end(),cmp);
	sort(y.v.begin(),y.v.end(),cmp);
	for (int i=0;i<min(x.v.size(),y.v.size());i++){
		if(cmp(x.v[i],y.v[i])) return 1;
		if(cmp(y.v[i],x.v[i])) return 0;
	}
	return (x.v.size()>y.v.size());
}
Node my[2010];

void play(int d,int fa,int rt){
	if(d!=rt) my[rt].v.push_back(my[d]);
	for (auto i : v[d]) if(i!=fa) play(i,d,rt);
}

void dfs(int d,int fa){
	my[d].v.clear();
	
	int son = 0;
	for (auto i : v[d]){
		if(i!=fa){
			dfs(i,d);
			play(i,d,d);
//			++son;
//			my[d].v.push_back(my[i]);
		}
	}
//	cout << my[d].v.size() << "%%%\n";
}

void solve1(){
	for (int i=1;i<=n;i++){
		dfs(i,0); 
		for (int j=1;j<=n;j++){
			f[i][j] = 1;
			for (int k=1;k<=n;k++){
				f[i][j] += cmp(my[k],my[j]);
//				if(cmp(my[k],my[j])) cout << k << " " << j << "**\n";
			}
//			cout << f[i][j] << " ";
		}
//		cout << "\n";
	}
	cin >> m;
	while(m--){
		int x,y,o1,o2,r;
		cin >> x >> y >> o1 >> o2 >> r;
		cout << (f[x][y]<=r) << "\n";
	}
}
int rt;
int _f(int x,int y){
	if(x==rt) return (y==x? 1:2);
	if(y==x) return 1;
	if(y==rt) return 2;
	return 3;
}
void solve2(){
	for (int i=1;i<=n;i++) if(v[i].size()==n-1) rt = i;
	cin >> m;
	while(m--){
		int x,y,o1,o2,r;
		cin >> x >> y >> o1 >> o2 >> r;
		vector<int> may;
		if(x==y) may.push_back(x);
		else if(x==rt||y==rt) may.push_back(x),may.push_back(y);
		else may.push_back(x),may.push_back(y),may.push_back(rt);
		vector<int> X,Y;
		if(o1) X = may;
		else X.push_back(x);
		if(o2) Y = may;
		else Y.push_back(y);
		int z = 0;
		for (auto i : X) for (auto j : Y) z += (_f(i,j)<=r);
		cout << z << "\n";
//		cout << (f[x][y]<=r) << "\n";
	}
}
int st[500010][22];
int dpt[500010];
void ff(int d,int fa){
	dpt[d] = dpt[fa]+1;
	st[d][0] = fa;
	for (auto i : v[d]){
		if(i!=fa) ff(i,d);
	}
}
int LCA(int x,int y){
	if(dpt[x]<dpt[y]) swap(x,y);
	for (int j=20;j>=0;j--) if(dpt[st[x][j]]>=dpt[y]) x = st[x][j];
	if(x==y) return x;
	for (int j=20;j>=0;j--) if(st[x][j]!=st[y][j]) x = st[x][j],y = st[y][j];
	return st[x][0];
}
void solve3(){
	ff(1,0);
	for (int j=1;j<=20;j++){
		for (int i=1;i<=n;i++){
			st[i][j] = st[st[i][j-1]][j-1];
		}
	}
	cin >> m;
	/*
	2 5
	1 2
	1 3
	2 4
	2 5
	10
	1 3 1 1 1
	
	*/
	while(m--){
		int x,y,o1,o2,r;
		cin >> x >> y >> o1 >> o2 >> r;
		
		if(o1==0&&o2==0) cout << (x==y) << "\n";
		else if(o1==1&&o2==1) cout << dpt[x]+dpt[y]-2*dpt[LCA(x,y)]+1 << "\n";
		else cout << 1 << "\n";
	}
}
/*

*/

signed main()
{
//	system("fc industry9.out industry9.ans");
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> c >> n;
	for (int i=1;i<=n-1;i++){
		int x,y;
		cin >> x >> y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	if(c==1){
		solve2();
		return 0;
	}
	else if(c==2){
		solve3();
		return 0;
	}
	else if(n<=10){
		solve1();
		return 0;
	}
	else{
		
	}
	return 0;
}


