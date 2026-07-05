#include <bits/stdc++.h>
using namespace std;
const int N = 210;
int rd(){
	int s = 0;char c = getchar();int f = 1;
	for(; c < '0' || c > '9'; c = getchar())(c == '-') && (f = -1);
	for(; c >= '0' && c <= '9'; c = getchar())s = (s << 1) + (s << 3) + (c ^ 48);
	return s * f;
}
int n,k,mcnt;
string s,t,q;
string mk(int x,int len){
	string p = "";
	for(int i = 0; i < len; i++){
		if((x >> i) & 1)p += "1";
		else p += "0";
	}
	return p;
}
bool check(int x,int y){
	mcnt = 1e9;
	int cnt = 0,len = x + y + n;
	for(int i = 0; i < (1 << x); i++){
		for(int j = 0; j < (1 << y); j++){
			t = "";
			t += mk(i,x),t += s,t += mk(j,y);
			//cout << x << " " << y << " " << i << " " << j << " " << t << endl;
			for(int px = 0; px < len; px++){
				for(int py = px; py < len; py++){
					q = t.substr(px,py - px + 1);
					//if(len <= 2)cout << "+" << py - px + 1 << endl;
					if(q >= s){
						cnt += len - 1 - py + 1;
						break;
					}
				}
			}
			cnt = len * (len - 1) / 2 + len - cnt;
			//if(x + y + n <= 5)cout << t << " " << cnt << endl;
			if(cnt == k){
				cout << t << endl;
				return true;
			}
			mcnt = min(mcnt,cnt);
		}
	}
	return false;
}
void solveA(){
	n = rd(),k = rd();
	cin >> s;
	for(int i = 0; i + n - 1 <= 15; i++){
		for(int j = 0; j <= i; j++){
			//cout << i << " * " << j << endl;
			if(check(j,i - j))return;
		}
		//if(mcnt > k)break;
		//cout << i << " " << mcnt << endl;
	}
	printf("Impossible\n");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c = rd(),t = rd();
	while(t--){
		//mInit();
		if(c <= 3)solveA();
		else printf("Impossible\n");
		//else if(c <= 6)solveB();
		//else if(c <= 9)solveC();
	}
	return 0;
}
