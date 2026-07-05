#include <bits/stdc++.h>
using namespace std;
const int N=5e4;
int a[N],rk[N];
bool cmp(int x,int y){
	return rk[x]<rk[y];
}
int main(){
	freopen("ex_perm6.in","w",stdout);
	mt19937 rnd(time(NULL));
	cout <<0<<" "<<10<<endl;
	for(int o=1;o<=10;o++){
		int n=30000;
		cout <<n<<endl;
		for(int i=0;i<n;i++) a[i]=i,rk[i]=rnd();
		sort(a,a+n,cmp);
		for(int i=0;i<n;i++) cout <<a[i]<<" ";
		cout <<endl;
	}
	return 0;
}
