#include<bits/stdc++.h>
#define int long long
using namespace std;
int T;
void solve(){
	system("./gen > perm.in");
	system("./perm < perm.in > perm.out");
	if(system("diff -Z test.out perm.out")){
		cout<<"WA";
		exit(0);
	}
	else{
		cout<<++T<<" "<<"AC"<<endl;
	}
}
signed main(){
	while(1) solve();
	return 0;
}