#include <bits/stdc++.h>
using namespace std;
int C,T;
int n,m;
int a[255],b[255];

int lt[255];
deque<int> q;
bool isans;
void dfs(int i,int j){
	if (isans) return;
	if (i==j+1){
		q.clear();
		for (int i = 1;i <= n;i ++) q.push_back(a[i]);
		int data,datb;
		for (int i = 1;i <= n-m;i ++){
			if (lt[i]==1){
				data=q.front();
				q.pop_front();
				datb=q.front();
				q.pop_front();
				q.push_back(data^datb);
			}else{
				data=q.back();
				q.pop_back();
				datb=q.back();
				q.pop_back();
				q.push_front(data^datb);
			}	
		}
		isans=true;
		for (int i = 1;i <= m;i ++){
			if (b[i]!=q.front()) isans=false;
			q.pop_front();
		}
		return;
	}
	lt[i]=1;
	dfs(i+1,j);
	if (isans) return;
	lt[i]=2;
	dfs(i+1,j);
}
void solve2(){
	isans=false;
	dfs(1,n-m);	
	if (!isans) cout <<"No\n";
	else{
		cout <<"Yes\n";
		for (int i = 1;i <= n-m;i ++) cout <<lt[i]<<' ';
		cout <<'\n'; 
	}
}
void solve3(){
	int sum=0;
	for (int i = 1;i <= n;i ++) sum^=a[i];
	if (sum==b[1]){
		cout <<"Yes\n";
		for (int i = 1;i < n;i ++) cout <<"1 ";
		cout <<'\n';	
	}else{
		cout <<"No\n";
	}	
}
void solve4(){
	int sum=0;
	for (int i = 1;i <= n;i ++) sum^=a[i];
	int pos=-1;
	for (int i = 1;i <= n;i ++){
		int numr=n-i,numl=i-1;
		int mr=(numr-numl)%3;
		if (mr==-2) mr+=3;
		else if(mr==2) mr-=3;
		if (mr==1){
			if (a[i]==b[1]&&(sum^a[i])==b[2]){
				pos=i;
				break;
			}
		}else{
			if (a[i]==b[2]&&(sum^a[i])==b[1]){
				pos=i;
				break;	
			}
		}
	}
	if (pos==-1){
		cout <<"No\n";	
		return;
	}
	cout <<"Yes\n";
	int numr=n-pos,numl=pos-1;
	int num=abs(numr-numl)/3;
	int mr=(numr-numl)%3;
	for (int i = 1;i <= num;i ++) cout <<(numr>numl)+1<<' ';
	if (mr==-2){
		cout <<"1 ";	
		mr+=3;
		++num;
	}else if (mr==2){
		cout <<"2 ";
		mr-=3;
		++num;	
	}
	if (mr==-1) mr=0;
	for (int i = 1;i <= n-m-num;i ++) cout <<((i&1)==mr)+1<<' ';
	cout <<'\n';
}
int main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
//	freopen("night3.in","r",stdin);
//	freopen("3.ans","w",stdout);
	cin >>C>>T;
	while (T--){
		cin >>n>>m;
		for (int i = 1;i <= n;i ++) cin >>a[i];
		for (int i = 1;i <= m;i ++) cin >>b[i];
		if (C<=2) solve2();
		else if (m==1) solve3();
		else if (m==2) solve4();
	
	}
	return 0;	
}
/*
50 2
389498151 1001573511 402420860 232898703 574671107 458070308 193331859 160930804 490761346 249476507 365625839 312483969 719115069 797769384 724710756 949737717 281813882 741898872 443561873 694697837 519860273 36576334 740578252 456683863 980680141 809769863 432313633 237071645 880772654 524729015 720569055 898534630 503687478 38230499 43001017 56263116 1001218313 1064187628 230681693 264693300 45846668 444474258 863585659 1064048230 714641967 1021750120 759507924 366358776 773176328 203600423
934474570 917915789

Yes
2 2 2 2 2 2 2 2 2 1 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 2 1 2 1 1 2 1 1 2 1 1 2 1 1 2 1 1 1 2 1 1 2 1
*/
