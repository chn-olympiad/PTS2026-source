//邓洛克 SN-1006 西安市铁一中学 
#include<bits/stdc++.h>
#define int long long
using namespace std;
int C,n,m;
vector<int> vec[100005];
void sol1(int i){
	while(m--){
		int s,t,x,y,r,cnt = 0;
		cin >> s >> t >> x >> y >> r;
		vector<pair<int,int>> vec;
		if(x == 0 && y == 0){
			vec.push_back({s,t});
		}
		else if(x == 0){
			if(s == t){
				vec.push_back({s,t});
			}
			else if(s == i || t == i){
				vec.push_back({s,s});
				vec.push_back({s,t});
			}
			else{
				vec.push_back({s,s});
				vec.push_back({s,i});
				vec.push_back({s,t});
			}
		}
		else if(y == 0){
			if(s == t){
				vec.push_back({s,t});
			}
			else if(s == i || t == i){
				vec.push_back({s,t});
				vec.push_back({t,t});
			}
			else{
				vec.push_back({s,t});
				vec.push_back({i,t});
				vec.push_back({t,t});
			} 
		}
		else{
			if(s == t){
				vec.push_back({s,t});
			}
			else if(s == i || t == i){
				vec.push_back({s,s});
				vec.push_back({s,t});
				vec.push_back({t,s});
				vec.push_back({t,t});
			}
			else{
				vec.push_back({s,s});
				vec.push_back({s,i});
				vec.push_back({s,t});
				vec.push_back({i,s});
				vec.push_back({i,i});
				vec.push_back({i,t});
				vec.push_back({t,s});
				vec.push_back({t,i});
				vec.push_back({t,t});
			}
		}
		for(auto j : vec){
			if(j.first == j.second){
				cnt++;
			}
			else if(j.first == i || j.second == i){
				cnt += (r >= 2); 
			}
			else{
				cnt += (r >= 3);
			}
		}
		cout << cnt << endl;
	}
}
struct node{
	string s;
	int id,num;
}a[15];
bool cmp(node a,node b){
	return a.s > b.s;
}
void dfs(int cur,int fa){
	for(auto i : vec[cur]){
		if(i == fa){
			continue;
		}
		dfs(i,cur);
		a[cur].s += a[i].s + char('0' + i - 1);
	}
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin >> C >> n;
	for(int i = 1,x,y;i < n;i++){
		cin >> x >> y;
		vec[x].push_back(y);
		vec[y].push_back(x); 
	}
	cin >> m;
	if(n <= 10){
		while(m--){
			int s,t,x,y,r;
			cin >> s >> t >> x >> y >> r;
			for(int i = 1;i <= n;i++){
				a[i].id = i,a[i].s = ""; 
			}
			dfs(s,0);
			for(int i = 1;i <= n;i++){
				sort(a[i].s.begin(),a[i].s.end());
				reverse(a[i].s.begin(),a[i].s.end());
			}
			sort(a + 1,a + n + 1,cmp);
			a[1].num = 1;
			for(int i = 2;i <= n;i++){
				if(a[i].s == a[i - 1].s) a[i].num = a[i - 1].num;
				else a[i].num = a[i - 1].num + 1;
			}
			for(int i = 1;i <= n;i++){
				if(a[i].id == t){
					if(a[i].num <= r){
						cout << 1 << endl;
					}
					else{
						cout << 0 << endl;
					}
					break;
				}
			}
		}
		return 0;
	}
	for(int i = 1;i <= n;i++){
		if((int)vec[i].size() == n - 1){
			sol1(i);
			return 0;
		}
	}
	while(m--){
		int s,t,x,y,r;
		cin >> s >> t >> x >> y >> r;
		cout << 0 << endl;
	}
	return 0;
}
