#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int n,s,tp=-1;
vector <int> ans;
vector <int> a;
void init(int c,int t) {
	return;
}
void solution(int cnt,int p) {
	//cout <<0<<"~"<<n-cnt<< endl;
	s=query(0,n-cnt);
	if ((n-cnt)==0) {
		ans[n-cnt]=p;
//		cout <<"------------" <<endl;
//		cout << p <<" "<< n-cnt<<" " <<a[p] << " " << ans[n-cnt] << endl;
//		cout <<"------------" <<endl;
		return;
	}
	if (s==p) {
		a[p]=n-cnt;
		ans[n-cnt]=p;
//		cout <<"------------" <<endl;
//		cout << p <<" "<< n-cnt<<" " <<a[p] << " " << ans[n-cnt] << endl;
//		cout <<"------------" <<endl;
		return;
	} else if(s!=p) {
		cnt++;
		solution(cnt,p);
	}
}
std::vector <int> perm(int n) {
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	cin >> n;
	for (int i=0; i<n; i++) {
		solution(0,i);
	}
	for (int i=0; i<n; i++) {
		return ans;
	}
}
/*
#include <bits/stdc++.h>
using namespace std;
int c,t;
int n,s,tp=-1;
int a[10000],ans[10000];
int query(int l,int r){
	int ttp;
	cin >> ttp;
	return ttp;
}
void solution(int cnt,int p){
	//cout <<0<<"~"<<n-cnt<< endl;
	s=query(0,n-cnt);
	if ((n-cnt)==0){
		ans[n-cnt]=p;
//		cout <<"------------" <<endl;
//		cout << p <<" "<< n-cnt<<" " <<a[p] << " " << ans[n-cnt] << endl;
//		cout <<"------------" <<endl;
		return;
	}
	if (s==p){
		a[p]=n-cnt;
		ans[n-cnt]=p;
//		cout <<"------------" <<endl;
//		cout << p <<" "<< n-cnt<<" " <<a[p] << " " << ans[n-cnt] << endl;
//		cout <<"------------" <<endl;
		return;
	}else if(s!=p){
		cnt++;
		solution(cnt,p);
	}
}
int main(){
	cin >> c >> t;
	while (t--){
		cin >> n;
		for (int i=0;i<n;i++){
			solution(0,i);
		}
		for (int i=0;i<n;i++){
			cout << ans[i] << endl;
		}
	}
	return 0;
}
*/
