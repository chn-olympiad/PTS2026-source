#include "perm.h"
#include<bits/stdc++.h>
using namespace std;

int op,T;

void init(int c, int t) {
//	freopen("perm1.in","r",stdin);
//	freopen("perm1.out","w",stdout);
	op = c,T = t;
    return;
}

std::vector<int> solve_A(int n)
{
	// 考虑 a_0 = 0，我们直接 O(n) 做即可 
	vector<int> ans(n,-1);
	ans[0] = 0;
	int mex = 1;
	for(int i = 1;i < n;i++) // 枚举右端点 
	{
		int res = query(0,i);
		if(res > mex) 
		{
			// 考虑插入数字
			ans[i] = mex;
			int tot = res - mex - 1;
			for(int j = 1;j < i && tot;j++) if(ans[j] == -1) ans[j] = mex + tot,tot--;
			mex = res;
		}
	}
//	for(int it : ans) cout << it << " ";
	return ans;
}

std::vector<int> solve_B(int n)
{
	vector<int> ans(n);
	int l = 0,r = n - 1,id;
	while(l <= r)
	{
		int mid = ((l + r) >> 1);
		if(query(0,mid) > 0) id = mid,r = mid - 1;
		else l = mid + 1;
	}
	// 总共需要进行 O(n + log) 次，感觉肯定会被出题人卡满
	ans[id] = 0;
	l = id,r = id;
	int mex = 1;
	while(mex != n)
	{
		if(!l) ans[++r] = mex;
		else if(r == n - 1) ans[--l] = mex;
		else if(query(l - 1,r) == mex) ans[++r] = mex;
		else ans[--l] = mex;
		mex++;
	}
	return ans;
}

int ooo[114514];

std::vector<int> sol(int n)
{
	vector<int> ans(n,-1);
	int l = 0,r = n - 1,id;
	while(l <= r)
	{
		int mid = ((l + r) >> 1);
		if(query(0,mid) > 0) id = mid,r = mid - 1;
		else l = mid + 1;
	}
	ans[id] = 0;
	// 考虑此时找到 0 的位置
	int ls = id,rs = id,mex = 1;
	
	// 考虑说每次我们需要做什么
	// 首先判断这个 mex 位于左区间还是右区间，然后我们 log 次去找到这个位置
	// 知道了它的 mex，我们自然而然就能把中间这些全都随便填进去 
	// 总复杂度其实是 log(log) 的？  
	while(mex != n)
	{
		int fl = (query(0,rs) > mex) ? 0 : 1; // 考虑说左边还是右边,0:left,1:right
//		cerr << "flfl: " << fl << "\n";
		if(fl == 0) l = 0,r = ls - 1;
		else l = rs + 1,r = n - 1;
		
		int idd = -1,now;
		while(l <= r)
		{
			int mid = ((l + r) >> 1);
			now = query(min(mid,ls),max(mid,rs));
			ooo[mid] = now;
			if(now > mex)
			{
				idd = mid;
				if(fl == 0) l = mid + 1;
				else r = mid - 1;
			}
			else
			{
				if(fl == 0) r = mid - 1;
				else l = mid + 1;
			}
		}
		
		ls = min(ls,idd), rs = max(rs,idd);
		now = ooo[idd];
		// 考虑现在 idd 就是我们要找的这个位置
//		assert(idd >= 0);
//		cerr << query(1,5) << "\n";sss
//		cerr << "nonono " << ls << " " << rs << " " << now << "\n";

		ans[idd] = mex;
		// now 是新的 mex
		// 考虑从 mex + 1 ~ now - 1 这段数都在区间内
		int num = mex + 1;
		mex = now;
		for(int i = ls;i <= rs && num < now;i++) if(ans[i] == -1) ans[i] = num++;
	}
	
//	cerr << ans.size() << "\n";
//	for(int it : ans) cerr << it << " ";
//	cerr << "\n";
	
	return ans;
}

std::vector<int> perm(int n) {
	// 先做一下特殊性质 A
	if(op == 9 || op == 10) return solve_A(n);
	// 考虑性质 B
	else if(op == 11 || op == 12) return solve_B(n);
	// 考虑一个 n log n 的做法 
	else return sol(n);
	
//    return std::vector<int>{4, 2, 5, 3, 0, 1};
}
