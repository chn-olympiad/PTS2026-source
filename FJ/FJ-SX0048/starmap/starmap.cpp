#include "starmap.h"
#include <cstdio>

int cc;
void init(int c , int t){
	c = cc;
}

bool g[505][505];

namespace wa {
	int kk , nn;
	int choose[505] , qwq , lcj[505];

	std::vector <int> inv_s[250005];

	void dfs(int x , int y , int sum){
		if(!y){
			// printf("%d::" , sum); for(int i = 1;i <= kk;i++) printf("%d " , choose[i]); putchar('\n');
			if(sum <= qwq) return ;
			qwq = sum;
			for(int i = 1;i <= kk;i++) lcj[i] = choose[i];
			return ;
		}
		choose[y] = x;
		int t = sum;
		for(int i = y + 1;i <= kk;i++){
			// printf("%d %d:%d\n" , choose[i] , x , !g[choose[i]][x]);
			t += (!g[choose[i]][x]);
		}
		dfs(x + 1 , y - 1 , t);

		if(x + y > nn) return ;
		dfs(x + 1 , y , sum);
	}

	void change(int x){
		if(x > kk) return ;
		for(int i = 1;i < x;i++) g[lcj[x]][lcj[i]] ^= 1;
		change(x + 1);
	}

	void solve(int n , int m , int k , int p , std::vector<int> u , std::vector<int> v){
		kk = k; nn = n;
		for(int i = 1;i <= n;i++) for(int j = 1;j <= n;j++) g[i][j] = 0;
		for(int i = 0;i < m;i++){
			if(u[i] < v[i]) g[u[i]][v[i]] = 1;
			else g[v[i]][u[i]] = 1;
		}
		const int K = k * (k - 1) / 2;
		for(int j = 1;j <= p;j++){
			qwq = 0;
			dfs(1 , k , 0);
			// printf("%d\n" , qwq);
			if(qwq < K - qwq){ p = j - 1; break;}
			for(int i = 1;i <= k;i++) inv_s[j].push_back(lcj[i]);
			change(1);
			// if(j == 2){ p = j; break; }
		}
		// printf("%d\n" , p);
		int ans = 0;
		for(int i = 1;i <= n;i++) for(int j = i + 1;j <= n;j++)
			ans += g[i][j];
		report(ans);
		for(int i = 1;i <= p;i++) invert(inv_s[i]);
		for(int i = 1;i <= p;i++) inv_s[i].clear();
	}
}

namespace QWQ {
	int black[505] , cnt , lcj[505] , ln , qwq , nn;
	void dfs(int x){
		if(x > nn){
			int sum = 0;
			for(int i = 1;i <= nn;i++) for(int j = i + 1;j <= nn;j++) sum += g[i][j];
			if(sum <= qwq) return ;
			qwq = sum;
			for(int i = 1;i <= cnt;i++) lcj[i] = black[i];
			ln = cnt;
			return ;
		}
		black[++cnt] = x;
		for(int i = 1;i < cnt;i++) g[black[i]][x] ^= 1;
		dfs(x + 1);
		for(int i = 1;i < cnt;i++) g[black[i]][x] ^= 1;
		cnt--;
		dfs(x + 1);
	}

	void solve(int n , int m , int k , int p , std::vector<int> u , std::vector<int> v){
		nn = n;
		for(int i = 1;i <= n;i++) for(int j = i + 1;j <= n;j++) g[i][j] = 0;
		for(int i = 0;i < m;i++){
			if(u[i] < v[i]) g[u[i]][v[i]] = 1;
			else g[v[i]][u[i]] = 1;
		}
		cnt = 0; qwq = 0; dfs(1); report(qwq);
	}
}

void starmap(int n , int m , int k , int p , std::vector<int> u , std::vector<int> v){
	wa::solve(n , m , k , p , u , v);
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static