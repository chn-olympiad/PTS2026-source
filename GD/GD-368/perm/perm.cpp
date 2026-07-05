#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

const int maxn = 3e4 + 10;
struct node{int l,r,val;};bool vis[maxn];
bool cmp(node a,node b){return a.val > b.val;}
int C;
vector<int> perm(int n)
{
	if(n == 2)return {0,1};
	if(C == 9 || C == 10)
	{
		vector<int> pos,ans;pos.push_back(0);ans.resize(n);ans[0] = 0;
		for(int i = 1;i < n;i++)if(query(0,i) == i + 1)pos.push_back(i);
		for(int i = 1;i < pos.size();i++)
		{
			ans[pos[i]] = pos[i - 1] + 1;
			for(int j = pos[i - 1] + 2;j <= pos[i];j++)ans[j - 1] = j;
		}
		return ans;
	}//A性质
	if(C == 11 || C == 12)
	{
		vector<int> ans;int pos = n - 2;ans.resize(n);
		while(1)
		{
			int x = query(0,pos);ans[pos + 1] = x;
			if(!x)break;pos--;
		}
		pos++;
		while(pos)ans[pos - 1] = query(pos,n - 1),pos--;
		return ans;
	}//B性质
	vector<node> tmp;vector<int> ans,res;ans.resize(n);
	memset(vis,0,sizeof(vis));int lst = n,pos = 0,pjw;
	for(int i = n - 2;i >= 0;i--)
	{
		int x = query(0,i);
		if(x < lst)
		{
			if(pos >= i + 2)tmp.push_back({i + 2,pos,lst});
			ans[i + 1] = x;vis[x] = 1;lst = x;pos = i;
		}
		if(x == 0){pjw = i + 1;break;}
	}
	lst = n;pos = n;
	for(int i = 1;i <= pjw;i++)
	{
		int x = query(i,n - 1);
		if(x < lst)
		{
			if(pos <= i - 2)tmp.push_back({pos,i - 2,lst});
			ans[i - 1] = x;vis[x] = 1;lst = x;pos = i;
		}
	}
	if(pos != pjw - 1)tmp.push_back({pos,pjw - 1,lst});
	for(int i = 0;i < n;i++)if(!vis[i])res.push_back(i);
	sort(tmp.begin(),tmp.end(),cmp);
	for(int i = 0;i < tmp.size();i++)
	{
		int l = tmp[i].l,r = tmp[i].r;
		while(l <= r)ans[l++] = res.back(),res.pop_back();
	}
	return ans;
}
void init(int c,int t){C = c;return;}
//grader.cpp -std=gnu++14 -O2 -static
//大胆猜测
//不会用checker/ll/ll/ll/ll/ll
//终于过题了
