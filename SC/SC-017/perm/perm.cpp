#include "perm.h"
//#include "grader.cpp"
#include <bits/stdc++.h>
using namespace std;
constexpr int N=30010;
int a[N],b[N],Ans[N],v1[N];
void init(int op,int T){}
vector<int> perm(int n){
	a[1]=b[n]=n;
	int p=n;
	for(int i=2;i<=n;i++){
		a[i]=query(i-1,n-1);
		if(!a[i]){
			p=i-1;
			break;
		}
	}
	for(int i=n-1;i>=p;i--){
		b[i]=query(0,i-1);
	}
	for(int i=1;i<=n;i++){
		Ans[i]=-1;
		v1[i-1]=0;
	}
	Ans[p]=0;
	for(int i=1;i<p;i++){
		if(a[i]>a[i+1]){
			Ans[i]=a[i+1];
		}
	}
	for(int i=n;i>p;i--){
		if(b[i]>b[i-1]){
			Ans[i]=b[i-1];
		}
	}
	for(int i=1;i<=n;i++){
		if(Ans[i]>=0){
			v1[Ans[i]]=1;
		}
	}
	vector<pair<int,int>> A;
	for(int i=1,mn=n;i<p;i++){
		if(Ans[i]<0){
			A.push_back({mn,i});
		}
		else{
			mn=Ans[i];
		}
	}
	for(int i=n,mn=n;i>p;i--){
		if(Ans[i]<0){
			A.push_back({mn,i});
		}
		else{
			mn=Ans[i];
		}
	}
	sort(A.begin(),A.end(),greater<pair<int,int>>());
	int i=n-1;
	for(auto j:A){
		while(i&&v1[i]){
			i--;
		}
		Ans[j.second]=(i--);
	}
	vector<int> ans;
	for(int i=1;i<=n;i++){
		ans.push_back(Ans[i]);
	}
	return ans;
}