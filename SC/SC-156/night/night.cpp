#include<bits/stdc++.h>
//#define int long long
using namespace std;
const int N = 520;
int c,t,n,m,a[N],b[N],p[N];
bool flag;
inline bool check(){
	list<int>person;
	for(int i = 1;i <= n;++i) person.emplace_back(a[i]);
	for(int i = 1;i <= n-m;++i){
		if(p[i] == 1){
			int A = person.front();person.pop_front();
			int B = person.front();person.pop_front();
			person.emplace_back(A ^ B);
		}else{
			int A = person.back();person.pop_back();
			int B = person.back();person.pop_back();
			person.emplace_front(A ^ B);
		}
	}int pos = 1;
	while(pos <= m){
		int A = person.front();person.pop_front();
		if(A != b[pos]) return 0;
		++pos;
	}return 1;
}inline void solve(int step){
	if(flag) return;
	if(step > n - m){
		if(check()){
			cout << "Yes\n";
			for(int i = 1;i <= n - m;++i) cout << p[i] << " ";
			cout << "\n";
			flag = 1;
		}return;
	}p[step] = 1;solve(step+1);
	p[step] = 2;solve(step+1);
}
signed main(){
	freopen("night.in","r",stdin);freopen("night.out","w",stdout);
	ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin >> c >> t;
	while(t--){
		cin >> n >> m;
		int sum1 = 0,sum2 = 0;
		for(int i = 1;i <= n;++i) cin >> a[i],sum1 ^= a[i];
		for(int i = 1;i <= m;++i) cin >> b[i],sum2 ^= b[i];
		if(sum1 != sum2){
			cout << "No\n";
			continue;
		}if(m == 1){
			cout << "Yes\n";
			for(int i = 1;i <= n - m;++i) cout << "1 ";
			cout << "\n";
			continue;
		}if(1 <= c && c <= 2){
			flag = 0;
			solve(1);
			if(!flag) cout << "No\n";
		}
	}
	return 0;
}