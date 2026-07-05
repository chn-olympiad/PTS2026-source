#include "starmap.h"
#include<iostream>
#include<deque>
#include<vector>
using namespace std;

void init(int c, int t) {
    return;
}

int ind[1010];

void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
	
 	for(int i = 1; i <= n; i++) ind[i] = n - 1;
 	for(int i = 0; i < m; i++)
	{
		ind[u[i]]--;
		ind[v[i]]--;
	}
	if(k % 4 == 0)
	{
    	int sum = 0, sum2 = 0;
		for(int i = 1; i <= n; i++) sum += (ind[i] & 1);
		for(int i = 1; i <= n; i++) sum2 += (ind[i] >> 1);
		
		if(sum2 % 2 == 1) report(n * (n - 1) / 2 - ((sum / 2 + 1) % 2));
		else report(n * (n - 1) / 2 - ((sum / 2) % 2));
  		return;
	}
	else if(k % 4 == 2)
	{
		report(n * (n - 1) / 2);
  		return;
	}
	else if((k * (k - 1) / 2) % 2 == 1)
	{
    	int sum = 0;
		for(int i = 1; i <= n; i++) sum += (ind[i] & 1);
  		report((n * (n - 1) - sum) / 2);
  		return;
	}
	else
	{
    	int sum = 0, sum2 = 0;
		for(int i = 1; i <= n; i++) sum += (ind[i] & 1);
		for(int i = 1; i <= n; i++) sum2 += (ind[i] >> 1);
		if((sum2 % 2 == 1) && !sum) report(n * (n - 1) / 2 - 3);
		else if(sum2 % 2 == 1) report((n * (n - 1) - sum) / 2 - 1);
		else report((n * (n - 1) - sum) / 2);
  		return;
	}
}
