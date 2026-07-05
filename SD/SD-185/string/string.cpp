#include <bits/stdc++.h>
#define FAST ios::sync_with_stdio(0);cin.tie(0);cout.tie(0)
using namespace std;
/*
by qqqaaazzz

4 20
1100

out 001100 

倒着 dp



对于 1100 
如果出现了 0 就加上 i
如果出现了 10 就加上 i-1
如果出现了 1 就加 1
11 加 2
110 加 3 
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
int n,k;
char s[500010];
struct Node{
	int s[2];
	int fail;
	pair<int,int> cnt;
};
Node t[500010];
int idx;

int insert(string qaq,pair<int,int> bonus,int op){
	if(op) reverse(qaq.begin(),qaq.end());
	int cur = 0;
	for (auto i : qaq){
		if(t[cur].s[i-'0']==0) t[cur].s[i-'0'] = ++idx;
		cur = t[cur].s[i-'0'];
	}
	t[cur].cnt.first += bonus.first;
	t[cur].cnt.second += bonus.second;
	return cur;
}
bitset<3005> F[2005][410][2];

void build(){
	queue<int> q;
	for (int i=0;i<2;i++){
		if(t[0].s[i]!=0){
			q.push(t[0].s[i]);
			t[t[0].s[i]].fail = 0;
		}
	}
	while(!q.empty()){
		int f = q.front();
		q.pop();
		t[f].cnt.first += t[t[f].fail].cnt.first;
		t[f].cnt.second += t[t[f].fail].cnt.second;
		for (int i=0;i<2;i++){
			if(t[f].s[i]!=0){
				t[t[f].s[i]].fail = t[t[f].fail].s[i];
				q.push(t[f].s[i]);
			}
			else t[f].s[i] = t[t[f].fail].s[i];
		}
	}
}
void print(int A,int B,int C,int D,int must,int key){
//	cout << A << " " << B << " " << C << " " << D << " " << must << " " << key << "*\n";
	if(A==0) return;
	
	int i = A-1;
	
	for (int cur=0;cur<=idx;cur++){
		for (int ch=0;ch<2;ch++){
			
			int nxt = t[cur].s[ch];
			int have = t[nxt].cnt.first*(key-i)+t[nxt].cnt.second;
			if(have>k) continue;
			
			if(i+1==A&&B==nxt&&C==1&&D-have>=0&&F[i][cur][1][D-have]){
				print(i,cur,1,D-have,must,key);
				cout << ch;
				return;
			}
			if(i+1==A&&B==nxt&&C==(nxt==must)&&D-have>=0&&F[i][cur][0][D-have]){
				print(i,cur,0,D-have,must,key);
				cout << ch;
				return;
			}
//			F[i+1][nxt][1] |= (F[i][cur][1]<<have);
//			F[i+1][nxt][(nxt==must)] |= (F[i][cur][0]<<have);
		}
	}
}

bool find(int key){
	for (int i=0;i<=idx;i++){
		t[i].s[0] = t[i].s[1] = 0;
		t[i].fail = 0;
		t[i].cnt = {0,0};
	}
	idx = 0;
	
	string st;
	bool is = 0;
	for (int i=1;i<=n;i++){
		if(s[i]=='1'){
			is = 1;
			string z = st+'0';
			insert(z,{1,0},0);
		}
		st += s[i];
		if(i!=n) insert(st,{0,1},0);
	}
	int must = insert(st,{0,0},0);//还必须放进去
	
	build();
	
	for (int j=0;j<=idx;j++){
		F[0][j][0].reset();
		F[0][j][1].reset();
	}
	
	F[0][0][0] = 1;
	for (int i=0;i<=key;i++){
		for (int j=0;j<=idx;j++){
			F[i+1][j][0].reset();
			F[i+1][j][1].reset();
		}
		for (int cur=0;cur<=idx;cur++){
			for (int ch=0;ch<2;ch++){
				int nxt = t[cur].s[ch];
				int have = t[nxt].cnt.first*(key-i)+t[nxt].cnt.second;
				if(have>k) continue;
				F[i+1][nxt][1] |= (F[i][cur][1]<<have);
				F[i+1][nxt][(nxt==must)] |= (F[i][cur][0]<<have);
			}
		}
	}
	
	for (int i=0;i<=idx;i++){
		if(F[key][i][1][k]){
			print(key,i,1,k,must,key);
			cout << "\n";
			return 1;
		}
	}
	return 0;
}

void solvesin(){
	for (int i=0;i<=idx;i++){
		t[i].s[0] = t[i].s[1] = 0;
		t[i].fail = 0;
		t[i].cnt = {0,0};
	}
	idx = 0;
	
	string st;
	bool is = 0;
	for (int i=1;i<=n;i++){
		if(s[i]=='1'){
			is = 1;
			string z = st+'0';
			insert(z,{1,0},0);
		}
		st += s[i];
		if(i!=n) insert(st,{0,1},0);
	}
	int must = insert(st,{0,0},0);//还必须放进去
	
	build();
	
	for (int j=0;j<=idx;j++){
		F[0][j][0].reset();
		F[0][j][1].reset();
	}
	
	F[0][0][0] = 1;
	for (int i=0;i<=n+k;i++){
		for (int j=0;j<=idx;j++){
			F[i+1][j][0].reset();
			F[i+1][j][1].reset();
		}
		for (int cur=0;cur<=idx;cur++){
			for (int ch=0;ch<2;ch++){
				int nxt = t[cur].s[ch];
				int have = t[nxt].cnt.first*0+t[nxt].cnt.second;
				if(have>k) continue;
				F[i+1][nxt][1] |= (F[i][cur][1]<<have);
				F[i+1][nxt][(nxt==must)] |= (F[i][cur][0]<<have);
			}
		}
		for (int j=0;j<=idx;j++){
			if(F[i][j][1][k]){
				print(i,j,1,k,must,i);
				cout << "\n";
				return;
			}
		}
	}
	cout << "Impossible\n";
	
//	for (int i=0;i<=idx;i++){
//		if(F[key][i][1][k]){
//			print(key,i,1,k,must,key);
//			cout << "\n";
//			return;
//		}
//	}
	return;
}

void solve(){
	cin >> n >> k;
	bool is = 0;
	for (int i=1;i<=n;i++){
		cin >> s[i];
		if(s[i]=='1') is = 1;
	}
	if(is==0){
		solvesin();
		return;
	}
	for (int i=n;i<=n+(n<=50? 100:50);i++){
		if(find(i)) return;
	}
	cout << "Impossible\n";
}
/*
1 5
150 1999
000000000001000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001
150 1998
000000000010000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001
150 1997
000010000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000110000000000000000000000000000000000000001
150 1996
001000000000000000000000000000000000000000000000000000000000000000000001000000000000000000000000000000000000000000000000000000000000000000000000000001
150 1995
101001000100000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000011

*/

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	cout << sizeof(F);
	FAST;
	int c,t;
	cin >> c >> t;
	while(t--) solve();
	return 0;
}

