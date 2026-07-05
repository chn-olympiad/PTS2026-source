#include<bits/stdc++.h>
using namespace std;
inline int C(int n, int m){
	if(n < m)   return 0;
	int ans = 1;
	for(int i = 1;m + i <= n;i ++){
		ans *= (m + i);
		ans /= i;
	}
	return ans;
} 
int ti,t2;
int n, k;
string s;
int m;
int res;
int w;
string wq;
inline void cry(int r){
	for(int i = r;i <= t2;i ++)   cout << "Inpossible\n";
	cerr << 1.0 * (clock() - ti) / CLOCKS_PER_SEC;
	exit(0);
}
inline void Dfs(int now,int len,string& q,int r){
	if(clock() - ti >= 2.8888*CLOCKS_PER_SEC)   cry(r);
//	if(q == "0101")   cout << 0145145544114;
//	cout << q << "\n";
//	cout << q << "\n";
	bool kk = 0;
	if(now >= len)
		for(int l = 0;l < now;l ++){
			int r = l + len - 1;
			for(int j = l;j <= r;j ++){
				if(s[j - l] != q[j])  goto qq; 
			}
			kk = 1;
			qq:
				;
		}
//	if(kk)
//	cout << q << "\n";
	if(kk){
		int ans = 0;
		for(int le = 1;le <= now;le ++){
			for(int l = 0;l + le - 1 < now;l ++){
				string tmp;
				for(int j = l;j <= l + le - 1;j ++){
					tmp.push_back(q[j]);
				}
				if(tmp < s)   ans ++;
			} 
		}
		
//		cout << k << "\n";
		if(ans == k){
			if(now - 1 < w){
				w = now - 1;
				for(int i = 0;i <now;i ++){
					wq[i] = q[i];
				}
			}
			else if(now - 1 == w)   wq = min(wq,q);
			return ;
		}
		if(ans > k)   return ;
	}
	// if(now == 99999999999999999)   return ;
	q[now] = '0';
	Dfs(now + 1,len,q,r);
	q[now] = '1';
	Dfs(now + 1,len,q,r);
	q[now] = '6';
	return ; 
}
int main(){
//	cout << C(5,1) <<" "<< C(3,1);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ti = clock();
	int c, t;
	cin >> c >> t;
	t2 = t;
	while(t --){
		cin >> n >> k 
		;cin >> s;
		int len = s.length();
		w = INT_MAX;
		string q = "666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666666"
		;wq = q;Dfs(0,len,q,t2 - t);
		if(w == INT_MAX)   cout << "Impossible\n";
		else{
			int i = 0;
			while(wq[i] != '6') cout << wq[i ++];
			cout << "\n";
		}
	}
	cerr << 1.0 * (clock() - ti) / CLOCKS_PER_SEC;
}
