#include <bits/stdc++.h>
using namespace std;
#define F(i,a,b) for(int i=a; i<=b; ++i)
#define F_(i,a,b) for(int i=a; i>=b; --i)
#define pb push_back
#define pii pair<int,int>
#define fr first
#define sc second
typedef long long ll;
typedef unsigned long long ull;
const int N = 2e5+10;
const ll Mod = 998244353;
// zeGod
int testid,T;
int n,m,ar[N],br[N];
void move(deque<int> &a,int op){
	if (op == 1){
		int x = a.front(); a.pop_front();
		int y = a.front(); a.pop_front();
		a.push_back(x^y);
	} else {
		int x = a.back(); a.pop_back();
		int y = a.back(); a.pop_back();
		a.push_front(x^y);
	}
}
void baoli(){
	F(S,0,(1<<(n-m))-1){
		deque<int> tmp;
		F(i,1,n) tmp.pb(ar[i]);
		F(i,1,n-m){
			if (S&(1<<(i-1))) move(tmp,1);
			else move(tmp,2);
		}
		int now = 0, fg = 0;
		for (auto x:tmp){
			++now;
			if (x != br[now]) fg = 1; 
		}
		if (!fg){
			cout << "Yes\n";
			F(i,1,n-m) cout << ((S&(1<<(i-1)))?1:2) << " ";
			cout << "\n";
			return ;
		}
	}
	cout << "No\n";
}
void solveA(){
	int sum = 0;
	F(i,1,n) sum ^= ar[i];
	if (sum == br[1]){
		cout << "Yes\n";
		F(i,1,n) cout << "1 ";
		cout << "\n";
	} else {
		cout << "No\n";
	}
}
void solveB(){
	
}
void work(){
	cin >> n >> m;
	F(i,1,n) cin >> ar[i];
	F(i,1,m) cin >> br[i];
	if (n <= 16) baoli();
	else if (m == 1) solveA();
	else solveB();
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	ios::sync_with_stdio(false); cin.tie(0); cout.tie(0);
	cin >> testid >> T;
	while (T--) work();
	return 0;
} 
/*
0 5
2 2
1 2
1 2
3 2
3 4 2
6 3
5 3
2 3 4 5 6
6 1 1
6 1
1 2 3 4 5 6
0
7 2
3 3 5 6 1 2 8
11 3

*/
