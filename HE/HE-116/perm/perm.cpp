#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
using ll = long long;

void init(int c, int t)
{
	return ;
}
vector<int> perm(int n)
{
	bool f = 0;
	vector<int> v;v.assign(n, -1);
	vector<bool> b, wz;b.assign(n, 0);wz.assign(n, 0); 
	int st;
	for(int i = 0;i < n;i ++)
	{
		int x = query(i, i);
		if(x == 1) {v[i] = 0, st = i;break;}
	}
	int las = 1;b[0] = 1;wz[st] = 1;
	for(int len = 1;len < n;len ++)
	{
		if(len + st >= n && st - len < 0) break;
		int x = query(max(0, st - len), min(n - 1, st + len));
		if(x != las)
		{
			if(!f)
			{
				int y = query(st, min(n - 1, st + len));//检查右边更改 
				if(y > las)//光右边更改 
				{
					v[st + len] = las;wz[st + len] = 1;
					b[las] = 1;las = y;
					int tot1 = 0;
					for(int i = st;i <= st + len;i ++)
					{
						if(wz[i]) continue;
						while(b[tot1]) tot1 ++;
						v[i] = tot1 ++;
					}
					if(x == y)
					{
						for(int i = max(st - len, 0);i <= st;i ++)
						{
							if(wz[i]) continue;
							while(b[tot1]) tot1 ++;
							v[i] = tot1 ++;
						}	
						continue;
					}
				}
				y = query(max(0, st - len), st);//不是的话就看左边 
				if(y > las)
				{
					v[st - len] = las;wz[st - len] = 1;
					b[las] = 1;las = y;
					int tot1 = 0;
					for(int i = st - len;i <= st;i ++)
					{
						if(wz[i]) continue;
						while(b[tot1]) tot1 ++;
						v[i] = tot1 ++;
					}
					if(y == x) 
					{
						for(int i = st;i <= st + len;i ++)
						{
							if(wz[i]) continue;
							while(b[tot1]) tot1 ++;
							v[i] = tot1 ++;
						}
						continue;//判断是否已经是这个区间的 mex
					 } 
				}	
			}
			//如果都不是 说明由左右区间确定 
			int y = query(max(0, st - len) + 1, min(n - 1, st + len));
			f = 1;
			if(y != x && st - len < -1) v[0] = y, b[y] = 1, wz[0] = 1, y = x;
			if(y == x)
			{
				v[st + len] = las;wz[st + len] = 1;
				b[las] = 1;las = x;	
				int tot1 = 0;
				for(int i = max(0, st - len);i <= min(n - 1, st + len);i ++)
				{
					if(wz[i]) continue;
					while(b[tot1]) tot1 ++;
					v[i] = tot1 ++;
				}
			}
			else
			{
				v[st - len] = las;wz[st - len] = 1;
				b[las] = 1;las = x;	
				int tot1 = 0;
				for(int i = max(0, st - len);i <= min(n - 1, st + len);i ++)
				{
					if(wz[i]) continue;
					while(b[tot1]) tot1 ++;
					v[i] = tot1 ++;
				}
			}
		}
	}	
	return v;
}
