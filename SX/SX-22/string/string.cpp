#include<bits/stdc++.h>
using namespace std;
#define int long long

string ans;
int l, k;
string s;

bool check(string t){
	int cnt = 0;
	if(t.find(s) >= 0 && t.find(s) < t.size()){
		for(int i = 0; i < t.size(); i++){
			for(int j = i; j < t.size(); j++){
				string mt = "";
				for(int m = i; m <= j; m++){
					mt += t[m];
				}
//				cout<<mt;
				if(mt < s){
//					cout<<"*";
					cnt++;
				}
//				cout<<",";
			}
		}
	}
	if(cnt == k && (ans.size() > t.size() || ans.size() == 0)){
		ans = t;
//		cout<<"\n**********************\n";
		return 1;
	}else{
//		cout<<"\n----------------------\n";
		return 0;
	}
}

void solve(int i, string t){
	if(i > 15){
		return ;
	}
	if(t != ""){
		if(check(t)){
//			return ;
		}
	}
	string tt = t+"0";
	solve(i+1, tt);
//	if(vs == 1){
//		return ;
//	}
	tt = t + "1";
	solve(i+1, tt);
//	if(vs == 1){
//		return ;
//	}
}

signed main(){
	freopen("string.in", "r", stdin);
	freopen("string.out", "w", stdout);
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	cout.tie(NULL);
	int c, T;
	cin>>c>>T;
	while(T--){
		ans = "";
//		vs = 0;
		cin>>l>>k;
		cin>>s;
		int ss = (l + 1) * l / 2;
		if(ss == k+1){
			cout<<s<<endl;
		}

		int f = -1;
		//0:B 1:C 2:D 3:normal
		for(int i = 1; i <= l; i++){
			if(s[i-1] == '0'){
				if(f == -1)f = 0;
				else f = 3;
			}
			if(s[i-1] == '1'){
				if(f == -1)f = 1;
				else if(f == 0) f = 2;
				else {
					f = 3;
				}
			}
		}

		if(f == 0){
			if(ss >= k){
				cout<<"Impossible"<<endl;
				continue;
			}else if(ss == k+1){
				cout<<s<<endl;
			}
			int ts = 0;
			int tl = 0;
			for(int i = 1; ts - tl < k; i++){
				ts += i;
				if(i >= l){
					tl += i-l+1;
				}
			}
			if(ts - tl == k){
				for(int i = 1; i <= ts-tl; i++){
					cout<<"0";
				}
				cout<<endl;
			}


			//卡在了ans用1减少数量的容斥...
		}else if(f == 1){
//			if(ss > k)
			//卡在了ans用0增加数量的容斥...
		}else if(f == 2){

		}else if(f == 3){
//			cout<<"WoBuHui!"
		}else if(l <= 15){
			//15pts BaoLi
			solve(1, "");
//			cout<<endl;
			cout<<ans<<endl;
		}
	}
	return 0;
}
//暴力15pts拿下~
/*
0 1
5 17
00000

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


0 5
7 2000
0000000
46 964
0000000000000000000000000000000000000000000000
6 2000
000000
47 296
00000000000000000000000000000000000000000000000
46 459
0000000000000000000000000000000000000000000000


1 2 3 4 5 6 7
12 23 34 *45 *56 *67
123 234 *345 *456 *567
1234 *2345 *3456 *4567
*12345 *23456 *34567
*123456 *234567
*1234567
  1 4 1020
1:1 2 3 4 5 6  7
  2:2 4 6 8 10 12
    3:3 6 9 12 15
      4:4 8 12 16
        5:5 10 15
          6:6  12
             7:7
17
15 + 7 - 1 - 1 - 1 - 1 - 1
*/