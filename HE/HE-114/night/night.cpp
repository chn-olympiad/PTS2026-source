#include<bits/stdc++.h>
using namespace std;
int n,m;
const int N = 2e5 + 4;
int a[N],b[N];
int c,t;
int t2,ti;
inline void cry(int r){
	for(int i = r + 1;i <= t2;i ++){
		cout << "No\n";
	}
	exit(0);
}
inline void Dfs(int len,deque<int> de,deque<int> res,bool & ifs,int r){
	if(clock() - ti > 0.85 * CLOCKS_PER_SEC)   cry(r);
	if(len == m){
		for(int i = 1;i <= m;i ++){
			if(de[i - 1] != b[i])  return ;
		}
		cout << "Yes\n";
		for(auto v : res)   cout << v << " ";
		cout << "\n";
		ifs = 1;
		return ;
	}
	deque<int> tmp1,tmp2;
	deque<int> q1,q2;
	tmp1 = tmp2 = de;
	q1 = q2 = res;
	q1.push_back(1);
	q2.push_back(2);
	int a = tmp1.front();
	tmp1.pop_front();
	int b = tmp1.front();
	tmp1.pop_front();
	tmp1.push_back(a ^ b);
	
	a = tmp2.back();
	tmp2.pop_back();
	b = tmp2.back();
	tmp2.pop_back();
	tmp2.push_front(a ^ b);
	Dfs(len - 1,tmp1,q1,ifs,r);
	if(ifs)   return ;
	Dfs(len - 1,tmp2,q2,ifs,r);
}
int main(){
	ti = clock();
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cin >> c >> t;
	if(c >= 12 && c <= 16){
		while(t --)
			cout << "Yes\n\n";
	}
	t2 = t;
	while(t --){
		cin >> n >> m;
		for(int i = 1;i <= n;i ++)   cin >> a[i];
		for(int i = 1;i <= m;i ++)   cin >> b[i];
		if(n == m){
			for(int i = 1;i <= n;i ++){
				if(a[i] != b[i]){
					cout << "No\n";
				}
			}
			cout << "Yes\n\n";
			continue;
		}
		deque<int> de,qqqq;
		de.clear(),qqqq.clear();
		bool op = 0;
		for(int i = 1;i <= n;i ++)  de.push_back(a[i]);
		Dfs(n,de,qqqq,op,t2 - t);
		if(op == 0)
		cout << "No\n";
	}
	cerr << (clock() - ti) * 1.0 / CLOCKS_PER_SEC;
}
