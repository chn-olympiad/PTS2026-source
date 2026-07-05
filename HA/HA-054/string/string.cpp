#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, k;
string s;
string b = "";
bool vis;
void dfs(int x){
	if(vis || x > 15)return;
	//cout << b << '\n';
	int len = b.size();
	int cnt = 0;
	for(int i = 0; i < len; i++){
		for(int j = i; j < len;j ++){
			string t = b.substr(i, j - i + 1);
			//cout << t << '\n';
			if(t < s)cnt++;
		}
	}
	if(cnt == k){
		if(b.find(s)!=string::npos){
			vis = 1;
			cout << b << '\n';
			return;
		}
		
	}
	
	b = b + "0";
	dfs(x + 1);
	b = b.substr(0, b.size() - 1);
	b = b + "1";
	dfs(x + 1);
	b = b.substr(0, b.size() - 1);
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
//	ios::sync_with_stdio(0);
//	cin.tie(0);
	int C,T;
	cin >> C >> T;
	while(T--){
		cin >> n >> k;
		cin >> s;
		b = "";
		vis = 0;
		dfs(1);
		if(!vis){
			cout << "Impossible\n";
		}
	}
}

/*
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