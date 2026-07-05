#include "perm.h"
#include <iostream>

using namespace std;

// WTF!!!
// sheng xuan kao jiao hu chu ti ren ni lao feng za ban
// wo mei zuo guo jiao hu a!!!!!

// why only 2 yang li!!! idk wo dui bu dui

constexpr int MN = 33333;

vector<int> res;

int kong[MN], ck;

int qz[MN], hz[MN];// qian zhui, hou zhui

int N;

inline int MyMin(int a, int b)
{
	return (a > b) ? b : a;
}

inline int Qu(int l, int r)
{
	// jia de query
	// suo yi ci shu xian zhi he yi wei
	if(l == 0 && r == N-1) return N;
	if(l == 0) return hz[r + 1];
	if(r == N - 1) return qz[l - 1];
	return MyMin(qz[l - 1], hz[r + 1]);
}

void init(int c, int t) {
	res.reserve(MN);
    return;
}

// grader.cpp chao ji man, 3e4 jiu T le

std::vector<int> perm(int n) {
	// why return vector ????
	// I know gunmu of vector
	// cerr << "A";
	N = n;
    res.clear();
    for(int i = 0; i < n; i++)
    {
    	res.push_back(0);
    	qz[i] = hz[i] = 0;
	}
    int p0 = 0;
    
    // hai hao shi pai lie
    
    for(int i = n - 1; i; i--)
    {
    	int k = query(0, i - 1);
    	if(k == 0)
    	{
    		p0 = i;
    		break;
		}
		hz[i] = k;
	}
	for(int i = 0; i < p0; i++)
	{
		qz[i] = query(i + 1, n - 1);
	}
    // return res;
    int l, r;
    l = r = p0;
    int mx = 1;
    ck = 0;
    int k;
    while(1)
    {
    	k = Qu(0, r);
    	if(k > mx)
    	{
    		l--;
    		while(Qu(l, r) <= mx)
    		{
    			kong[++ck] = l;
    			l--;
			}
			res[l] = mx;
			k = Qu(l, r);
			for(int i = mx + 1; i < k; i++)
			{
				res[kong[ck]] = i;
				ck--;
			}
			mx = k;
		}
		else
		{
			r++;
			while(Qu(l, r) <= mx)
    		{
    			kong[++ck] = r;
    			r++;
			}
			res[r] = mx;
			k = Qu(l, r);
			for(int i = mx + 1; i < k; i++)
			{
				res[kong[ck]] = i;
				ck--;
			}
			mx = k;
		}
		if(mx == n) break;
	}
	// cerr << "B";
    return res;
}



