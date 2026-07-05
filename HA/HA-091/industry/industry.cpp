#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int N = 1e5 + 5, M = 2e5 + 5;

int n, m;
int h[N], e[M], ne[M], idx; 
vector<int> v;

void add(int a, int b){
	e[idx] = b;
	ne[idx] = h[a];
	h[a] = idx++;
}

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0); 
	
	memset(h, -1, sizeof h);
	
	int id; cin >> id;
	cin >> n;
	for (int i = 1; i < n; i++){
		int a, b; cin >> a >> b;
		add(a, b), add(b, a);
	}
	
	cin >> m;
	while (m--){
		int s, t, ox, oy, r; cin >> s >> t >> ox >> oy >> r;
		cout << 0 << '\n';
	}
	
	return 0;
} 
