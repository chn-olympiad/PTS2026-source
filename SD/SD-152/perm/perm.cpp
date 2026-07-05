#include "perm.h"
#include<algorithm>
const int N = 3e4+100;
const int INF = 998244353;
int op;
int getq[N];
int ansp[N];
bool used[N];
struct node
{
	int x,des;
}num[N];
bool cmp(node aa,node bb)
{
	if(aa.des == bb.des) return aa.x > bb.x;
	return aa.des < bb.des;
}
void init(int c, int t) 
{
	op = c;
    return;
}
std::vector<int> perm(int n) 
{
	for(int i = 0;i < n+100;i++)
	{
		used[i] = 0;
		num[i].des = 0;
		ansp[i] = INF;
		num[i].x = i;
	}
	std::vector<int> ans;
	if(op == 9 || op == 10)
	{
		getq[0] = 1;
		ansp[0] = 0;
		for(int i = 1;i < n;i++)
		{
			getq[i] = query(0,i);
		}
		for(int i = 1;i < n;i++)
		{
			if(getq[i] != getq[i-1])
			{
				ansp[i] = getq[i-1];
				for(int j = getq[i-1]+1;j < getq[i];j++)
				{
					num[j].des = i;
				}
			}
		}
		std::sort(num,num+n,cmp);
		int cnt = 1;
		for(int i = 0;i < n;i++)
		{
			if(num[i].des == 0) continue;
			while(ansp[cnt] != INF)
			{
				cnt++;
			}
			ansp[cnt] = num[i].x;
		}
		for(int i = 0;i < n;i++)
		{
			ans.push_back(ansp[i]);
		}
	}
    else
    {
    	int opt;
    	int l=0,r=n-1;
    	while(l < r)
    	{
    		int mid = ((l+r)>>1);
    		if(query(l,mid) > 0) r = mid;
			else l = mid+1;
		}
		int donk = l;
		ansp[donk] = 0;
		used[0] = 1;
		if(query(0,donk) > 1) opt = 1; //left
		else opt = 2; //right
		if(opt == 1) l = 0,r = donk;
		else l = donk,r = n-1;
		for(int i = 1;i < n;i++)
		{
			int mid = 0;
			if(opt == 1) // left
			{
				while(l < r)
		    	{
		    		mid = ((l+r)>>1);
		    		if(query(mid,donk) > i)
		    		{
		    			l = mid+1;
					}
					else
					{
						r = mid;
					}
				}
				l = mid;
				int nowq = query(l,donk);
//				std::cout << nowq << '\n';
				if(nowq <= i) break;
				ansp[l] = i;
				used[i] = 1;
				//nowq-1
				for(int j = i+1;j <= nowq-1;j++)
				{
					int cntt = l+1;
					while(ansp[cntt] != INF) cntt++;
					ansp[cntt] = j;used[j] = 1;
				}
				r = l;
				l = 0;
			}
	    	else //right
	    	{
	    		while(l < r)
		    	{
		    		mid = ((l+r)>>1);
		    		if(query(donk,mid) > i)
		    		{
		    			r = mid;
					}
					else
					{
						l = mid+1;
					}
				}
				int nowq = query(donk,l);
				if(nowq <= i) break;
				ansp[l] = i;
				used[i] = 1;
				//nowq-1
				for(int j = i;j <= nowq-1;j++)
				{
					int cntt = l-1;
					while(ansp[cntt] != INF) cntt--;
					ansp[cntt] = j;used[j] = 1;
				}
			}
			r = n-1;
		}
		int cnttt = 0;
		for(int i = n-1;i >= 1;i--)
		{
			if(!used[i])
			{
				while(ansp[cnttt] != INF)
				{
					cnttt++;
//					std::cout << ansp[cnttt];
				}
				ansp[cnttt] = i;
			}
		}
//		std::cout << 1;
		for(int i = 0;i < n;i++)
		{
			ans.push_back(ansp[i]);
		}
	}
	return ans;
}
