#include"perm.h"
#include<iostream>
#include<cstdio>
using namespace std;
#define MAXN 30005

struct node { int l, r; } f[MAXN];
int C, p[MAXN], q[MAXN], g[MAXN];
vector<int> ans;
bool us[MAXN];

void init(int c, int t) {
    C = c;
	return;
}

int find(int x) { return g[x] == x ? x : g[x] = find(g[x]); }

std::vector<int> perm(int n) {
	ans.clear();
	for(int i = 0; i < n; i ++) 
		ans.push_back(-1), f[i].l = 0, f[i].r = n - 1;
	for(int i = 0; i < n; i ++) g[i] = i, us[i] = 0, p[i] = q[i] = 0;
	int res = 0; p[n - 1] = q[0] = n;
	for(int i = n - 2; i >= 0; i --) {
		p[i] = query(0, i);
		if(!p[i]) { res = i + 1; break; }
	}
	for(int i = 1; i <= res; i ++) q[i] = query(i, n - 1);
	for(int i = 1; i < n; i ++) if(p[i] != p[i - 1])
		ans[i] = p[i - 1], us[p[i - 1]] = 1;
	for(int i = n - 2; i >= 0; i --) if(q[i] != q[i + 1])
		ans[i] = q[i + 1], us[q[i + 1]] = 1;
	for(int i = 1; i < n; i ++) if(p[i] != p[i - 1]) 
		for(int j = p[i - 1] + 1; j < p[i]; j ++) f[j].r = min(f[j].r, i - 1);
	for(int i = n - 2; i >= 0; i --) if(q[i] != q[i + 1])
		for(int j = q[i + 1] + 1; j < q[i]; j ++) f[j].l = max(f[j].l, i);
	for(int i = n - 1; i >= 0; i --) if(ans[i] != -1) g[i] = find(g[i + 1]);
	for(int i = 0; i < n; i ++) if(!us[i]) {
		int x = find(g[f[i].l]);
		g[x] = find(g[x + 1]), ans[x] = i;
	}
    return ans;
}

/*
i5-14500 2.6GHz 16GB
"C:\Program Files (x86)\Dev-Cpp\MinGW64\bin\g++.exe" grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static
08:43 读了 T1 感觉没那么难，模了几个样例大概会做 AB 性质的 20pts
08:51 读完了所有题，So amazing。
09:20 不是，Windows 下怎么运行不了 g++ 
09:27 好了，用绝对路径调用就好了 
09:49 拿到了 9~12 目前得分 20+0+0=20pts 
10:23 想到了 O(n log n) 的做法，大概能拿到 25pts，先看 T2 再写 
11:15 O(n log n) 不太好写，又想了会，想到了个 O(2n) 的做法
11:28 拿到了 1~3 15pts;4~8 25*0.8=20pts;13~20 40*0.5=20pts
11:29 目前得分 75+[0,2]+0=[75,77]pts 
12:10 还是看 T1 吧，没招了，目前得分 75+[0,2]+[0,4]=[75,81]pts 
12:31 二分优化了询问次数，目前得分 88+[0,2]+[0,4]=[88,94]pts 
12:55 我唐了，不用二分，目前得分 93+[0,2]+[0,4]=[93,99]pts
13:13 切了！目前得分 100+[0,2]+[0,4]=[100,106]pts 
[8,16]+[15,30]+[12,22]+100+[0,2]+[0,4]=[135,174]pts
*/
