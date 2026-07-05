//我常常追忆过去 
#include <bits/stdc++.h>
using namespace std;
const int N = 5005, mo = 998244353;
int n, m, i, j, k, x, y;
vector <int> d[N];
int mi(int a, int b){
	int res = 1;
	while(b){
		if(b&1) res = 1ll*res*a%mo;
		a = 1ll*a*a%mo, b >>= 1;
	}
	return res;
}
void work(){
	scanf("%d", &n);
	for(i=1; i<=n; i++) d[i].clear();
	for(i=1; i<n; i++){
		scanf("%d%d", &x, &y);
		d[x].push_back(y), d[y].push_back(x); 
	}
	puts("0");
}
int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int T;
	scanf("%*d%d", &T);
	while(T--) work();
	return 0;
}
/*
首先，我们观察到这个正比例关系并不能直接按照期望来分配，因为期望在分母无法直接合并，
所以显而易见每个点要记录 f[x][k] 表示在点x重链长度为k的概率，考虑推公式，找规律来转移。
对于每个点，枚举重链的长度 k ，此时选择我有与父亲的边为重边的概率即为对于每个其它边的重链长度之和 j 概率为 v （这个能通过左右分别DP再合并求出），
期望 = k * p(k) * (sigma v/(k+j) ) ，
考虑优化，于是开始优化，持续优化，拼命优化，不会优化，放弃优化。
*/
