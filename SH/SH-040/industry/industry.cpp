#include<iostream>
#include<fstream>
#include<vector>
#include<algorithm>
std::ifstream fin("industry.in");
std::ofstream fout("industry.out");

const int maxn = 200005;
std::vector<int> e[maxn]; int f[maxn], dep[maxn], mxdep[maxn];
int a[4005][4005]; 
std::vector<int> which[maxn], my[maxn], va[maxn];

void dfs(int x) {
    dep[x] = dep[f[x]]+1; mxdep[x] = dep[x];
    for (int v : e[x]) {
        if (v != f[x]){
            f[v] = x;
            dfs(v); mxdep[x] = std::max(mxdep[x], mxdep[v]);
        }
    }
}

bool cmp(int x, int y) {
    int i = 0;
    while (i < my[x].size() && i < my[y].size()) {
        if (my[x][i] < my[y][i]) return true;
        if (my[x][i] > my[y][i]) return false;
        i++;
    }
    return my[x].size() < my[y].size();
}

bool same(int x, int y) {
    int i = 0;
    while (i < my[x].size() && i < my[y].size()) {
        if (my[x][i] < my[y][i]) return false;
        if (my[x][i] > my[y][i]) return false;
        i++;
    }
    return my[x].size() == my[y].size();
}

void sol1(int m) {
	for (int i = 1; i <= m; ++i) {
		int s, t, ox, oy, r;
        fin >> s >> t >> ox >> oy >> r;
        if (oy == 1 || t == s) {
			fout << 1 <<"\n";
		}
		else fout << 0 <<"\n";
	}
}

int main() {
    int c; fin >> c;
    int n; fin >> n;
    for (int i = 1; i < n; ++i) {
        int x, y; fin >> x >> y; e[x].push_back(y); e[y].push_back(x);
    }
    int m; fin >> m;
    if (c == 2) {
		sol1(m); return 0;
	}
    for (int i = 1; i <= n; ++i) {
        f[i] = 0;
        dfs(i);
        for (int j = 0; j <= n; ++j) {
            which[j].clear(); my[j].clear(); va[j].clear();
        }
        for (int j = 1; j <= n; ++j) {
            which[mxdep[j] - dep[j]+1].push_back(j);
            if (mxdep[j] == dep[j]) va[0].push_back(j);
        }
        int top = 0;
        for (int j = 2; j <= n; ++j) {
            std::vector<std::pair<int, int> > tem;
            for (int v  :which[j-1]) {
                tem.push_back({a[i][v], v});
            }
            std::sort(tem.begin(), tem.end());
            for (int k = (int)tem.size()-1; k >= 0; --k) {
                std::pair<int, int> v = tem[k];
                my[f[v.second]].push_back(v.first);
            }
            std::sort(which[j].begin(), which[j].end(), cmp);
            for (int k = 0; k <  which[j].size(); ++k) {
                int v = which[j][k], lt = which[j][std::max(0, k-1)];
                if (k == 0) va[++top].push_back(v), a[i][v] = top;
                else if (same(v, lt)) va[top].push_back(v), a[i][v] = top;
                else va[++top].push_back(v), a[i][v] = top;
            }
        }
        int nw = 0, real = 0;
        for (int j = n; j >= 0; --j) {
            nw = real+1;
            for (auto v : va[j]) {
                real++;
                a[i][v] = nw;
            }
        }
    }
    for (int i = 1; i <= m; ++i) {
        int s, t, ox, oy, r;
        fin >> s >> t >> ox >> oy >> r;
        if (ox == 0 && oy == 0) {
            if (a[s][t] <= r) fout << 1 <<"\n";
            else fout << 0 <<"\n";
        }
    }
}
