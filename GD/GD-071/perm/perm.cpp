#include<set>
#include<map>
#include<ctime>
#include<cmath>
#include<queue>
#include<stack>
#include<cstdio>
#include<vector>
#include<string>
#include<bitset>
#include<cstring>
#include<cstdlib>
#include<numeric>
#include<iostream>
#include<algorithm>
#include"perm.h"
using namespace std;
const int MAXN=1e5+10;
const int N=1e5;
const int INF=0x3f3f3f3f;
const long long LINF=0x3f3f3f3f3f3f3f3f;
void init(int c,int t){}
vector<int> perm(int n){
	vector <int> a(n);
	static bool vis[MAXN];
	memset(vis,false,sizeof(bool)*(n+1));
	a[0]=query(1,n-1);
	a[n-1]=query(0,n-2);
	vis[a[0]]=true;
	vis[a[n-1]]=true;
	int l=0,r=n-1,m=n-1;
	int L=a[0],R=a[n-1];
	while(l+1<r)
	{
		if(L>R){
			l++;
			int cur=query(l+1,n-1);
			if(cur<L){
				a[l]=cur;
				L=cur;
			}
			else{
				while(vis[m])
				{
					m--;
				}
				a[l]=m;
			}
			vis[a[l]]=true;
		}
		else{
			r--;
			int cur=query(0,r-1);
			if(cur<R){
				a[r]=cur;
				R=cur;
			}
			else{
				while(vis[m])
				{
					m--;
				}
				a[r]=m;
			}
			vis[a[r]]=true;
		}
	}
	return a;
}