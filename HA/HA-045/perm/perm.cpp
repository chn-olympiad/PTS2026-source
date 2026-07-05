#include "perm.h"
#include<random>
#include<ctime>

int C;

void init(int c, int t) {
	C = c;
    return;
}

std::vector<int> perm(int n) {
	if(C == 9 || C == 10){
		std::vector<int> a(n);
		a[0] = 0;
		for(int i = 1;i < n;i ++){
			a[i] = -1;
		}
		int lst = 1, cnt = 0, lstpos = 0;
		for(int i = 1;i < n;i ++){
			int ask = query(0, i);
			if(ask != lst){
				a[i] = ++cnt;
				if(ask != cnt + 1){
					for(int j = lstpos + 1;j < i;j ++){
						if(ask == cnt + 1) break;
						if(a[j] == -1){
							a[j] = ++ cnt;
						}
					}
				}
				lstpos = i;
			}
			lst = ask;
		}
		for(int i = 1;i < n;i ++){
			if(a[i] == -1){
				a[i] = ++ cnt;
			}
		}
		return a;
	}
	else if(C == 1 || C == 2 || C == 3){
		std::vector<int> a(n);
		int lx, rx, cnt = 0; 
		for(int aim = 0;aim < n;aim ++){
			if(aim == 0){
				for(int i = 0;i < n;i ++){
					if(query(i, i) == 1){
						lx = i;
						rx = i;
						a[i] = 0;
						break;			
					}
				}
			}
			else{
				for(int i = rx + 1;i < n;i ++){
					int ask = query(lx, i);
					if(ask != cnt + 1){
						a[i] = ++cnt;
						rx = i;
						break;
					}
				}
				for(int i = 0;i < lx;i ++){
					int ask = query(i, lx);
					if(ask != cnt + 1){
						a[i] = ++cnt;
						lx = i;
						break;
					}
				}
			}
		}
		return a;
	}
	else{
		std::vector<int> pp(n);
		std::vector<int> a(n);
		srand(time(0));
		std::vector<int> mp[n];
		for(int i = 0;i < n;i ++){
			if(i == n - 1){
				int cnt = 500;
				while(cnt --){
					int l = rand() % (n - 1), r = n - 1;
					int ask = query(l, r);
					for(int i = 0;i < l;i ++){
						mp[i].push_back(ask);
					}
					for(int i = r + 1;i < n;i ++){
						mp[i].push_back(ask);
					}
				}
			}
			else if(i == 0){
				int cnt = 500;
				while(cnt --){
					int l = 0, r = rand() % (n - 1);
					int ask = query(l, r);
					for(int i = 0;i < l;i ++){
						mp[i].push_back(ask);
					}
					for(int i = r + 1;i < n;i ++){
						mp[i].push_back(ask);
					}
				}
			}
			else{
				int cnt = 500;
				while(cnt --){
					int l = i, r = rand() % (n - 1 - i) + i;
					int ask = query(l, r);
					for(int i = 0;i < l;i ++){
						mp[i].push_back(ask);
					}
					for(int i = r + 1;i < n;i ++){
						mp[i].push_back(ask);
					}
				}
				cnt = 500;
				while(cnt --){
					int l = rand() % i, r = i;
					int ask = query(l, r);
					for(int i = 0;i < l;i ++){
						mp[i].push_back(ask);
					}
					for(int i = r + 1;i < n;i ++){
						mp[i].push_back(ask);
					}
				}
			}
		}
		std::vector<int> vis(n);
		for(int i = 0;i < n;i ++){
			for(int j = 0;j < n;j ++){
				vis[j] = 0;
			}
			for(int x : mp[i]){
				vis[x] ++;
			}
			int maxx = 0, val = 0;
			for(int j = 0;j < n;j ++){
				if(pp[j]) continue;
				if(maxx < vis[j]){
					maxx = std::max(maxx, vis[j]);
					val = j;
				}
			}
			a[i] = val;
			pp[val] = 1;
		}
		return a;
	}
}

