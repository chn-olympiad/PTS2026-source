#include<bits/stdc++.h>
#define lowbit(x) x & (-x)
#define fi first
#define se second
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int N = 305;
inline ll read(){
	ll x = 0, f = 1;
	char c = getchar();
	while(c < '0' || c > '9'){
		if(c == '-')
		  f = -1;
		c = getchar();
	}
	while(c >= '0' && c <= '9'){
		x = (x << 1) + (x << 3) + (c ^ 48);
		c = getchar();
	}
	return x * f;
}
inline void write(ll x){
	if(x < 0){
		putchar('-');
		x = -x;
	}
	if(x > 9)
	  write(x / 10);
	putchar(x % 10 + '0');
}
int c, T, n, k;
string s;
namespace Sub1{
	string ans;
	inline int check(int l, int r){
		for(int i = l; i <= r; ++i){
			if(i - l + 1 > n)
			  return 0; 
		    if(ans[i] < s[i - l])
		      return 1;
		    if(ans[i] > s[i - l])
		      return 0;
		}
//		cerr << r - l + 1 << ' ' << n << '\n';
		if(r - l + 1 == n)
		  return -1;
		return 1;
	}
	inline void solve(){
		for(int len = n + 1; len <= 15; ++len){
			for(int S = 0; S < (1 << len); ++S){
//				int len = 2, S = 1;
				ans = "";
				for(int i = 1; i <= len; ++i){
					if((S >> (i - 1)) & 1)
					  ans += "1";
					else
					  ans += "0";
				} 
//				cerr << ans <<'\n';
				bool flag = 0;
				int sum = 0;
				for(int i = 0; i + n - 1 < len; ++i){
				    if(check(i, i + n - 1) == -1){
				    	flag = 1;
				    	break;
					}
				}
//				cerr << check(0, 0) << '\n';
				if(!flag)
				  continue;
				for(int l = 0; l < len; ++l){
				    for(int r = l; r < len; ++r){
				    	if(check(l, r) == 1)
					      ++sum;
					    if(sum > k)
					      break;
					}
					if(sum > k)
					  break;
				}
//				cerr << sum << '\n';
				if(sum == k && flag){
					printf("%s\n", ans.c_str());
					return ;
				}
			}
		}
		puts("Impossible");
	}
}
namespace Sub2{
	inline int getnum(int k, bool f = 0){
		int sum = 0;
		while(k){
			if(f)
			  putchar('1');
			++sum;
			int now = 1;
			while(k >= now && now < n - 1){
				if(f)
				  putchar('0');
				++sum;
				k -= now;
				++now;
			}
		}
		return sum;
	}
	inline void solve(){
		if(n == 1){
			puts("Impossible");
			return ;
		}
		int sum = (n * (n + 1) >> 1) - 1;
		if(k < sum){
			puts("Impossible");
			return ;
		}
		k -= sum;
		for(int i = 1; i <= n; ++i)
		  putchar('0');
		int mn = 1e9, id = -1;
		for(int x = 0; x * (n - 1) <= k; ++x){
			int now = x + getnum(k - x * (n - 1));
			if(now < mn){
				mn = now;
				id = x;
			}
		}
//		cerr << id << ' ' <rr< mn << ' ' << k - id * (n - 1) << ' ' << getnum(1955) << '\n';
		for(int i = 1; i <= id; ++i)
		  putchar('0');
		getnum(k - id * (n - 1), 1);
		putchar('\n');
	}
}
namespace Sub3{
	inline void solve(){
		int sum = (n * (n + 1) >> 1) - 1;
		if(k < sum){
			puts("Impossible");
			return ;
		}
		k -= sum;
		int mn = 1e9, idl = -1, idr = -1, idmid = -1;
		for(int mid = n; mid <= n * 2; ++mid){
			for(int l = 0; l <= 200; ++l){
				if(l + mid > mn)
				  break;
				for(int r = 0; r <= 200; ++r){
					int now = l * r + ((l * (l + 1) + r * (r + 1)) >> 1) + r * (mid - 1) + l * mid;
//					cerr << now << ' ' << get(max(0, mid - r), mid - 1) << '\n'; 
					if(now == k && l + r + mid < mn){
						mn = l + r + mid;
						idl = l, idr = r, idmid = mid;	
					}
				}
			}			
		}
		if(mn == 1e9){
			puts("Impossible");
			return ;			
		}
//		cerr << mn << ' ' << idl << ' ' << idmid << ' ' << idr << '\n';
		for(int i = 1; i <= idl; ++i)
		  putchar('0');
		for(int i = 1; i <= idmid; ++i)
		  putchar('1');
		for(int i = 1; i <= idr; ++i)
		  putchar('0');
		putchar('\n');
	}
}
namespace Sub4{
	int l1 = 0, l2 = 0;
	inline int getnum(int k, bool f = 0){
		vector<char> V;
		int sum = 0;
		while(k){
			if(f)
			  V.push_back('1');
			++sum;
			int now = 1;
			while(k >= now && now < l1){
				if(f)
				  V.push_back('0');
				++sum;
				k -= now;
				++now;
			}
		}
		if(f){
			reverse(V.begin(), V.end());
			for(auto v : V)
			  putchar(v);
		}
		return sum;
	}
	inline void solve(){
		l1 = l2 = 0;
		for(int i = 0; i < n; ++i)
		  l1 += (s[i] == '0'), l2 += (s[i] == '1');
		if(!l1){
			Sub3::solve();
			return ;
		}
		if(!l2){
			Sub2::solve();
			return ;
		}
		int sum = (l1 * (l1 + 1) >> 1) + l2 - 1;
		if(k < sum){
			puts("Impossible");
			return ;
		}
//		cerr << sum << '\n';
		k -= sum;
//		cerr << k << '\n';
		int mn = 1e9, idl = -1, idlen = -1, idS = -1, otherneed = -1;
		for(int c0 = 0; c0 <= 200; ++c0){
			int sum = (c0 * (c0 + 1) >> 1) + c0 * n;
//			cerr << sum << '\n';
			if(sum > k)
			  break;
			if(sum == k && c0 < mn){
				mn = c0, idl = c0, idS = 0, idlen = 0;
				otherneed = -1;
				continue;
			}
			for(int len = 1; len <= 10; ++len){
				int ssum = sum + len * c0;
				if(ssum > k)
				  break;
				for(int S = 0; S < (1 << len); ++S){
					int num = 0, h = ssum;
					for(int i = 0; i < len; ++i){
						if((S >> i) & 1)
						  num = 0;
						else
						  h += num + 1, ++num;
					}
					if(h == k && c0 + len < mn){
						mn = c0 + len;
						idl = c0, idS = S, idlen = len;
						otherneed = -1;
					}
					if(l1 > 1 && h < k && c0 + len + getnum(k - h) < mn){
						mn = c0 + len + getnum(k - h);
						idl = c0, idS = S, idlen = len, otherneed = k - h;
					}
				}	
			}
		}
//		cerr << mn << ' ' << idl << ' ' << idS << ' ' << idlen << '\n';
		if(otherneed != -1)
		  getnum(otherneed, 1);
		for(int i = 1; i <= idl; ++i)
		  putchar('0');
		printf("%s", s.c_str());
		for(int i = 0; i < idlen; ++i)
		  putchar(((idS >> i) & 1) + '0');
		putchar('\n');
	}
}
namespace Sub{
	int l1 = 0, l2 = 0;
	inline int getnum(int k, bool f = 0){
		vector<char> V;
		int sum = 0;
		while(k){
			if(f)
			  V.push_back('1');
			++sum;
			int now = 1;
			while(k >= now && now < l1){
				if(f)
				  V.push_back('0');
				++sum;
				k -= now;
				++now;
			}
		}
		if(f){
			reverse(V.begin(), V.end());
			for(auto v : V)
			  putchar(v);
		}
		return sum;
	}
	inline int check(int l, int r){
		for(int i = l; i <= r; ++i){
			if(i - l + 1 > n)
			  return 0;
		    if(s[i] < s[i - l])
		      return 1;
		    if(s[i] > s[i - l])
		      return 0;
		}
		if(r - l + 1 == n)
		  return -1;
		return 1;
	}
	inline void solve(){
		l1 = l2 = 0;
		for(int i = 0; i < n; ++i)
		  l1 += (s[i] == '0'), l2 += (s[i] == '1');
		if(!l1){
			Sub3::solve();
			return ;
		}
		if(!l2){
			Sub2::solve();
			return ;
		}
		int sum = 0;
		for(int l = 0; l < n; ++l)
		  for(int r = l; r < n; ++r)
			if(check(l, r) == 1)
			  ++sum;
		for(int i = 0; i < n; ++i){
			if(s[i] == '1')
			  break;
			++l1;
		}
//		cerr << sum << '\n'; 
		if(k < sum){
			puts("Impossible");
			return ;
		}
//		cerr << sum << '\n';
		k -= sum;
//		cerr << k << '\n';
		int mn = 1e9, idl = -1, idlen = -1, idS = -1, otherneed = -1;
		for(int c0 = 0; c0 <= 200; ++c0){
			int sum = (c0 * (c0 + 1) >> 1) + c0 * n;
//			cerr << sum << '\n';
			if(sum > k)
			  break;
			if(sum == k && c0 < mn){
				mn = c0, idl = c0, idS = 0, idlen = 0;
				otherneed = -1;
				continue;
			}
			for(int len = 1; len <= 10; ++len){
				int ssum = sum + len * c0;
				if(ssum > k)
				  break;
				for(int S = 0; S < (1 << len); ++S){
					int num = 0, h = ssum;
					for(int i = 0; i < len; ++i){
						if((S >> i) & 1)
						  num = 0;
						else
						  h += num + 1, ++num;
					}
					if(h == k && c0 + len < mn){
						mn = c0 + len;
						idl = c0, idS = S, idlen = len;
						otherneed = -1;
					}
					if(l1 > 1 && h < k && c0 + len + getnum(k - h) < mn){
						mn = c0 + len + getnum(k - h);
						idl = c0, idS = S, idlen = len, otherneed = k - h;
					}
				}	
			}
		}
//		cerr << mn << ' ' << idl << ' ' << idS << ' ' << idlen << '\n';
		if(otherneed != -1)
		  getnum(otherneed, 1);
		for(int i = 1; i <= idl; ++i)
		  putchar('0');
		printf("%s", s.c_str());
		for(int i = 0; i < idlen; ++i)
		  putchar(((idS >> i) & 1) + '0');
		putchar('\n');
	}
}
inline void solve(){
	n = read(), k = read();
	cin >> s;
	if(c <= 3)
	  Sub1::solve();
	else if(c <= 6)
	  Sub2::solve();
	else if(c <= 9)
	  Sub3::solve();
	else if(c <= 12)
	  Sub4::solve(); 
	else
	  Sub::solve();
}
int main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
//	string s = " 12345";
//	cerr << ((string)"10" < (string)"101") << '\n';
	c = read(), T = read();
	while(T--)
	  solve();
	return 0;
}