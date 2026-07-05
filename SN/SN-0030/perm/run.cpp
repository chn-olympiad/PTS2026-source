//SN-0030 xiantieyizhongbinhebaojizhongxue lixinheng
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+10;
vector<int > a;
signed main(){
	srand(time(0)^clock());
	freopen("perm.in","w",stdout);
	int T=1;
	int n=1000;
	for(int i=n-2;i>=0;i-=2) a.push_back(i);
	for(int i=1;i<n;i+=2) a.push_back(i);
//	for(int i=0;i<n;i++) a.push_back(i);
	cout<<0<<' '<<T<<'\n';
	for(int i=1;i<=T;i++){
		cout<<n<<'\n';
//		random_shuffle(a.begin(),a.end());
		for(int x:a) cout<<x<<' ';
		cout<<'\n';
	}
	system("g++ grader.cpp perm.cpp -o perm -std=gnu++14 -O2 -static");
    return 0;
}
/*
0 1
10 
9 8 7 6 5 4 3 2 1 0
*/
