#include<bits/stdc++.h>
#define endl '\n'
using namespace std;
const int N = 505,M = 85,K = 2005;
int c,qwq,n,k,siz,len;
bitset<K> dp1[2][N],dp2[M][M];
string s;
int calc_1(int l,int r){
	return (l + r) * (r - l + 1) / 2;
}
int calc_2(int n,int s){
	return max(0,n - s) * s + calc_1(1,n + 1 - max(1,n + 1 - s));
}
void output(int t,int n,int k){
	if(calc_2(n,siz - 1) == k){
		for(int i = 1;i <= n;i++)cout << 0;
		return;
	}
	for(int t2 = 0;t2 <= 1;t2++){
		for(int i = 1;i < n && calc_2(i,siz - 1) <= k;i++){
			if((t2 | (i >= siz)) == t && dp1[t2][n - i - 1][k - calc_2(i,siz - 1)]){
				output(t2,n - i - 1,k - calc_2(i,siz - 1));
				cout << 1;
				for(int j = 1;j <= i;j++)cout << 0;
				return;
			}
		}
	}
}
void solve2(){
	if(n * (n + 1) / 2 - 1 > k){
		cout << "Impossible\n";
		return;
	}
	for(int i = 1;i <= 500;i++)dp1[0][i].reset(),dp1[1][i].reset();
	dp1[0][0][0] = 1;
	siz = s.size(),len = 0;
	for(int i = 1;i <= 500;i++){
		if(calc_2(i,siz - 1) <= k)dp1[(i >= siz)][i][calc_2(i,siz - 1)] = true; 
		for(int j = 1;j < i && calc_2(j,siz - 1) <= k;j++){
			for(int t = 0;t <= 1;t++){
				dp1[t | (j >= siz)][i] |= (dp1[t][i - j - 1] << calc_2(j,siz - 1));
			}
		}
		if(dp1[1][i][k]){
			len = i;
			break;
		}
	}
	output(1,len,k);
	cout << endl;
}
bool chk(string s1,string s2){
	for(int i = 0;i < s1.size() && i < s2.size();i++){
		if(s1[i] != s2[i])return s1[i] < s2[i];
	}
	return s1.size() < s2.size();
}
bool check(string s2){
	if(s2.find(s) == s2.npos)return false;
	siz = s2.size();
	int sum = 0;
	for(int i = 0;i < siz;i++){
		for(int j = 1;i + j <= siz;j++){
			sum += chk(s2.substr(i,j),s);
//			if(s2.size() <= 5)cout << s2.substr(i,j) << " " << s << " " << chk(s2.substr(i,j),s) << endl;
		}
	}
//	if(s2.size() <= 5)cout << s2 << " " << sum << endl;
	return sum == k;
}
void solve1(){
	for(int len = 1;len <= 15;len++){
		for(int S = 0;S < (1 << len) - 1;S++){
			string s2 = "";
			for(int i = 0;i < len;i++){
				if(S & (1 << i))s2 += '1';
				else s2 += '0';
			}
			if(check(s2)){
				cout << s2 << endl;
				return;
			}
		}
	}
	cout << "Impossible\n";
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin >> c >> qwq;
	while(qwq--){
		cin >> n >> k >> s;
		if(c >= 1 && c <= 3)solve1();
		if(c >= 4 && c <= 6)solve2();
	}
}
