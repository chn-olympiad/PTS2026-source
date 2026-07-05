#include <bits/stdc++.h>
using namespace std;
const int N = 1e5;
int a[N], b[N], d[N], n, m;
int read(){
	int s = 0, f = 1; char ch = getchar();
	while(!isdigit(ch)){
		if(ch == '-') f = -1;
		ch = getchar();
	}
	while(isdigit(ch)){
		s = s * 10 + ch - '0';
		ch = getchar();
	}
	return s * f;
}

string change(int a, int n, int m){
	string xim = "";
	while(a){
		char xx = a % 2 + '0';
		if(xx == '1') xx = '2';
		else xx = '1';
		xim = xx + xim;
		a /= 2;
	}
	while(xim.size() < (n - m)){
		xim = '1' + xim;
	}
	return xim;
}

int er(int n){
	long long ans = 1;
	while(n--){
		ans *= 2;
	}
	return ans;
}

int main()
{
	freopen("night.in", "r", stdin);
	freopen("night.out", "w", stdout);
	int c = read(), t = read();
	while(t--){
		n = read(), m = read();
		for(int i = 1; i <= n; i++)
			a[i] = read();
		for(int i = 1; i <= m; i++)
			b[i] = read();
			
		int zpd = 1;	
		if(n == m){
			for(int i = 1; i <= n; i++)
				if(a[i] != b[i]) zpd = 0;
		}
		else zpd = 0;
		int sum = 0;
		if(zpd == 1) {
			cout << "Yes" << '\n' << '\n';
			sum = 1;
		}
		else {
			for(int i = 1; i <= er(n-m); i++){
				string ss = change(i-1, n, m);
				int dl = 60, dr = n + 59;
				memset(d, 0, sizeof d);
				for(int j = 60; j <= n + 59; j++)
					d[j] = a[j-59];
				
				for(int j = 0; j < ss.size(); j++){
					int zz = ss[j] - '0';
					if(zz == 1){
						
						dl += 2, dr += 1;
						d[dr] = (d[dl-1] ^ d[dl-2]);
					}
					else {
						dl -= 1, dr -= 2;
						d[dl] = (d[dr+1] ^ d[dr+2]);
					}
				}
				int pd = 1;
				for(int j = dl; j <= dr; j++){
					if(d[j] != b[j - dl + 1]) pd = 0;
				}
				if(pd == 1){
					cout << "Yes" << '\n';
					for(int t = 0; t < ss.size(); t++)
						cout << ss[t] << ' ';
					cout << '\n';
					sum = 1; break;
				}
			}
		}
		if(sum == 0) cout << "No" << '\n';
	}
	return 0;
}
