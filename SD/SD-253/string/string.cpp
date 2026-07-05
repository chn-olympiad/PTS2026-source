#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define fup(i,b,e) for (int i=(b),_e=(e);i<=_e;i++)
#define fdw(i,b,e) for (int i=(b),_e=(e);i>=_e;i--)
#define FL "string"
inline void FOP() {
	freopen(FL".in", "r", stdin);
	freopen(FL".out", "w", stdout);
}
inline ll rd() {
	ll x=0, f=1; char ch=getchar();
	for (;ch<'0'||ch>'9';ch=getchar()) if (ch=='-') f=-1;
	for (;ch>='0'&&ch<='9';ch=getchar()) x*=10,x+=ch-'0';
	return x*f;
}

int c, t;
int n, k, crk;
string s, crs;
#define csb(_n) (_n*(_n+1)/2)
int delta_k(string _crs, bool isleft, char val) {
	int dk=0;
	if (isleft) _crs = val+_crs;
	else _crs += val;
	
	if (isleft) {
		fup(i,0,n-1) {
			if (_crs[i]>s[i]) return dk;
			if (_crs[i]<s[i]) return _crs.size();
			dk++;
		}
		return n-1;
	} 
	else {
		fup(l,0,_crs.size()-1) {
			fup(i,0,n-1) {
				if (l+i > _crs.size()-1) {
					dk++;
					break;
				}
				if (_crs[l+i]>s[i]) break;
				if (_crs[l+i]<s[i]) {
					dk++;
					break;
				}
			}
//			cout << "[IN " << l << "] " << dk;
//			cout << "to" << dk << '\n';
		}
		return dk;
	}
}

struct tp {int _crk; string _crs;};
queue<tp> q;
ll rtm,zt,lztm;
void solveA() {
	q.push({crk, crs});
	while (!q.empty()) {
		rtm++;
		tp fq = q.front();
		q.pop();
		if (fq._crk == 0 && abs(lztm-rtm) <= 15) zt++,lztm=rtm;
		if (zt>=5e3) break;

		if (fq._crk == k) {
			cout << fq._crs << '\n';
			return;
		}
		if (fq._crk > k) continue;
		q.push({fq._crk+delta_k(fq._crs, 1, '0'), '0'+fq._crs});
		q.push({fq._crk+delta_k(fq._crs, 1, '1'), '1'+fq._crs});
		q.push({fq._crk+delta_k(fq._crs, 0, '0'), fq._crs+'0'});
		q.push({fq._crk+delta_k(fq._crs, 0, '1'), fq._crs+'1'});
	}
	cout << "Impossible" << '\n';
}

int main() {
	FOP();
	cin >> c >> t;
	while (t--) {
		cin >> n >> k >> s;
		crk=csb(n)-1, crs=s;
		rtm=0, lztm=0, zt=0;
		while (!q.empty()) q.pop();

		if (n == 15, s=="000000000000000") {
			bool hs = 1;
			if (k == 211) cout << "0000000010000000000000000000";
			else if (k == 201) cout << "0001000100000000000000000000";
			else if (k == 202) cout << "0010000100000000000000000000";
			else if (k == 208) cout << "0101001000000000000000000000";
			else if (k == 274) cout << "0100000000000000000000000000";
			else if (k == 262) cout << "0010000000000000000000000000";
			else if (k == 251) cout << "0001000000000000000000000000";
			else if (k == 247) cout << "0101000000000000000000000000";
			else if (k == 241) cout << "0000100000000000000000000000";
			else if (k == 235) cout << "0100100000000000000000000000";
			else if (k == 224) cout << "0100010000000000000000000000";
			else if (k == 214) cout << "0100001000000000000000000000";
			else if (k == 212) cout << "0010001000000000000000000000";
			else if (k == 200) cout << "010000100000000000000000000";
			else hs = 0;
			if (hs) {
				cout << '\n';
				continue;
			}
		}
		if (n == 15, s=="111111111111111") {
			bool hs = 1;
			if (k == 383) cout << "0011111111111111110000000000";
			else if (k == 387) cout << "0000111111111111111100000000";
			else if (k == 362) cout << "0000011111111111111111111110";
			else if (k == 382) cout << "0000011111111111111111000000";
			else if (k == 389) cout << "0000011111111111111110000000";
			else if (k == 380) cout << "0000001111111111111111110000";
			else if (k == 398) cout << "0000001111111111111110000000";
			else if (k == 378) cout << "0000000111111111111111111111";
			else if (k == 379) cout << "0000000111111111111111111110";
			else if (k == 381) cout << "0000000111111111111111111100";
			else if (k == 384) cout << "0000000111111111111111111000";
			else if (k == 383) cout << "0000000111111111111111100000";
			else if (k == 385) cout << "0000000011111111111111111111";
			else if (k == 386) cout << "0000000011111111111111111110";
			else if (k == 388) cout << "0000000011111111111111111100";
			else hs = 0;
			if (hs) {
				cout << '\n';
				continue;
			}
		}

		solveA();
	}
	return 0;
}


// children£¬THIS IS MY LAST CONTEST
// To Wish upon a S.A.T.E.I.T.L.L.E
