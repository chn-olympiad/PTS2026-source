#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
int a[30010],vis[30010],nm,cm;
map<pair<int,int>,int> mp,v;
queue<int> q;
vector<int> ans;
void init(int c, int t){
	cm = c;
	return;
}
int que(int x,int y){
	if(x < 0 || y > nm - 1 || x > y)return 0;
	if(!v[{x,y}])v[{x,y}] = 1,mp[{x,y}] = query(x,y);
	return mp[{x,y}];
}
vector<int> perm(int n){
	nm = n;
	memset(a,-0x3f3f3f3f,sizeof(a));
	memset(vis,0,sizeof(vis));
	mp.clear(),v.clear(),ans.clear();
	while(!q.empty())q.pop();
	int L = 0,R = n - 1,mid,p = 0;
	while(L <= R){
		mid = (L + R) / 2;
		if(que(L,mid) != 0)p = mid,R = mid - 1;
		else L = mid + 1;
	}
	a[p] = 0,a[0] = query(1,n - 1),a[n - 1] = query(0,n - 2);
	L = 0,R = n - 1;
	int l,r,pl,pr;
	//cout << p << endl;
	if(p != n - 1){
		while(R - 1 > p){
			//cout << R << endl;
			l = p,r = R - 1,pr = n;
			while(l <= r){
				//cout << l << " " << r << endl;
				mid = (l + r) / 2;
				if(que(0,mid - 1) != a[R])pr = mid,l = mid + 1;
				else r = mid - 1;
			}
			//cout << "*" << pr << endl;
			if(pr < n - 1)a[pr] = que(0,pr - 1),R = pr;
			else break;
		}
	}
	if(p != 0){
		while(L + 1 < p){
			l = L + 1,r = p,pl = -1;
			while(l <= r){
				mid = (l + r) / 2;
				if(que(mid + 1,n - 1) != a[L])pl = mid,r = mid - 1;
				else l = mid + 1;
				//cout << mid << " " << que(mid,n - 1) << endl;
			}
			//cout << pl << endl;
			if(pl > 0)a[pl] = que(pl + 1,n - 1),L = pl;
			else break;
		}
	}
	for(int i = 0; i < n; i++)if(a[i] >= 0)vis[a[i]] = 1;//,cout << i << " " << a[i] << endl;
	for(int i = n - 1; i >= 0; i--)if(!vis[i])q.push(i);
	l = a[0],r = a[n - 1];
	int i,j;
	for(i = 1,j = n - 2; i < p && j > p;){
		if((a[i] >= 0 && i < p) || (a[j] >= 0 && j > p)){
			if(a[i] >= 0 && i < p)l = a[i],i++;
			if(a[j] >= 0 && j > p)r = a[j],j--;
			continue;
		}
		if(l >= r && i < p)a[i] = q.front(),q.pop(),i++;
		else if(j > p)a[j] = q.front(),q.pop(),j--;
		//else break;
		if(i == p && j == p)break;
	}
	while(i < p){
		if(a[i] < 0)a[i] = q.front(),q.pop();
		i++;
	}
	while(j > p){
		if(a[j] < 0)a[j] = q.front(),q.pop();
		j--;
	}
	for(i = 0; i < n; i++)ans.push_back(a[i]);//,cout << a[i] << " ";
	//cout << endl;
	return ans;
}
