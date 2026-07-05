#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int maxn = 505;
int id, N, K, b[maxn], hh, dd, mx, c[maxn];
bool vis[maxn][maxn];
set<int> st[maxn];
struct S{
	int a, b, c;
}a[maxn * maxn];
vector<int> ll[maxn * maxn];
void init(int c, int t) {
	id = c;
    return;
}
bool pp;
void dfs(int x, int last){
//	if(pp) return ;
	if(x > K){
		int cnt = 0;
		for(int i = 1;i <= K;i++){
			for(int j = i + 1;j <= K;j++){
				cnt += vis[b[i]][b[j]];
			}
		}
		int all = K * (K - 1) / 2;
		if(all - cnt > cnt){
			if(all - cnt - cnt > mx){
				for(int i = 1;i <= K;i++) c[i] = b[i];
			}
			mx = max(mx, all - cnt - cnt);
//			hh += all - cnt - cnt;
			pp = 1;//dd++;
//			cout << hh << "----" << endl;
			
////				cout << b[i] << ' ';
//				ll[dd].push_back(b[i]);
//				for(int j = i + 1;j <= K;j++){
//					vis[b[i]][b[j]] = !vis[b[i]][b[j]];
//					vis[b[j]][b[i]] = !vis[b[j]][b[i]];
//				}
//			}
//			cout << endl;
		}
		return ;
	}
	for(int i = last + 1;i <= N;i++){
		b[x] = i;
		dfs(x + 1, i);
		b[x] = 0;
	}
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
//    report(6);
//    invert(std::vector<int>{1, 3});
	if(id >= 5 && id <= 7){
		memset(vis, 0, sizeof(vis));
		int len = u.size(), ans = 0;
		for(int i = 0;i < len;i++) vis[u[i]][v[i]] = vis[v[i]][u[i]] = 1;
		for(int i = 1;i <= n;i++) st[i].clear();
		for(int i = 1;i <= n;i++){
			for(int j = i + 1;j <= n;j++){
				if(vis[i][j]) continue;
				st[i].insert(j);
				st[j].insert(i);
			}
		}
		bool now = 1;
//		cout << "OK" << endl;
		while(now){
			now = 0;
			for(int i = 1;i <= n;i++){
				if(st[i].size() < 2) continue;
//				cout << st[i].size() << endl; 
//				cout << i << "----" << endl;
				int cnt = 0, last = 0;
				for(auto j : st[i]){
//					cout << j << ' ';
					cnt++;
					if(cnt == 2){
						a[++ans].a = i, a[ans].b = j, a[ans].c = last;
						cnt = 0;
						vis[i][j] = vis[i][last] = 1;
						vis[j][i] = vis[last][i] = 1;
//						st[i].erase(j);
//						st[i].erase(last);
						st[j].erase(i);
						st[last].erase(i);
						len += 2;
						if(vis[j][last]){
							vis[j][last] = vis[last][j] = 0;
							st[j].insert(last);
							st[last].insert(j);
							len--;
						}else{
							vis[j][last] = vis[last][j] = 1;
							st[j].erase(last);
							st[last].erase(j);
							len++;
						}
//						cout << i << ' ' << j << ' ' << last << ' ' << len << ' ' << vis[last][j] << endl; 
						now = 1;
					}
					last = j;
				}
				int gg = st[i].size();
				st[i].clear();
				if(gg % 2){
					st[i].insert(last);
				}
//				cout << endl;
			}
		}
	    report(len);
	//    cout << ans << "----" << endl;
	    for(int i = 1;i <= ans;i++){
	//    	cout << a[i].a << ' ' << a[i].b << ' ' << a[i].c << endl;
	    	invert(vector<int>{a[i].a, a[i].b, a[i].c});
		}
	}else if(id <= 2){
		N = n, K = k;
		memset(vis, 0, sizeof(vis));
		int len = u.size();
		for(int i = 0;i < len;i++) vis[u[i]][v[i]] = vis[v[i]][u[i]] = 1;
		pp = 1, dd = 0;
		hh = len;
		while(pp){
			pp = 0, mx = 0;
			dfs(1, 0);
			if(pp){
				dd++, hh += mx;
//				cout << hh << "-----" << endl;
				for(int i = 1;i <= K;i++){
//					cout << c[i] << ' ';
					ll[dd].push_back(c[i]);
					for(int j = i + 1;j <= K;j++){
						vis[c[i]][c[j]] = !vis[c[i]][c[j]];
						vis[c[j]][c[i]] = !vis[c[j]][c[i]];
					}
				}
//				cout << endl;
			}
		}
		report(hh);
		for(int i = 1;i <= dd;i++){
			invert(ll[i]);
			ll[i].clear();
		}
	}
}
/*
#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int maxn = 505;
int id;
bool vis[maxn][maxn];
set<int> st[maxn];
struct S{
	int a, b, c;
}a[maxn * maxn];
void init(int c, int t) {
	id = c;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
//    report(6);
//    invert(std::vector<int>{1, 3});
	if(id >= 5 && id <= 7){
		memset(vis, 0, sizeof(vis));
		int len = u.size(), ans = 0;
		for(int i = 0;i < len;i++) vis[u[i]][v[i]] = vis[v[i]][u[i]] = 1;
		for(int i = 1;i <= n;i++) st[i].clear();
		for(int i = 1;i <= n;i++){
			for(int j = i + 1;j <= n;j++){
				if(vis[i][j]) continue;
				st[i].insert(j);
				st[j].insert(i);
			}
		}
		bool now = 1;
//		cout << "OK" << endl;
		while(now){
			now = 0;
			for(int i = 1;i <= n;i++){
				if(st[i].size() < 2) continue;
//				cout << st[i].size() << endl; 
//				cout << i << "----" << endl;
				int cnt = 0, last = 0;
				for(auto j : st[i]){
//					cout << j << ' ';
					cnt++;
					if(cnt == 2){
						a[++ans].a = i, a[ans].b = j, a[ans].c = last;
						cnt = 0;
						vis[i][j] = vis[i][last] = 1;
						vis[j][i] = vis[last][i] = 1;
//						st[i].erase(j);
//						st[i].erase(last);
						st[j].erase(i);
						st[last].erase(i);
						len += 2;
						if(vis[j][last]){
							vis[j][last] = vis[last][j] = 0;
							st[j].insert(last);
							st[last].insert(j);
							len--;
						}else{
							vis[j][last] = vis[last][j] = 1;
							st[j].erase(last);
							st[last].erase(j);
							len++;
						}
//						cout << i << ' ' << j << ' ' << last << ' ' << len << ' ' << vis[last][j] << endl; 
						now = 1;
					}
					last = j;
				}
				int gg = st[i].size();
				st[i].clear();
				if(gg % 2){
					st[i].insert(last);
				}
//				cout << endl;
			}
		}
	    report(len);
	//    cout << ans << "----" << endl;
	    for(int i = 1;i <= ans;i++){
	//    	cout << a[i].a << ' ' << a[i].b << ' ' << a[i].c << endl;
	    	invert(vector<int>{a[i].a, a[i].b, a[i].c});
		}
	}else if(id <= 2){
		
	}
}
*/
