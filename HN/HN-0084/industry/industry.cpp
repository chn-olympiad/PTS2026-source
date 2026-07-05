#include<bits/stdc++.h>
using namespace std;
int n,m,id;
vector<int> v[500005],e[500005];
int fa[500005],dep[500005],rnk[500005];
void dfs(int x,int y){
	fa[x] = y;
	dep[x] = 1;
	//cout << "!" << x  << " " << dep[x] << '\n'
	for(int i = 0;i < v[x].size();i++){
		if(v[x][i] != y)dfs(v[x][i],x),dep[x] = max(dep[v[x][i]]+1,dep[x]);
	}
	e[dep[x]].push_back(x);
}
int main(){
	
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> id >> n;
	for(int i = 1;i < n;i++){
		int x,y;
		cin >> x >> y;
		v[x].push_back(y);
		v[y].push_back(x);
	}
	int m,num1 = 0;
	cin >> m;
	while(m--){
		for(int i = 1;i <= n;i++) e[i].clear();
		int x,y,xx,yy,z;
		cin >> x >> y >> xx >> yy >> z;
		dfs(x,0);
		int num = 0;
		for(int i  = 1;i <= n;i++){
			if(e[i].size()){
				vector<pair<vector<int> ,int > > r;
				for(int j = 0;j < e[i].size();j++){
					vector<int> l;
					for(int k = 0;k < v[e[i][j]].size();k++){
						if(v[e[i][j]][k] != fa[e[i][j]]){
							l.push_back(rnk[v[e[i][j]][k]]);
						}
					} 
					sort(l.begin(),l.end());
					reverse(l.begin(),l.end());
					r.push_back(make_pair(l,e[i][j]));
				}
				sort(r.begin(),r.end());
				reverse(r.begin(),r.end());
				int siz = r.size();
				for(int j = siz-1;j >= 0;j--){
					//cout << r[j].second << ":" << num << '\n';
					rnk[r[j].second] = ++num;
				}
				//cout << '\n';
				for(int j = 0;j+1 < siz;j++){
					if(r[j].first == r[j+1].first){
						rnk[r[j+1].second] = rnk[r[j].second];
					}
				}
			}
		}
		cout << (n - rnk[y] + 1 <= z) << '\n';
		//cout << (n - rnk[y] + 1 <= z)<<" " << ++num1<< " " << x << " " << y << " " << xx << " " << yy << " " << z << '\n';
	}
}
